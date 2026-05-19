# 1 MyBatis
## ORM映射
![[Pasted image 20251015085158.png]]

## 结构
![[Pasted image 20251111104617.png|400]]
mapper：
只是定义了接口，实现有两种方式1.xml，2.annotation
- xml支持动态sql，注解不支持
- xml需要在配置文件指定xml文件，注解
### xml
![[Pasted image 20251111105452.png]]
xml有默认对应，如上图，对象GoodsMapper对应GoodsMapper.xml，方法findGoods对应id（标识方法需要三个参数
![[Pasted image 20251111105839.png]]
xml示例[[5.2 Mapper接口和XML配置.pdf]]
### annotation
映射标注
![[Pasted image 20251111113614.png|400]]
#### 1. @Insert / @Update / @Delete / @Select（SQL 执行注解）

- 关键属性：
    - `value`：必填，填写 SQL 语句（支持 #{} 占位符，自动防 SQL 注入）；
    - `timeout`：可选，设置 SQL 执行超时时间（单位：秒）；
- 示例
    ```java
    @Insert("insert into goods_product(name, shop_id) values(#{name}, #{shopId})")
    int addProduct(String name, Integer shopId);
    ```
#### 2. @ResultMap（结果映射引用）

- 核心作用：复用已定义的结果映射（比如你代码中 `@ResultMap("FullProductMap")`），避免重复写 `@Results`；
- 关键属性：`value` 填写已定义的 `@Results` 的 `id` 值；
- 注意：必须先通过 `@Results(id="xxx")` 定义映射，才能用 `@ResultMap` 引用。

#### 3. @Sql（可重用 SQL 片段）

- 核心作用：抽取通用 SQL 片段（比如重复的字段列表、查询条件），减少冗余；
    ```java
    // 定义可重用字段片段
    @Sql(id = "productColumns", value = "id, name, shop_id, original_price")
    // 引用片段
    @Select("select ${@SqlProvider@productColumns} from goods_product where id=#{id}")
    ProductPo getProductById(Integer id);
    ```


## 原理
mapper对象调sqlSession进行数据库操作

代码示例
![[Pasted image 20251016102436.png]]
![[Pasted image 20251016103822.png]]配置文件声明，让mybatisproductdao/separateproductdao构造


# 2 JPA
hibernate改可以直接改，需要定义增删查。JPA提供一组增删查的接口标准。
Spring Data JPA用Spring Data处理数据库数据。

接口：
![[Pasted image 20251016105555.png]]

允许用命名的方式做限定
![[Pasted image 20251016111720.png]]

写insert要手动把id置空，因为hibernate是把update和insert用的同一个

jpQuery
查entity类而非数据表，返回的是对象

## spring事务
目的：实现acid
使用mvcc，不可同时写可同时读
