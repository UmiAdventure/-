[[fb 工具和入门/CS61A/00 前言|00 前言]]
#python
## 6.1 与C语言的区别
- 不需要编译，用解释器直接运行`python hello.py`
- 不用标准库
- 不用main函数
- 不用分号
- ……

引用标准库：`import cs50`
引用标准库中的某个函数：`from cs50 import get_string``
如果自己写的程序中有函数名称与引用库中某个函数的名称相同，可以使用第一种引用方法，在要使用库中的函数时写：`cs50.get_string`



## 6.2 变量
变量类型
- bool
- int 
- float 
- str
只能通过赋值来声明变量
==python不需要单独声明变量，因此要注意在第一次使用变量时它的作用域==
## 6.3 python实现

### 1.hello world
![[Pasted image 20240702174030.png]]
```
print("hello, world")
```
- 不用显式动换行符
如果<u>不希望自动换行</u>，可以在print函数中添加一个参数end（事实上，Python默认参数end的值是`\n`）
如：
`print("Name: ", end="")
如果<u>希望给一个空行</u>，可以直接调用print（）

- 可以使用乘法
```
print("?" * 4)
```
这样打印出来的4个？是在同一行

- 字符串可以使用单引号或双引号

- Python中的lower和upper函数可以处理整个字符串，而不是单个字符：
```
before = input("Before: ")
after = before.upper()
print(f"After:  {after}")
```


### 2.字符串
![[Pasted image 20240702173614.png|300]]
```
answer = input(What's your name? )
```
2.1
用+连接两个输出
```
print("hello, " + answer)
```
2.2
外面一个逗号表示接下来是第二个变量，Python会自动在两个变量之间加空格
```
print("hello,", answer)
```
2.3
格式化字符串：f字符串。替换掉花括号里的内容
```
print(f"hello, {answer}")
```


### 3. 计算
不能使用++和--

input()函数获得的都是字符串
把字符串转化成整数：`int()`

不会发生截断
==所以如果不希望int变成浮点数，使用地板除//==
示例：
```python
a = 10
a /= 2 # a = 5.0
```


打印浮点数精度：`print(f"z:50f")

不存在整数溢出问题

### 4. 条件
- Python的缩进是有具体意义的、强制的
- 注意python中除了0，都是True

- 使用if、elif、else
```python
if x < y:
	print("x is less than y")
elif x > y:
	print("x is greater than y")
else:
	print("x is equal to y")
```

- ?:的功能还可以实现：
```
letters_only = True if input().isalpha() else False
```

- 可以使用`==`比较两个字符串
	回忆一下为什么C语言中不可以——因为字符串比较的是地址

- 可以使用`or`代替`||`

- 可以使用`not`，如：`if not num == 1

### 5. 列表
```
if s in ["y", "yes"]:
    print("Agreed.")
elif s in ["n", "no"]:
    print("Not agreed.")
```



### 6. 循环

==for循环：==

for条件可以写成：`for i in [0, 1, 2]:

这里条件里的变量不一定要是数字：
```
for c in before:
    print(c.upper(), end="")
```
对于只需要计数时，更常见的写法是：
```
for i in range(3):
    print("meow")
```
在Python中，如果某个变量你不关心它的值实际是多少，如上面的`i`，可以把它写作`_`（下划线）

如果步长不是1，这样写：
```
for i in range(0, 100, 2):
```
三个变量表示从0开始，到==100-1==，i每次+2

通用地
`range(start, stop, step)` 函数：这个函数生成一个从start（包括）开始到stop（不包括）结束的整数序列，步长为step。如果step省略，默认为1。


==for循环的else条件：==
对于一个有break的for循环，如果循环完整地走完了，没有通过break跳出，那么满足else条件
注意这里的else是与循环对应的，注意缩进
```
for n in names:
	if name == n:
		print("Found")
		break
else:
	print("Not found")
```
实际上这个代码有更简单的实现


==while循环==
`while True`
Python中，True首字母大写


==没有do while循环==
可以通过while True和break来实现do while做的事

### 7. 函数
Python同样从上到下理解
虽然main函数不是必要的，但是推荐的
注意，需要自己调用main函数，通常在最后调用

使用def定义函数

```
def main():
    meow(3)


def meow(n):
    for i in range(n):
        print("meow")

main()
```

### comments
单行注释#
多行'''或"""


## 6.4 异常(exception)
不仅可以返回某个值表示错误，也可以处理异常错误
示例代码：
```
def get_int(prompt):
    while True:
        try:
            return int(input(prompt))
        except ValueError:
            pass
            //print("Not an integer")
```



## 6.5 列表list
- list自己管理内存
- list自带一些函数`average = sum(scores) / len(scores)
- 可以要一个初始为空的list
```
scores = []
for i in range(3):
    score = get_int("Score: ")
    scores.append(score)
```
- 增删元素
```
list.append(n)
list.insert(i,n)
```
- 可以直接在list里线性搜索
```
if name in names:
    print("Found")
else:
    print("Not found")
```
- list comprehension
```
nums = [x for x in range(50)]
```


## ==6.6 字典(dict)==
- 可以用花括号来创建字典
- Python允许对字典进行检索
- 可以更改字典：`people["John"] = "999"
- 可以增加字典：`people["Lily"] = "999"
- 可以有字典列表，下面代码1中people是一个字典列表

代码示例1：
```
people = [
    {"name": "Carter", "number": "+1-617-495-1000"},
    {"name": "David", "number": "+1-617-495-1000"},
    {"name": "John", "number": "+1-949-468-2750"},
]

# Search for name
name = get_string("Name: ")

for person in people:
    if person["name"] == name:
        print(f"Found {person['number']}")//----------注意number用的是单引号
        break
else:
    print("Not found")
```

代码示例2：
```
people = {
    "Carter": "+1-617-495-1000",
    "David": "+1-617-495-1000",
    "John": "+1-949-468-2750",
}

# Search for name
name = get_string("Name: ")
if name in people:
    print(f"Number: {people[name]}")
else:
    print("Not found")
```

![[Pasted image 20240704222957.png|400]]
在上面的示例1中key是"name"和"number"；
示例2中key是具体的名字。


- 在字典中使用for循环
对于上面示例2中的字典：

1. 可以用循环遍历字典的key
```
for person in people:
	print(person)
```
2. 可以用循环遍历字典全部，通过使用`.items()`把字典变成list，在这个过程中，顺序可能会被打乱
```
for person, number in people.items():
	print(number)
```
![[Pasted image 20240705102941.png]]
![[Pasted image 20240705103050.png]]

## ==6.7元组==(tuple)
元组是一种数据结构
here is a list of tuples：
![[Pasted image 20240705100713.png|300]]
（）内是一个元组
![[Pasted image 20240705101054.png]]

## 6.8 命令行参数
sys里有argv的模块(module)
所以可以这样调用`from sys import argv

注意，终端命令里的"python"不属于argv

例1：
```
for i in range(len(argv)):
    print(argv[i])
```

例2：
```
for arg in argv:
    print(arg)
```



## 6.9 面向对象编程
在==面向对象编程==的语言中，变量可以有内置的功能
如Python的str自动带有大小写转换等功能
When a function belongs to a specific _object_, it is known as a _method_.

![[Pasted image 20240705103833.png]]
一定要用`.`号

![[Pasted image 20240705104306.png]]

所谓面向对象编程就是因为对象是最重要的，并不把对象传入函数，而是通过对象调用函数
`object.method()'

![[Pasted image 20240705105336.png]]

![[Pasted image 20240705105900.png]]
