## enumerate
enumerate 是 Python 的内置函数，用于在遍历可迭代对象（如列表、元组）时，同时获取元素的索引和元素本身。
语法：
```python
enumerate(iterable, start=0)
```
iterable：要遍历的序列。
start：索引的起始值，默认为 0。
返回值：返回一个枚举对象，每次迭代产生一个包含 (index, element) 的元组。

在你的代码中：
```python
for i, element in enumerate(elements, 1):
    print(f"Element {i} ({element.category}):")
    print(element)
    print("=" * 60)
```
enumerate(elements, 1) 从 1 开始计数，所以 i 依次为 1, 2, 3, ...
element 是 elements 列表中的每个元素。
这样你就可以在循环中同时使用序号 i 和内容 element，方便打印每个元素的编号。