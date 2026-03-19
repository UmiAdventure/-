

## 静态变量
如pi，不希望被对象改变
```java
public class Circle {

    double r; // 半径
    static double pi = 3.14; // 静态变量, 所有圆对象共享它

    public Circle(double r) {
        this.r = r;
    }
    
    double area() {
        return pi * r * r;
    }
}
```


## 继承
### 构造
**子类不会继承父类的任何构造方法**，只能通过 `super()` 关键字调用父类的构造方法，完成父类部分的初始化。
如果子类构造方法中**没有显式调用 `super()` 或 `this()`**，编译器会自动在子类构造方法的第一行插入 `super()`
```java
/ 父类（默认隐式无参构造）
class Parent {}

// 子类（编译器自动插入 super()）
class Child extends Parent {
    public Child() {
        // 编译器隐式添加：super(); 
    }
}
```
构造方法的执行顺序为：父类构造方法 → 子类构造方法

父类同时有「无参 + 带参」构造（灵活）
子类可自由选择调用父类的无参构造（`super()`）或带参构造（`super(参数)`）

如果父类没有显式定义无参构造（仅写了带参构造），子类构造方法**必须显式调用父类的带参构造**（`super(参数)`），否则编译报错。



### 类型转换
1. Object 是所有其它类型直接或间接的父类型，定义 class 时，不写 extends 这个类也是继承自 Object
```mermaid
graph BT
a(Object)

d1(家电)
d2(动物)
e11(电视)
e12(冰箱)
e21(猫)
e22(狗)
d1 --> a
d2 --> a
e11 --> d1
e12 --> d1
e21 --> d2
e22 --> d2
```

- 顺箭头方向（==向上==）隐式转换，即==子类可以用它的更高层的类型代表==，表达一种**是一个**的关系
    - 例如一个猫对象，可以隐式转换为动物
        Animal a = new Cat(); // 用父类型的变量 a 代表了一只猫对象  
        Object b = new Cat(); // 用祖先类型的变量 b 代表了一只猫对象
- 逆箭头方向（==向下==）首先要符合**是一个**规则，然后用==显式强制转换==
    - 如果一个动物变量，它代表的**是一个**猫对象，可以通过强制转换还原成猫
        Animal a = new Cat();  
        Cat c = (Cat) a;
    - 如果一个动物变量，它代表的**是一个**猫对象，即使强制转换，也不能变成狗，编译不报错，但运行就会出现 ClassCastException
        Animal a = new Cat();  
        Dog d = (Dog) a;
为什么需要向上转型？主要是为了使用父类统一处理子类型
例1：
```
static void test(Animal a) {  
      
}
```
这时，此方法既可以处理猫对象，也可以处理狗对象
```
test(new Cat());  
test(new Dog());
```
例2：用父类型的数组，可以既装猫对象，也装狗对象
```
Animal[] as = new Animal[]{ new Cat(), new Dog() };

```
#### 类型判断

Animal a = new Cat();

如果想知道变量 a 代表对象的实际类型，可以使用

```
System.out.println(a.getClass()); // 输出结果 class com.itheima.Cat
```
- ==getClass()== 是对象从 Object 类中继承的方法

如果想检查某个对象和类型之间是否符合【是一个】的关系，可以使用

```
Animals a = new Cat();  
Object b = new Cat();  
​  
System.out.println(a instanceof Cat);   // true  
System.out.println(a instanceof Dog);   // false  
System.out.println(b instanceof Animal);// true
```

经常用在向下转型之前，符合是一个的关系，再做强制类型转换


## 封装
### 权限控制
![[Pasted image 20251224144233.png]]
**顶级类**（直接定义在 `.java` 文件中的类）的访问修饰符确实只有 `public` 和默认


### javaBean
JavaBean 是 Java 中遵循特定设计规范的可重用组件，核心目标是实现数据封装、序列化、跨平台 / 跨框架复用
#### 规则
![[Pasted image 20251224145354.png|500]]
`Serializable` 是标记接口，仅用于告诉 JVM “该类对象可序列化”


#### 示例
```java
class Teacher implements Serializable {
    private String name; // 小写
    private boolean married; // 已婚
    private int age;

    public boolean isMarried() { // 对 boolean 类型，用这种 isXXX
        return this.married;
    }

    public void setMarried(boolean married) {
        this.married = married;
    }

    // get 方法 用来获取私有字段值
    public String getName() { // get 后面单词首字母要大写
        return this.name;
    }

    // set 方法 用来修改私有字段值
    public void setName(String name) {
        this.name = name;
    }

    public Teacher(String name, boolean married) {
        this.name = name;
        this.married = married;
    }

    public Teacher() {
    }
}
```

### 接口
1. 解决单继承问题
一个类只能继承一个父类，但是可以实现多个接口
![[Pasted image 20251224192731.png|300]]
2. 接口多态
	1. 用父类型代表子类对象，或者用接口类型来代表实现类对象
	2. 实现类重写接口
		- 方法重写时，要求：子类和实现类 方法访问修饰符 >= 父类和接口 方法访问修饰符
		- 接口的方法一般写抽象方法，省略了 public abstract
```java
interface E {
    void e(); // 抽象方法，没有方法体，只能是 public 的，省略了 public abstract
}
```

3. 封装
- 只能调用到接口中的方法，对实现类中的其它方法，一无所知
- 接口限制了只能通过方法来使用对象，不能直接访问对象的字段


## ==HashMap==
```java
public static String find3(String key) {
    Map<String, String> map = Map.of(
        "bright", "小明",
        "white", "小白",
        "black", "小黑"
    );
    return map.get(key);
}
```
- Map.of 用来创建不可变的 Map
	- 根据 key 获取 value，用 get(key) 方法
- 创建可变的 Map，用 new HashMap()
	- 存入新的 key，value，用 put(key, value) 方法
遍历：
```java
for (Map.Entry<String, String> e : map.entrySet()) {
    // e.getKey()    获取 key
    // e.getValue()  获取 value
}
```


