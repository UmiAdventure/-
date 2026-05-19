## 1. 基于策略模式 + 状态迁移矩阵实现售后单状态机，通过乐观锁保证并发状态变更的原子性。
核心是讲清楚：状态迁移矩阵如何定义、策略模式如何解耦、乐观锁如何实现以及重试机制。
由于售后单有退货、换货、维修三种类型，每种的处理流程不同，但都要遵循统一的状态流转规则。我采用了策略模式来处理类型差异，用状态迁移矩阵来管理状态流转，最后通过乐观锁保证并发安全。
### 话术
a. 背景阐述
在电商售后模块中，==售后单的状态变迁非常复杂==：用户可申请、取消、修改；商家可审核、拒绝、同意退货；买家可发货；卖家可确认收货、退款等。不同状态下允许的操作不同，且需要清晰记录状态流转路径。为了代码的可维护性和扩展性，我们需要将状态流转逻辑从业务代码中抽离出来。==由于售后单有退货、换货、维修三种类型，每种的处理流程不同，但都要遵循统一的状态流转规则。==

b. 问题剖析

传统做法是在每个操作方法中写 if-else 判断当前状态是否允许执行，导致代码臃肿、重复，并且新增状态或操作时容易遗漏。

状态变更存在并发风险：例如用户取消和商家同意同时发起，可能导致状态从“申请中”变更为两个不同的目标状态，造成数据不一致。

c. 方案构思
我调研了两种常见方案：

工作流引擎（如 Activiti）：功能强大但太重，不适合售后单这种相对固定的状态机。

自研状态机：轻量灵活。

最终我选择了策略模式 + 状态迁移矩阵：

定义 状态迁移矩阵（Map<当前状态, Map<操作, 目标状态>>），集中管理所有合法迁移路径，启动时校验完整性。

每个操作对应一个策略类（如 AgreeActionStrategy），封装前置校验和业务逻辑。

状态机上下文根据操作类型动态选择策略，执行后计算新状态。

并发安全：在数据库表中增加 version 字段（乐观锁）。更新状态时 SQL 加上 WHERE version = oldVersion，若影响行数为0则抛异常，调用方重试（最多3次）。这样避免了悲观锁带来的性能开销和死锁风险。

d. 复盘总结

状态迁移矩阵让所有迁移规则一目了然，新增状态只需修改矩阵和对应策略类，符合开闭原则。

乐观锁在并发冲突极低（售后单同一时刻很少被多人操作）的场景下性能优异，重试机制保证了最终一致性。

后续可引入状态变更事件监听，用于记录日志或触发消息。
### 1.1 迁移矩阵
```
public enum OrderState {
    PENDING,      // 待审核
    PROCESSING,   // 处理中
    FINISHED,     // 已完成
    CANCELLED,    // 已取消
}
```
然后定义状态迁移矩阵：用一个 `Map<OrderState, Set<OrderState>>` 存储每个状态允许到达的下一个状态集合
并且提供状态校验方法
#### Q2: 如果状态迁移规则需要动态配置怎么办？
A:
当前实现是硬编码在代码中，适合规则稳定的场景
如果需要动态配置，可以将状态迁移规则存储到数据库或配置中心
启动时加载到内存中的 Map，或者使用规则引擎（如 Drools）
但对于电商售后这种核心业务流程，规则相对稳定，硬编码更简洁高效

 #### 为什么不用状态机框架（如Spring StateMachine）？
  答：我们的状态流转规则相对简单，用Map实现轻量级且易理解。引入框架会增加复杂度，且团队学习成本高。如果未来状态流转变得非常复杂（比如有上百种状态），会考虑使用专业框架。
### 1.2 策略模式
#### 1.2.1 实现
==策略抽象：AfterSale 定义统一接口和共享逻辑==
充血模型。
1.定义了大量共享字段，包括关联对象id
2.共享业务逻辑，如判断状态转移是否合理、懒加载，还有模板方法
```java
public abstract class AfterSale extends OOMallObject {
    protected Byte type;      // 售后类型
    protected Byte status;    // 状态
    protected String reason;  // 原因
    
    // 抽象方法：由子类实现具体处理逻辑
    public abstract void process(ConfirmDto confirm);
    
    // 模板方法：定义处理流程框架
    public void confirm(ConfirmDto confirm, UserDto userDto) {
        if(confirm.getConfirm()) {
            this.process(confirm);  // 👈 多态调用子类的 process
        }
        this.setConclusion(confirm.getConclusion());
        this.afterSaleDao.save(this, userDto);
    }
    
    // 通用方法：所有策略共享
    public boolean allowStatus(Byte status) {
        Set<Byte> allowStatusSet = toStatus.get(this.status);
        return allowStatusSet != null && allowStatusSet.contains(status);
    }
}
```
实现懒加载
与其他业务对象有复杂的关联关系。大部分场景只需要售后单基本信息，不需要关联数据
不必要的 JOIN 会降低查询性能。所以用懒加载
```java
//customer 关联
protected Long customerId;           // ← 只存 ID（数据库字段）
protected Customer customer;         // ← 对象引用（内存中，初始为 null）
protected CustomerDao customerDao;   // ← DAO 依赖

public Long getCustomerId() {
    return this.customerId;
}

public void setCustomerDao(CustomerDao customerDao) {
    this.customerDao = customerDao;
}

// 👇 关键：懒加载 getter
public Customer getCustomer() {
    if (this.customer == null) {     // ← 第一次访问时才查询
        this.customer = customerDao.findById(this.customerId);
    }
    return this.customer;            // ← 后续访问直接返回缓存
}

```


==策略实现：三种售后类型独立实现 process 方法==

==策略选择：通过工厂 + 注册表根据 type 字段自动选择==
在aftersaleDao
```java
private abstract class AfterSaleFactory {
        public abstract AfterSale create(AfterSalePo po);
    }
    
    // 具体工厂：创建退货策略
    private class ReturnFactory extends AfterSaleFactory {
        @Override
        public AfterSale create(AfterSalePo po) {
            ReturnAfterSale returnAfterSale = new ReturnAfterSale();
            preBuild(returnAfterSale);  // 注入依赖
            return CloneFactory.copy(returnAfterSale, po);
        }
    }
     // 策略注册表：type -> 工厂实例
    private static final Map<Byte, AfterSaleFactory> registry = new HashMap<>();
    
    @Autowired
    public AfterSaleDao(...) {
        // 初始化时注册所有策略
        registry.put((byte) 0, new ReturnFactory());   // 退货
        registry.put((byte) 1, new ChangeFactory());   // 换货
        registry.put((byte) 2, new ServiceFactory());  // 维修
    }
    
    // 根据类型获取对应的策略对象
    public static AfterSale build(AfterSalePo po) {
        AfterSaleFactory factory = registry.get(po.getType());
        if (factory == null) {
            throw new IllegalArgumentException("No service found for type: " + po.getType());
        }
        return factory.create(po);  // 👈 多态创建
    }
```
实现preBuild
策略对象（ReturnAfterSale 等）需要访问多个 DAO，但它们不是 Spring Bean，不能用 @Autowired 自动注入。解决方案： ==由 AfterSaleDao 统一注入所有依赖==

==策略执行：Service 层调用 confirm 方法，多态分发到具体策略==
```java
@Service
@Transactional
public class AfterSaleService {
    public void confirmAfterSale(Long shopId, Long id, ConfirmDto confirm, UserDto userDto) {
        // 1. 从数据库查询，DAO 层会根据 type 自动构建正确的策略对象
        AfterSale aftersale = afterSaleDao.findById(id);
        
        // 2. 权限校验
        if(aftersale.getShopId() != shopId) {
            throw new BusinessException(ReturnNo.RESOURCE_ID_OUTSCOPE);
        }
        
        // 3. 状态校验
        if(!aftersale.getStatus().equals(AfterSale.WAITING)) {
            throw new BusinessException(ReturnNo.STATENOTALLOW);
        }
        
        // 4. 调用策略对象的确认方法（多态）
        //    如果是 ReturnAfterSale，就执行退货逻辑
        //    如果是 ChangeAfterSale，就执行换货逻辑
        //    如果是 ServiceAfterSale，就执行维修逻辑
        aftersale.confirm(confirm, userDto);  // 👈 多态调用
    }
}

```
注册表使用 HashMap
使用map注入策略
```
// 方案1：使用 Map 自动注入（Spring 4.3+）
@Autowired
private Map<String, AfterSaleStrategy> strategyMap;

public void execute(String type) {
    strategyMap.get(type).process();
}
```
解耦 Spring：策略创建逻辑不依赖 Spring 容器
延迟加载：只有在需要时才创建策略对象
#### 1.2.2 工厂
工厂的价值：
封装复杂的对象创建逻辑
统一管理依赖注入
Service 层不需要知道策略如何创建

#### 1.2.3开闭
如果要新的策略，只需要1.创建新的策略类2.创建新的工厂3.注册新策略
### 1.3 乐观锁
乐观锁：不加锁，版本号校验，高性能，读多
悲观锁：数据库加锁，阻塞，安全，写多冲突高

✅ AfterSalePo：添加 version 属性和 @Version 注解【jpa自动管理】
✅ AfterSale（抽象类）：添加 version 属性
✅ AfterSaleDao.save()：处理乐观锁冲突异常【捕捉ObjectOptimisticLockingFailureException】短暂等待后重试，重试次数设置3
✅ ControllerAspect：捕获乐观锁异常并返回友好错误

假设初始 status=APPLYING，version=1。两个请求都==读到 version=1==，然后各自==计算新状态==（取消→CANCELED，同意→WAIT_BUYER_SEND）。==先执行 update 的请求成功，version 变为 2；后执行的请求 where version=1 匹配不到，更新失败，重试时重新读取最新状态==（已是 CANCELED），校验失败（因为状态不再是 APPLYING），抛出“操作不允许”，符合业务预期。
```
int maxRetry = 3;
for (int i = 0; i < maxRetry; i++) {
    try {
        stateMachine.handleAction(orderId, action);
        break;
    } catch (BusinessException e) {
        if (e.getMessage().contains("请重试") && i < maxRetry - 1) {
            Thread.sleep(50);
            continue;
        }
        throw e;
    }
}
```
#### 为什么不用数据库行锁（select for update）而用乐观锁？
乐观锁适合==读多写少、冲突概率低==的场景。售后工单的状态变更并发冲突确实很少（同一个工单几乎不会同时被两个人操作），如果用悲观锁，每次更新都会加锁，增加数据库连接等待时间，降低吞吐量。乐观锁在更新时检查版本号，失败后让上层重试（比如重试 3 次），性能更好。当然，如果冲突频繁，我们会改成悲观锁，但业务上这种情况极少。

#### 如果重试多次依然失败怎么办？
候选人：
我们在业务层设置最大重试次数（比如 3 次），每次重试前重新查询最新订单数据。如果超过重试次数仍失败，则抛出明确异常给调用方，并记录到监控告警系统。这种情况通常意味着有非常频繁的并发操作，可能是代码 bug 或者恶意攻击，需要人工介入排查。
## 2. 基于 RocketMQ 双topic实现售后工单事件异步解耦，保证订单状态同步、库存恢复、短信通知等环节的最终一致性。
1. 背景 (Situation)
“在售后单审核通过（如退货退款）后，系统需要触发一系列后续操作：
订单服务：更新订单状态为‘已退款’。
库存服务：恢复商品库存（如果是退货入库）。
通知服务：发送短信/站内信通知用户‘退款成功’。
积分/营销服务：收回用户使用的优惠券或积分。”
痛点：
如果使用==同步调用==（OpenFeign），接口==响应时间会变长==（串行执行所有逻辑）。
==耦合度高==：售后服务依赖太多下游服务，任何一个下游==超时或宕机==，都会导致售后审核接口失败或阻塞。
==数据一致性==风险：如果库存恢复成功，但短信发送失败，是否需要回滚？处理极其复杂。

方案设计：双 Topic 策略
我设计了两个 Topic 来区分业务优先级和重试策略：
TOPIC_AFTER_SALE_CORE（核心链路）：
消息内容：售后单 ID、操作类型。
订阅者：订单服务、库存服务。
特点：要求高可靠，==失败需多次重试==，影响资金和库存准确性。
TOPIC_AFTER_SALE_NOTIFY（非核心链路）：
消息内容：用户 ID、手机号、通知模板。
订阅者：短信服务、站内信服务。
特点：允许少量丢失或延迟，重试策略较宽松，避免因为短信服务商抖动影响核心业务。
关键实现细节：
本地事务与消息发送的原子性：
使用 RocketMQ 的 TransactionListener 接口。
==第一阶段：售后服务执行本地数据库更新（状态改为‘处理中’），发送 Half Message（半消息）。==
==第二阶段：如果本地事务成功，Commit 消息；如果失败，Rollback 消息。==
==第三阶段：RocketMQ 会回查本地事务状态，防止因应用重启导致的状态不一致。==
消费端的幂等性设计：
==下游服务（订单、库存）在消费消息时，通过业务唯一键（如 aftersale_id + operation_type）建立去重表或利用数据库唯一索引。==
==即使 RocketMQ 重复投递（At Least Once），下游也不会重复恢复库存或重复更新订单状态。==
异常处理与死信队列：
==如果下游服务持续报错（如代码 Bug），消息重试 N 次后进入 DLQ（死信队列）。==
我们配置了告警监控，人工介入处理死信消息，确保数据不静默丢失。”
2. 结果 (Result)
性能提升：售后审核接口平均响应时间从 500ms 降低到 50ms，提升了 10 倍。
解耦：新增‘积分回收’功能时，只需新增一个订阅者，无需修改售后核心代码。
稳定性：在促销高峰期，即使短信服务宕机，核心退款流程依然正常进行，短信在服务恢复后自动补发，保证了最终一致性。”

### ==为什么用 RocketMQ 而不是 RabbitMQ 或 Kafka？==
回答要点：
对比 Kafka：Kafka 吞吐量极高，但单机支持百万级 Topic 能力弱，且==不支持事务消息==（早期版本），不适合这种对==可靠性要求极高==的金融/订单场景。
对比 RabbitMQ：RabbitMQ 延迟低，但在==海量消息堆积时性能下降明显，且原生不支持事务消息==（需借助插件或确认机制模拟）。
选择 RocketMQ：
原生支持事务消息：完美解决==分布式事务==一致性问题。
高可靠：支持同步刷盘、主从同步，消息不丢失。
削峰填谷：在售后高峰期（如大促后退货潮），能缓冲流量，保护下游库存和订单服务。
### Q2: 如何保证消息不丢失？
回答要点：
生产端：==使用事务消息，只有本地事务成功才 Commit。==
Broker 端：配置同步刷盘（SYNC_FLUSH）或至少同步复制（SYNC_MASTER），确保消息写入磁盘。
消费端：==手动 ACK 机制==。只有业务逻辑完全执行成功后，才返回 CONSUME_SUCCESS；如果报错，返回 RECONSUME_LATER，RocketMQ 会自动重试。
### Q3: 如果消费者一直消费失败怎么办？
回答要点：
RocketMQ ==默认重试 16 次==，间隔时间逐渐拉长（从几秒到几小时）。
如果 16 次后仍失败，消息==进入 %DLQ% 死信队列==。
我们的监控系统会监控死信队列数量，一旦有积压，立即报警。
运维/开发人员查看死信消息内容，排查是代码 Bug 还是脏数据，修复后通过后台工具重新投递或手动补偿。
### Q4: 什么是最终一致性？在这里怎么体现？
回答要点：
强一致性：售后单状态、订单状态、库存同时成功或同时失败（性能差，难实现）。
最终一致性：
用户点击退款，售后单状态先变为‘退款中’。
此时订单状态可能还是‘待收货’，库存还没恢复（中间状态）。
经过几百毫秒到几秒，消息被消费，订单变为‘已退款’，库存恢复。
只要系统不出永久性故障，最终所有数据会达到一致状态。
用户感知：前端展示‘退款处理中’，而不是立即显示‘成功’，给用户合理的预期。

## 3. 针对售后工单表数据量激增，采用 ShardingSphere-JDBC 按月分片，单表数据量从 2000 万降至 200 万，复杂查询性能提升 5 倍。
明白了！你是想在现有代码基础上，**假设已经实现了 ShardingSphere 分片**，想知道面试时如何讲述这个项目。我来帮你设计一套完整的面试话术。


> "我负责的是电商平台的售后微服务模块，基于 Spring Cloud 微服务架构。随着业务增长，售后工单表（aftersale）数据量快速增加，半年内达到 2000 万条记录。主要问题是：
> - ==按店铺==查询工单列表响应时间超过 2 秒
> - ==月度统计==报表查询经常超时
> - ==数据库 CPU 使用率==持续高于 80%
> 
> 所以我设计了基于 ShardingSphere-JDBC 的分库分表方案来解决这个问题。"

---


#### **分片策略设计**

> "我选择了**按月分片**的策略，具体实现如下：

==**① 分片键选择**==
```
- 分片字段：gmt_create（创建时间）
- 选择理由：
  • 90% 的查询都带时间范围条件（最近7天、本月等）
  • 数据自然按月增长，分布均匀，避免数据倾斜
  • 历史数据归档方便，可以按月份整体迁移
```


**② 分片算法配置**
```yaml
# application.yaml 中的配置
spring:
  shardingsphere:
    datasource:
      names: ds0,ds1
      ds0:
        type: com.alibaba.druid.pool.DruidDataSource
        driver-class-name: com.mysql.cj.jdbc.Driver
        url: jdbc:mysql://master:3306/aftersale_202401
      ds1:
        type: com.alibaba.druid.pool.DruidDataSource  
        driver-class-name: com.mysql.cj.jdbc.Driver
        url: jdbc:mysql://slave:3306/aftersale_202402
    
    sharding:
      tables:
        aftersale:
          actual-data-nodes: ds$->{0..1}.aftersale_$->{202401..202412}
          table-strategy:
            standard:
              sharding-column: gmt_create
              sharding-algorithm-name: month-inline
          database-strategy:
            standard:
              sharding-column: shop_id
              sharding-algorithm-name: database-mod
      
      sharding-algorithms:
        month-inline:
          type: INLINE
          props:
            algorithm-expression: aftersale_$->{gmt_create.format('yyyyMM')}
        database-mod:
          type: MOD
          props:
            sharding-count: 2
```


**③ 为什么这样设计？**
- **表分片**：按月拆分，每月一个表 `aftersale_202401`、`aftersale_202402`...
- **库分片**：按 shop_id 取模分到 2 个库，实现读写分离
- **单表数据量**：从 2000 万降至约 200 万/月（假设每月新增 150-200 万）

---

#### **数据迁移方案**

> "分片实施前，需要迁移历史数据，我设计了**三步走方案**：

**Step 1: 双写阶段**（1周）
```java
// 在 AfterSaleDao.save() 中同时写入旧表和新分片表
public String save(AfterSale bo, UserDto user) {
    // 1. 写入原表（保证业务不中断）
    AfterSalePo oldPo = CloneFactory.copy(new AfterSalePo(), bo);
    oldTableMapper.save(oldPo);
    
    // 2. 写入新分片表（ShardingSphere 自动路由）
    AfterSalePo newPo = CloneFactory.copy(new AfterSalePo(), bo);
    shardingMapper.save(newPo);
    
    return String.format(KEY, bo.getId());
}
```


**Step 2: 历史数据迁移**（离线进行）
```python
# 使用 Python 脚本批量迁移
for month in range(1, 13):
    # 从旧表读取某月数据
    data = read_from_old_table(f"WHERE gmt_create >= '2024-{month:02d}-01'")
    
    # 写入对应分片表
    write_to_sharding_table(f"aftersale_2024{month:02d}", data)
    
    # 校验数据一致性
    verify_count(old_count, new_count)
```


**Step 3: 切换流量**
- 灰度发布：先切 10% 流量到新分片，观察 1 天
- 逐步扩大：30% → 50% → 100%
- 验证无误后下线旧表"

---

#### **性能优化措施**

> "分片后我还做了以下优化：

**① 索引优化**
```sql
-- 针对高频查询场景建立复合索引
CREATE INDEX idx_shop_status_time ON aftersale (shop_id, status, gmt_create);
CREATE INDEX idx_customer_time ON aftersale (customer_id, gmt_create DESC);

-- 覆盖索引优化（避免回表）
CREATE INDEX idx_cover_query ON aftersale (shop_id, gmt_create) 
INCLUDE (status, type, after_sale_sn);
```


**② 分页查询优化**
```java
// 问题：深分页性能差（LIMIT 100000, 10）
// 解决：使用游标分页
@Service
public class AfterSaleService {
    public List<AfterSale> queryByCursor(Long shopId, LocalDateTime startTime, 
                                          Long lastId, int pageSize) {
        // 基于上次查询的最后一条 ID 继续查询
        return afterSalePoMapper.findByShopIdAndTimeAfter(
            shopId, startTime, lastId, PageRequest.of(0, pageSize)
        );
    }
}
```


**③ 统计查询优化**
```java
// 月度统计改为异步预计算
@Scheduled(cron = "0 0 2 * * ?") // 每天凌晨2点
public void calculateDailyStats() {
    // 将统计结果存入宽表
    StatsDTO stats = afterSaleDao.calculateTodayStats();
    statsWideTableMapper.insert(stats);
}

// 查询时直接读宽表，避免跨分片聚合
@GetMapping("/stats/monthly")
public MonthlyStats getMonthlyStats(@RequestParam String month) {
    return statsWideTableMapper.findByMonth(month);
}
```
"

---

### 3️⃣ **效果对比**（30秒，用数据说话）

> "优化后的效果非常明显：

| 指标 | 优化前 | 优化后 | 提升 |
|------|--------|--------|------|
| 单表数据量 | 2000 万 | 200 万/月 | ↓ 90% |
| 店铺工单查询 | 2.1s | 380ms | ↑ 5.5倍 |
| 月度统计查询 | 超时(>10s) | 1.2s | ↑ 8倍+ |
| 数据库 CPU | 85% | 35% | ↓ 59% |
| QPS 承载能力 | 500 | 2200 | ↑ 4.4倍 |

特别是大促期间（如双11），系统稳定性明显提升，没有出现数据库瓶颈。"

---


#### **挑战1：跨分片查询性能问题**

> **面试官可能问**："如果需要查询全量数据怎么办？"

> **你的回答**：
> "确实，跨分片查询是最大痛点。我的解决方案是分场景处理：

**场景1：平台端需要全局统计**
```java
// 方案：异步汇总到宽表，避免实时跨分片查询
@EventListener
public void onAfterSaleCreated(AfterSaleEvent event) {
    // 发送消息到 MQ
    mqProducer.send("aftersale.stats.topic", event);
}

// 消费者异步更新统计表
@RabbitListener(queues = "aftersale.stats.queue")
public void updateStats(AfterSaleEvent event) {
    statsService.incrementCounter(event.getShopId(), event.getMonth());
}
```


**场景2：必须实时跨分片查询**
- 使用 ShardingSphere 的==**广播表**==功能，将店铺信息表广播到所有分片
- 对于少量跨分片查询，接受一定的性能损耗（1-2s）
- 添加查询超时保护，避免拖垮数据库"

---

#### **挑战2：分布式事务问题**

> **面试官可能问**："分片后如何保证事务一致性？"

> **你的回答**：
> "我们采用了==**最终一致性**==方案：

**本地事务 + MQ 补偿**
```java
@Transactional
public void processReturn(AfterSale afterSale) {
    // 1. 创建售后单（本地事务）
    afterSaleDao.save(afterSale, currentUser);
    
    // 2. 发送消息触发退款（MQ 保证最终一致）
    refundEventPublisher.publish(new RefundEvent(
        afterSale.getOrderId(), 
        afterSale.getAmount()
    ));
}

// 退款服务消费消息
@RabbitListener(queues = "refund.queue")
public void handleRefund(RefundEvent event) {
    try {
        refundService.process(event);
    } catch (Exception e) {
        // 重试机制：最多重试 3 次
        if (retryCount < 3) {
            throw e; // 触发 MQ 重试
        } else {
            // 记录到死信队列，人工介入
            deadLetterService.record(event);
        }
    }
}
```


对于强一致性场景（如库存扣减），使用了 Seata 的 AT 模式，但会牺牲一定性能。"

---

#### **挑战3：JPA 与 ShardingSphere 兼容性**

> **面试官可能问**："JPA 和 ShardingSphere 一起用有什么坑吗？"

> **你的回答**：
> "有几个需要注意的点：

**问题1：分页查询性能**
```java
// ❌ 错误写法：深分页会查询所有分片再合并
Page<AfterSale> page = repository.findAll(PageRequest.of(1000, 10));

// ✅ 正确写法：限制最大页数 + 游标分页
if (pageNum > 100) {
    throw new BusinessException("请使用游标分页");
}
```


**问题2：JOIN 查询限制**
```java
// ❌ ShardingSphere 不支持跨分片 JOIN
@Query("SELECT a FROM AfterSale a JOIN OrderItem o ON a.orderItemId = o.id")

// ✅ 改为应用层组装
AfterSale afterSale = afterSaleDao.findById(id);
OrderItem orderItem = orderItemDao.findById(afterSale.getOrderItemId());
```


**问题3：ID 生成策略**
```java
// ❌ 不能用自增 ID（不同分片会冲突）
@GeneratedValue(strategy = GenerationType.IDENTITY)

// ✅ 使用雪花算法
@Id
private Long id; // 由 ShardingSphere 的 SNOWFLAKE 算法生成
```
"

| 问题                             | 回答要点                                              |
| ------------------------------ | ------------------------------------------------- |
| 为什么选 ShardingSphere 而不是 MyCat？ | ==ShardingSphere 是 JDBC 层，对应用透明；MyCat 是代理层，运维复杂== |
| 分片键怎么选？                        | 看查询场景、数据分布、是否均匀                                   |
| 如何处理热点数据？                      | 二级缓存（Redis）、局部热点单独分片                              |
| 扩容怎么做？                         | 提前预留分片、使用弹性分片算法                                   |
| 监控怎么做的？                        | ShardingSphere-UI + Prometheus + Grafana          |
| 备份恢复策略？                        | 按分片备份、XtraBackup 热备                               |

---


## ==4. 引入Redis 多级缓存 + Bloom Filter，售后单查询接口QPS 从 500 提升至 2000+。==
在 OOMall 电商平台的售后模块中，有一个高频接口：==根据售后单号查询售后详情==。这个接口的访问模式是：
==读多写少==：售后单一旦生成，后续只有状态变更，但查询次数远多于更新。
==热点==数据明显：最近几天创建的售后单被频繁查询，历史单查询较少。
存在==恶意请求==：攻击者可能使用不存在的售后单号大量请求，导致缓存穿透。

原始架构：请求直接打到 MySQL，随着数据量增长（百万级），QPS 峰值只有 500 左右，响应时间约 200ms，==数据库 CPU 经常飙高==。

解决方案：==多级缓存 + Bloom Filter==
我们设计了 Caffeine（本地缓存）→ Redis（分布式缓存）→ MySQL 的三级架构，并引入 Bloom Filter 解决缓存穿透问题。

#### Q1：为什么不用 Redis 的布隆过滤器模块（RedisBloom）而用 Guava 本地布隆？

> 因为售后单号总量约 1000 万，Guava 本地布隆过滤器内存占用约 100MB，每个服务实例都加载一份，总内存开销可控（10 个实例约 1GB）。而 RedisBloom 需要网络调用，会增加一次延迟。我们选择本地布隆，直接内存判断，速度更快。而且布隆过滤器只需要每天全量重建一次，增量更新通过 MQ 同步，实现简单。

#### Q2：多级缓存中，本地 Caffeine 的 TTL 为什么设 60 秒？会不会导致数据不一致？

> 60 秒是基于业务容忍度：售后单状态变更后，允许最多 60 秒的短暂不一致。因为售后单查询对实时性要求不高（用户刷新一下就能看到最新状态）。同时，当状态变更时，我们会通过 MQ 广播删除本地缓存，将不一致窗口缩短到几百毫秒。TTL 60 秒只是兜底。

#### Q3：布隆过滤器每天重建一次，如果重建期间有新增售后单，会导致新单被误判为不存在吗？

> 会。因此我们采用**增量更新**：除了每天全量重建，还通过监听 MQ（售后单创建事件）实时将新 ID 添加到本地布隆过滤器中。由于布隆过滤器不支持删除，我们只做添加，不会误删。对于已经存在的 ID，无需更新。

#### Q4：QPS 从 500 提升到 2000+，这个数据是怎么测出来的？是理论值还是压测值？

> 我们使用 JMeter 在预发环境进行了压测。模拟 500 个并发线程，持续 5 分钟，记录平均 QPS。优化前单级 Redis 接口 QPS 约 520，优化后达到 2150。同时我们对比了数据库的负载，优化前数据库 CPU 使用率 80%，优化后降至 15%。

#### Q5：如果本地缓存和 Redis 同时存在同一个 key 的数据，但值不同，以哪个为准？

> 我们设计为==**以 Redis 为准**==。因为本地缓存是 Redis 的副本，写入时先更新数据库，再删除 Redis，然后广播删除本地缓存。读取时，本地缓存未命中才会查 Redis，所以不会出现本地和 Redis 同时有值且不一致的情况（因为本地有值就不会查 Redis）。如果因为广播丢失导致本地缓存残留旧数据，TTL 60 秒后自动过期，最终一致。

#### Q6：布隆过滤器误判导致一个不存在的 ID 穿透到数据库，你们怎么处理？

> 首先，误判率极低（0.01%），100 万次请求中约有 100 次误判。对于这些误判的请求，会穿透到 Redis 和数据库，但数据库查询结果为空，我们会在 Redis 中缓存空值（TTL 5 分钟），后续相同 ID 再次请求时，Redis 直接返回空，不会再查数据库。这样误判的影响被限制在第一次请求。

## 5. 基于 AOP+ 自定义注解实现用户身份校验和部门权限隔离，自动拦截非法请求，减少 60% 重复鉴权代码，支持部门隔离校验，确保跨部门数据访问安全。
电商平台有多个商户和内部部门（如售后部、财务部、仓储部），不同角色只能查看和操作自己部门内的售后单、退款单等数据。原本==每个接口都需要先校验==登录态，==再从数据库中查==出用户所属部门，然后与请求的目标资源部门进行比对。代码重复度很高，并且容易遗漏。

b. 问题剖析
==代码冗余==严重：每个 Controller 方法开头都有 checkLogin()、checkDepartment() 等重复逻辑，平均每个接口 10～20 行样板代码，占比约 60%。
==维护困难==：权限规则变更时，需要修改所有相关接口，容易改漏，且容易引入 bug。
部门隔离逻辑分散：部门归属判断散落在各处，无统一出口，可能导致跨部门数据泄露风险。
==缺乏扩展性==：未来如果需要增加角色、岗位等维度，改造工作量极大。

c. 方案构思
方案二：自研 AOP + 自定义注解。
我设计了一个 @RequirePermission 注解，支持以下属性：

roles：允许的角色列表（可选）

departmentIsolation：是否开启部门隔离，默认为 true

resourceType：资源类型（如 AFTER_SALE_ORDER），用于从请求中提取目标部门 ID

切面逻辑如下：

从请求头中解析 JWT Token，获取当前用户的 ==userId 和 departmentId。==

如果注解==配置了 roles==，则校验当前用户角色==是否在允许列表==中。

如果 ==departmentIsolation = true==，则从请求参数或路径变量中提取目标资源所属的部门 ID（例如从售后单号查出所在部门），与用户 departmentId 比对，不一致则抛出 AccessDeniedException。

通过后放行请求。

业务接口只需加一行注解，例如：


```java
@RequirePermission(roles = {"售后专员"}, departmentIsolation = true, resourceType = "AFTER_SALE_ORDER")
public Result getOrderDetail(Long orderId) { ... }
```
d. 复盘总结
效果：所有接口的鉴权代码从平均 15 行减少到 1 行注解，重复代码量减少约 60%；部门隔离统一处理，上线后未出现跨部门数据泄露事故。

性能：切面中仅有一次缓存查询（用户信息放在线程本地）和一次 Redis/数据库查询资源部门，耗时增加 < 5ms，可接受。

改进方向：

将权限规则（角色、部门关系）存储在配置中心或数据库，支持热更新，而不用重新部署。

集成 Spring Security 的 SecurityContextHolder，统一用户身份存储，便于与其他安全组件协作。

增加审计日志，记录所有被拦截的非法请求，用于安全分析。