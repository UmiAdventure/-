# chapter 1
- 所有计算都始于三点：信息的表示、处理的逻辑、设计抽象来管理逻辑的复杂性

- the zen of python>https://peps.python.org/pep-0020/

- `<Control>-P`（上一个）和 `<Control>-N`（下一个）浏览该历史记录。使用 `<Control>-D` 会退出会话并丢弃此历史记录


- Python 代码由表达式和语句组成，从广义上讲，计算机程序由以下指令组成

计算一些值
执行一些操作
语句通常描述操作，Python 解释器每执行一条语句，计算机就会执行相应的操作。另外，表达式通常用于描述计算

- 函数是对象，对象是函数，解释器是二者的实例

- operator  模块提供了中缀运算符对应的函数

- python函数库>http://docs.python.org/py3k/library/index.html

- python代码风格指南>http://www.python.org/dev/peps/pep-0008

- 抽象函数的三个核心属性通常对掌握其使用很有帮助。函数的域 domain 是它可以接受的参数集合；范围 range 是它可以返回的值的集合；意图 intent 是计算输入和输出之间的关系（以及它可能产生的任何副作用）
	- 例`sum_squares` 的任何平方函数应具有以下属性：
	- **域** 是任意单个实数。
	- **范围** 是任意非负实数。
	- **意图** 是计算输入的平方作为输出。

- truediv(/)   floordiv(//)
```
>>> from operator import truediv, floordiv
>>> truediv(5, 4)
1.25
>>> floordiv(5, 4)
1
```
