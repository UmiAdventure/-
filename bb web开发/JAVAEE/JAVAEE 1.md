# 00 概述
JAVAEE是什么？一种开发的规范

![[Pasted image 20251010205701.png]]
![[Pasted image 20251010205718.png]]


## ==体系结构==

![[Pasted image 20251015080458.png|400]]
### 最简单的分层体系结构
- ==controller层：springmvc框架，和前端通信，合法性校验==
	- dto：data transfer object按照界面设计
- ==service层：springbean，写业务代码==
	- bo/do: business/ domain object 
- ==dao层：redis，增删改查==
- ==mapper层：mybatis，访问数据库==（mybatis-generator可自动生成本层）
	- po: persistent object定义从数据库查找结果的格式，关系到数据存储
每一层只能访问下一层
### object
dto和vo是前端的传入和返回值，都与界面有关
po是存数据库的
dto写面向对象逻辑用到的
因此需要大量的对象拷贝，spring提供BeanUtils方法用的是动态拷贝机制，缺点慢。第三方工具==Mapstruct==，1写配置2搭框架，结果-编译前自动生成代码。自主编写框架CloneFactory

#### CloneFactory
下到.m2目录，编译生成到target目录，添加到source code


![[Pasted image 20251111143426.png]]
### 消息驱动体系结构
多服务，各种模块互相调用很麻烦，所以使用消息订阅。比如订单模块把order放消息，其它模块订阅它。
需要使用消息中间件完成。在controller层收到消息，数据库层发消息
阿里提供的==RocketMQ==

### 六边形体系结构
最外面：Adaptor层
最里层：对象
![[Pasted image 20251015085847.png]]


![[1.1 软件模块化 1.pdf]]

## ==api设计==
### ==restful==
![[Pasted image 20251023084312.png]]
patch是更新部分，put全部更新
![[Pasted image 20251011104609.png]]
![[Pasted image 20251023084844.png]]
![[Pasted image 20251011105435.png]]
在编程的时候需要根据要求修改http头的内容

#### 状态码
![[Pasted image 20251013122258.png]]
![[Pasted image 20251012122646.png]]
![[3.2 Resultful操作.pdf]]

### REST
![[Pasted image 20251015092134.png|500]]
并非关注功能，而是关注对资源的操作



## 两种技术栈
![[1.2 Spring技术栈.pdf]]

## 日志
在服务器上写代码，不能用system.out，一是效率低，二是要写进日志
使用slf4j调logback（为了防止logback被攻破的安全问题

### 日志等级
TRACE  ← 最详细 (包含所有级别)
  ↓
DEBUG  ← 调试信息
  ↓  
INFO   ← 普通信息 (生产环境默认)
  ↓
WARN   ← 警告信息
  ↓
ERROR  ← 错误信息 (只包含错误)

在配置文件（application.yalm）里修改当前包的日志等级
![[Pasted image 20251013090742.png]]
另外还可以设置日志语言
![[Pasted image 20251013092717.png]]
用logback.xml配置日志输出文件





# 01 spring基础
## 1.1 bean对象
### 作用域（scope）
![[Pasted image 20251012213350.png]]
### spring怎么识别bean对象
1.xml
2.注解@component
3.代码@configuration
![[Pasted image 20251012214001.png|200]]
![[Pasted image 20251011111504.png]]
![[Pasted image 20251011111528.png]]
推荐使用ApplicationContext

@Component与@Configuration
![[Pasted image 20251012211122.png]]



## 1.2 控制反转IOC/依赖注入
将对象的创建和依赖的建立交由==第三方容器来统一管理==，由容器负责对象创建、初始化和销毁，并负责设定对象间的依赖关系，也称为依赖注入
传统方法是对象自己控制，而IOC则是由容器，把控制权反转给spring
**让对象之间的依赖关系由外部来管理，而==不是对象自己new==依赖**。
### 依赖注入的核心好处

1. **解耦**：对象不再关心依赖如何创建，只关心如何使用，降低了类之间的耦合。
2. **灵活**：更换依赖时，只需修改 “注入” 的地方，不用修改使用依赖的类。
3. **易测试**：测试时可以传入 “模拟的依赖”（比如模拟一个支付成功的适配器），不用依赖真实的外部服务。

下面是一个没做依赖注入的例子，如果以后想换成微信支付（WeChatPayAdaptor），就必须修改 PaymentService 里的代码（把 new AliPayAdaptor() 改成 new WeChatPayAdaptor()），耦合度太高。
![[Pasted image 20251012131806.png]]

### 依赖注入如何匹配bean
Spring会为@Component对象构造函数的参数和@Bean方法的参数

在容器中查询对应==类型==的Bean对象，

• 如果查询结果刚好为一个，就将该bean装配给指定的对象

• 如果查询的结果不止一个，

• 如果指定了==@Qualify==，Spring框架会根据@Qualify的名称去匹配Bean对象的名称。

• Spring框架根据==变量的名称==来匹配Bean对象


### ==依赖注入的三种方式==
![[Pasted image 20251012130616.png]]
![[Pasted image 20251012135135.png]]
![[Pasted image 20251012135211.png]]
### autowired
告诉 Spring："我这里需要某个 Bean，请自动给我注入进来"
![[Pasted image 20251012215642.png]]
一般用在1.构造函数前；2.set方法前
![[1.7 控制反转IOC.pdf]]
## 1.3 spring生命周期
![[Pasted image 20251012211621.png]]
![[Pasted image 20251012220733.png]]
属性赋值：set
通常会使用的是框起来的一对接口

### 代码示例


## 1.4 servlet
### 原理
![[Pasted image 20251012122855.png|500]]
![[Pasted image 20251012122539.png]]
### Tomcat的并发
每个请求都是一个独立的线程，共享同一个servlet对象，因此servlet不能有属性
#### 线程池
![[Pasted image 20251012123235.png]]
tomcat经常设置的线程池4个参数：
1.根据硬件性能以及程序是io密集型/cpu密集型设定（io密集则可以在内存允许情况下开多点
3.池子都用了可以让人排队，如果等待队列也满了，就拒绝请求返回503
4.200个不是一直都开着，一直开着的是min，其它可以根据需求创建或销毁
![[Pasted image 20251012122935.png]]

#### 线程模型
![[Pasted image 20251012123618.png]]

BIO
![[Pasted image 20251012123642.png]]
read：读网络发来的httpRequest协议包
decode：把httpRequest包转成对象
compute：把httpRequest对象和生成的httpResponse对象一起送servlet的service方法，执行
encode：httpResponse对象转成包

BIO是把servlet处理的全过程都放在线程里，包括io，因此io产生阻塞会降低效率。每个线程有独立的SocketProcessor负责read和send
![[Pasted image 20251012124013.png]]


NIO则是把io放到线程外，acceptor接收包之后丢到事件列表，由一个另外的线程轮询列表，把读完的创建线程。
![[Pasted image 20251012124130.png]]
io密集型的应用会导致线程堵塞，解决-响应式编程

## ==响应式编程==
把程序看做数据流的处理而非解决功能
### 订阅/发布模式
发布者把数据发布到缓冲区，仅当缓冲区有数据，订阅者处理。发布者和订阅者之间不存在调用关系，因此不会阻塞。
### reactive core
把publisher实例化，两种：flux（多数据），mono（单数据）。subscriber类定义了几个方法，都是钩子函数。

### 数据流
三种东西：数据、完成符、错误符
### 例程：
![[Pasted image 20251204110717.png]]
![[Pasted image 20251204110806.png|500]]
创建发布者，创建订阅者，创建订阅关系

### 背压
避免发布者发布过快，订阅者负载太多（每个数据订阅者都开启一个新线程）
只有通过Request方法，订阅者才取数据（例程里注释掉的

## 1.5 maven
![[2.1 Maven简介.pdf]]



## 1.6 springboot
两个主要目的：简化配置、统一管理依赖
![[Pasted image 20251013105617.png]]
starter是jar包的合集

![[2.5 SpringBoot.pdf]]




## ==1.7 docker==
虚拟机虚的是物理地址，docker虚拟化环境，把环境当做容器
### 镜像和容器
镜像是不可修改的环境，容器是由镜像产生的可修改的，docker实际用的是容器，但容器的修改不会被保存

docker命令

产生镜像：使用dockerfile

### swarm集群
![[Pasted image 20251013190750.png|400]]



