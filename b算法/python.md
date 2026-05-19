没问题！我直接给你一份**专为 C / Java 转 Python 做算法题**的超级精简速通版！
**你会 C/Java → 看这一篇就能直接写 Python 算法题！**

我只讲**笔试 99% 会用到**的内容，不废话、不绕弯。

---

# 一、Python 最基础语法（和 C/Java 对照）

## 3. 循环
### for 循环
```python
for i in range(5):      # 0,1,2,3,4
    print(i)

for i in range(1, 5):   # 1,2,3,4
    print(i)
```

### while 循环
```python
while i < 10:
    print(i)
    i += 1
```

## 4. 数组（列表）
```python
nums = [1,2,3,4]
nums[0] = 10
print(len(nums))   # 长度
```

## 5. 字符串
```python
s = "abc"
print(s[0])        # a
print(s[1:3])      # bc （左闭右开）
```

---

# 二、算法题必考数据结构（直接背）
## 1. 列表 list → 就是 Java 的 ArrayList
```python
a = []
a.append(5)      # 加元素
a.pop()          # 删最后一个
a.pop(0)         # 删第一个
len(a)           # 长度
```

## 2. 栈 stack → 直接用 list
```python
stack = []
stack.append(1)  # push
stack.pop()      # pop
stack[-1]        # 栈顶（等价 peek）
```

## 3. 队列 queue → 用 deque（快！）
```python
from collections import deque

q = deque()
q.append(1)      # 入队
q.popleft()      # 出队（O(1)）
```

## 4. 字典 dict → Java HashMap
```python
map = {}
map["key"] = 10
print(map["key"])
```

## 5. 集合 set → Java HashSet
```python
s = set()
s.add(1)
1 in s   # 判断存在，True/False
```

---

# 三、算法题高频函数（超级重要！）
## 1. 排序
```python
nums.sort()               # 升序
nums.sort(reverse=True)   # 降序
```

## 2. 求最大/最小
```python
max(nums)
min(nums)
```

## 3. 范围
```python
range(n)       # 0~n-1
range(l, r)    # l~r-1
```

## 4. 字符转数字
```python
ord('a')   # → ASCII 码
chr(97)    # → 'a'
int('123') # → 数字
```

---

# 四、输入输出（笔试必用！）
## 最常用输入
```python
n = int(input())
arr = list(map(int, input().split()))
```

## 输出
```python
print(ans)
```

---

# 六、和 C/Java 不一样的关键点（必看）
1. **无大括号，用缩进**
2. **数组/字符串切片超级方便**
   ```python
   s[1:3]   # 从1到2
   ```
3. **-1 是最后一个元素**
   ```python
   a[-1]   # 最后一个
   ```
4. **循环更简单**
   ```python
   for num in nums:
       print(num)
   ```

---

# 七、我给你一套**万能模板**（笔试直接套）
```python
def main():
    import sys
    input = sys.stdin.read().split()
    idx = 0
    n = int(input[idx])
    idx +=1
    arr = list(map(int, input[idx:idx+n]))
    
    # 你的算法代码
    
    print(ans)

main()
```

---

# 一、Python 输入（笔试 99% 用这 4 种）
## 1. 读一个整数
```python
n = int(input())
```

## 2. 读一行，转成**数组**（最常用！）
输入：`1 2 3 4 5`
```python
arr = list(map(int, input().split()))
```


## 4. 超快读（大数据不超时）
```python
import sys
data = sys.stdin.read().split()
```

---

# 二、Python 输出（笔试格式决定得分！）
## 1. 输出一个数
```python
print(ans)
```
自带换行，和 Java `println()` 一样 ✅

## 2. 输出数组，元素**空格分隔**（笔试大坑）
输入数组 `[1,2,3]`
想要输出：
```
1 2 3
```

### ✅ 正确写法（无尾空格）
```python
print(' '.join(map(str, arr)))
```

### ❌ 错误写法（会多空格）
```python
for x in arr:
    print(x, end=' ')   # 最后会多一个空格，格式错误！
```
