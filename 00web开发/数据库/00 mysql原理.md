## 1 存储
### 1.1 两个存储引擎：
- MYISAM
	- 不支持事务
	- 不支持行级事务
	- 无法支持高并发
- InnoDB
	- mysql5之后默认引擎

### 1.2 逻辑存储
以表来存储，每个<u>表空间</u>分为三个<u>段</u>，再分extend，page
一个extend 1M
一页 16k
![[Pasted image 20251111145352.png|500]]
#### 段
- leaf node segment：存记录
- non-leaf node segment：索引
- rollback segment：事务回滚数据

#### 页
mysql以page为单位管理（从磁盘一次读一页
结构：
![[Pasted image 20251111145854.png]]
记录是一个单向链表，按主键顺序
page directory目录表，记录主键及其地址。查找方法：二分法


## 2 索引
InnoDB分主键和索引，==按主键存储==
### 主键索引
mysql主键处理用的是平衡的B+树
叶子结点是一个页，page之间是双向链表。记录和页都是顺序的。
非叶子结点就是索引
![[Pasted image 20251111150159.png]]

### 分裂
如在上表中插入70
![[Pasted image 20251111150530.png]]
如果中间结点也满了，会长高
（这种情况比较少，因为mysql扇出16k是很大的）
![[Pasted image 20251111150636.png]]
为了减少分裂，尽量按主键顺序插（这样叶子结点不会分裂）。这决定在设计时使主键自增。

删除：数据的删除也会导致非叶子结点的改变
这决定在设计时，不删数据，==只逻辑删除==

### 辅助索引
也是B+树，先在辅助的树找主键，再到主键树找
无法顺序，故插入代价很大，设计时==尽量不用辅助索引==
![[Pasted image 20251111151730.png]]



## 3 事务
### ACID
![[Pasted image 20251111151954.png|400]]

### 事务级别
![[Pasted image 20251111152113.png]]
mysql默认的是repeatable read，实现方法：加锁
- 共享锁S锁
- 排它锁X锁
![[Pasted image 20251111152852.png]]

read commited只加共享锁



## 4 MVCC
### repeatable read
即在一个事务结束之前重复读的数据都是一样的。例：
```
1：开启事务
	插入a
	提交事务
2：开启事务
	查询-结果为a
3：开启事务
	update为b
4：开启事务
	查询-结果为a
2：查询-结果为a
	update-无法update直到3提交
3：提交事务
2：（执行update）查询-结果为b
4：查询-结果为a
```

可以发现MVCC没有给读加锁。方法：在读的时候做快照

#### 结构
除数据外，还有事务id，指针
事务id记录哪个事务修改了
当更新数据时，把表中原有数据移入undo log
![[Pasted image 20251111160434.png|400]]
删除则做个标记，其它不变
![[Pasted image 20251111160642.png|400]]



#### readview
![[Pasted image 20251111160805.png|400]]
查询规则：
对于某个事务来说：
![[Pasted image 20251111161226.png|300]]

如果不可见，则顺着链表查上一条


#### 问题
![[Pasted image 20251111162143.png]]
如果每个事务都对库存量-1，最后修改的只有-1

## read commited
不在第一次读的时候生成read view，而是在每一次select的时候生成read view