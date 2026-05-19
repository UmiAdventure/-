以下是为有 C/Java 背景的开发者准备的 **Python 3 核心语法总结**，重点突出与 Java 的差异、常用数据结构及其方法，以及“静态方法”等概念。

---

## 一、基础差异速览

| 特性                | Python 3                        | Java / C                     |
|---------------------|---------------------------------|------------------------------|
| 变量声明            | 无需类型，直接赋值 `x = 10`     | 需要类型 `int x = 10;`       |
| 代码块              | 缩进（通常4空格）               | 花括号 `{}`                  |
| 语句结束            | 换行（无需分号）                | 分号 `;`                     |
| 注释                | `# 单行`，`"""多行"""`          | `//` `/* */`                 |
| 布尔值              | `True` / `False`（首字母大写）  | `true`/`false`               |
| 空值                | `None`                          | `null`                       |
| 逻辑运算符          | `and`, `or`, `not`              | `&&`, `||`, `!`              |
| 字符串              | 单引号/双引号均可，三引号多行   | 双引号为主                   |
| 类型检查            | `isinstance(x, int)`            | `instanceof`                 |
| 打印输出            | `print(x)`                      | `System.out.println(x)`      |

---

## 二、内置数据类型及其常用方法

### 1. 数值 (int, float, complex)
- 整数无上限（大整数自动支持）
- 除法：`/` 返回浮点数，`//` 返回整数商（向下取整）
- 幂运算：`**`
- 进制：`0b` 二进制，`0o` 八进制，`0x` 十六进制

### 2. 字符串 (str) —— **不可变**
```python
s = "hello"
# 常用方法
s.upper()           # "HELLO"
s.lower()           
s.capitalize()      
s.title()           
s.strip()           # 去除两端空白
s.replace("l","x")  # "hexxo"
s.split(",")        # 分割成列表
s.join(["a","b"])   # "a,b"  注意：用字符串作为连接符
s.find("e")         # 1，找不到返回 -1
s.index("e")        # 1，找不到抛异常
s.count("l")        # 2
s.startswith("he")  # True
s.endswith("lo")    # True
s.isdigit()         # 是否全为数字
len(s)              # 长度（函数，不是方法）
```
- 格式化：`f"name={name}"` (f-string)，`"{} {}".format(a,b)`，`"%s %d" % (s, n)`
- 切片：`s[1:4]`，`s[::-1]` 反转

### 3. 列表 (list) —— **可变，类似 ArrayList**
```python
lst = [1,2,3]
# 常用方法
lst.append(4)           # [1,2,3,4]
lst.extend([5,6])       # [1,2,3,4,5,6] 或使用 + 
lst.insert(0, 0)        # [0,1,2,3,4,5,6]
lst.pop()               # 移除并返回最后一个元素，可指定索引
lst.remove(3)           # 移除第一个值为3的元素
lst.index(4)            # 返回索引
lst.count(2)            # 计数
lst.sort()              # 原地排序
sorted(lst)             # 返回新列表
lst.reverse()           
lst.copy()              # 浅拷贝
lst.clear()
len(lst)
# 列表推导
squares = [x**2 for x in range(10)]
# 切片赋值
lst[1:3] = [100,200]
```

### 4. 元组 (tuple) —— **不可变，类似轻量级列表**
```python
t = (1,2,3)
# 方法极少：count, index
t.count(2)
t.index(2)
# 单元素元组需加逗号: (1,)
# 解包: a,b,c = t
```

### 5. 字典 (dict) —— **哈希表，类似 HashMap**
```python
d = {"a":1, "b":2}
# 常用方法
d.keys()        # dict_keys 可迭代
d.values()      
d.items()       # (key,value) 对
d.get("c", 0)   # 不存在返回默认值0，不抛异常
d.setdefault("c", 3)  # 若无则设置并返回
d.update({"d":4})     # 合并
d.pop("a")            # 移除并返回值
d.popitem()           # 随机移除一项
d.clear()
len(d)
# 遍历
for k,v in d.items():
    print(k,v)
# 字典推导
squares = {x: x**2 for x in range(5)}
```

### 6. 集合 (set) —— **无序不重复，类似 HashSet**
```python
s = {1,2,3}
# 常用方法
s.add(4)
s.remove(2)      # 不存在抛异常
s.discard(5)     # 不存在不抛异常
s.pop()          # 移除任意一个元素
s.union({3,4})   # 并集，返回新集合
s.intersection({2,3}) # 交集
s.difference({1})      # 差集
s.symmetric_difference({2,3})
s.issubset(...)
s.issuperset(...)
len(s)
# 集合推导
even = {x for x in range(10) if x%2==0}
```

### 7. 布尔型 (bool)
- `bool` 是 `int` 的子类，`True==1`, `False==0`，可参与算术运算。

---

## 三、控制流与函数

### 条件语句
```python
if condition:
    ...
elif other:
    ...
else:
    ...
```

### 循环
```python
# for 循环（迭代器）
for i in range(5):        # 0..4
for i in range(2,10,2):   # 2,4,6,8
for idx,val in enumerate(lst):
for key,val in d.items():

# while
while condition:
    ...
else:                    # 循环正常结束（无break）时执行
    ...
```

### 函数定义
```python
def func(a, b=10, *args, **kwargs):
    """文档字符串"""
    return a + b

# 调用
func(1)           # b=10
func(1,2,3,4,x=5) # args=(3,4), kwargs={'x':5}
```
- 返回值：若无 `return` 则返回 `None`
- 类型注解（Python 3.5+，仅提示，不强制）：
  ```python
  def add(x: int, y: int) -> int:
      return x + y
  ```

---

## 四、面向对象（简要）

```python
class MyClass:
    class_var = 100          # 类变量（类似静态变量）
    
    def __init__(self, value):   # 构造函数
        self.instance_var = value   # 实例变量
    
    def method(self):          # 实例方法
        return self.instance_var
    
    @classmethod
    def class_method(cls):     # 类方法（类似静态方法，可访问类变量）
        return cls.class_var
    
    @staticmethod
    def static_method():       # 静态方法（纯函数，无隐式参数）
        return "static"
```

- 继承：`class Child(Parent):`
- 访问控制：约定以单下划线 `_` 表示“保护”，双下划线 `__` 触发名称修饰（私有）
- `super()` 调用父类

---

## 五、“静态方法”相关概念

Python 中的静态方法使用 `@staticmethod` 装饰器定义，与 Java 的静态方法类似，但注意：

- **类方法** `@classmethod`：第一个参数是类本身（通常命名为 `cls`），可以访问类变量，也能被继承和重写。
- **静态方法** `@staticmethod`：无隐式参数，行为与普通函数几乎一样，只是挂在类的命名空间下。

```python
class Math:
    @staticmethod
    def add(a,b):
        return a+b

Math.add(3,5)   # 调用方式同 Java 静态方法
```

与 Java 区别：Python 中即使通过实例调用静态方法，也不会自动传入实例参数，仍然是普通调用。

---

## 六、常用内置函数（类似静态工具方法）

| 函数          | 说明                         |
|---------------|------------------------------|
| `len(x)`      | 长度                         |
| `type(x)`     | 返回类型                     |
| `isinstance(x, cls)` | 类型检查           |
| `range(start,stop,step)` | 生成整数序列     |
| `map(func, iterable)` | 返回迭代器，对每个元素应用函数 |
| `filter(func, iterable)` | 筛选               |
| `zip(*iterables)` | 并行打包成元组               |
| `enumerate(iterable)` | 产生 (索引,值) 对          |
| `sorted(iterable, key=..., reverse=...)` | 返回新列表 |
| `reversed(iterable)` | 反向迭代器                 |
| `sum(iterable)`, `max`, `min`, `any`, `all` | 聚合函数 |
| `abs(x)`, `round(x,ndigits)` | 数值操作               |
| `open(filename, mode)` | 文件操作                   |

---

## 七、重要语法特性

### 1. 列表/字典/集合推导式
```python
[x*2 for x in range(10) if x%2==0]
{k: v for k,v in zip(keys, vals)}
{x for x in [1,1,2,3]}
```

### 2. 生成器表达式（节省内存）
```python
sum(x*x for x in range(1000000))  # 圆括号，惰性求值
```

### 3. 切片操作（适用于 list, str, tuple）
```python
lst[start:stop:step]
# 省略 start → 开头，省略 stop → 结尾，负索引从右数
lst[::-1]  # 反转
lst[:5]    # 前5个
lst[5:]    # 从索引5开始
```

### 4. 异常处理
```python
try:
    risky()
except ZeroDivisionError as e:
    print(e)
except Exception:
    ...
else:
    # 无异常时执行
finally:
    # 总会执行
```

### 5. 上下文管理器（with 语句）
```python
with open("file.txt") as f:
    content = f.read()
# 自动关闭文件，类似 Java try-with-resources
```

### 6. 装饰器（高阶函数）
```python
def logger(func):
    def wrapper(*args, **kwargs):
        print("calling", func.__name__)
        return func(*args, **kwargs)
    return wrapper

@logger
def add(a,b):
    return a+b
```

### 7. 变量作用域
- LEGB 规则：Local → Enclosing → Global → Built-in
- 在函数内修改全局变量需 `global x`
- 修改嵌套函数的外层变量需 `nonlocal x`

---

## 八、常见陷阱与最佳实践

- **可变默认参数**：不要用 `def f(lst=[])`，应使用 `def f(lst=None)`
- **列表复制**：`new = old[:]` 或 `list(old)`，浅拷贝；深拷贝需 `copy.deepcopy`
- **字符串拼接**：大量拼接用 `''.join(list)`，不要用 `+`
- **布尔值判断**：`if x:` 会判断 `x` 是否为“真值”（`None`, `0`, `False`, `[]`, `{}`, `""` 均为假）
- **循环中修改列表**：不要边遍历边删除，应遍历副本 `for x in lst[:]`
- **整数除法**：`//` 向下取整，负数时注意：`-3//2 == -2`

---

## 九、快速参考：常见 Java → Python 映射

| Java                           | Python                          |
|--------------------------------|---------------------------------|
| `ArrayList<Integer>`           | `list = [1,2,3]`                |
| `HashMap<String, Integer>`     | `dict = {"a":1, "b":2}`         |
| `HashSet<String>`              | `set = {"a","b"}`               |
| `StringBuilder`                | 直接用 `list` 收集，最后 `''.join` |
| `System.out.println`           | `print()`                       |
| `Math.pow(2,3)`                | `2**3`                          |
| `Arrays.sort(arr)`             | `sorted(arr)` 或 `arr.sort()`   |
| `Integer.parseInt("123")`      | `int("123")`                    |
| `String.valueOf(123)`          | `str(123)`                      |
| `"a".charAt(0)`                | `"a"[0]`                        |
| `for (int i : arr)`            | `for i in arr:`                 |
| `if (x != null)`               | `if x is not None:`             |

---

掌握以上内容，你就能流畅地用 Python 3 完成大多数算法题了。如果遇到更具体的需求（如 `collections.deque`, `heapq`, `itertools` 等），可以随时查阅官方文档。祝你刷题顺利！