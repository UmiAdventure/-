一种以数据库为中心的语言

## 7.1 平面文件数据库和csv：

 csv文件:
_comma-separated values file

the file is flat in that all of our data is <u>stored in a single table represented by a text file</u>. We call<u> this form of data</u> a _flat-file database_.

### 1. 打开文件
```
import csv

file = open("filename.csv", "r")//第二个参数可以不要
close(filename)
```

更常用的方式：
```
import csv

with open("filename.csv", "r") as file
```
这种做法会在操作完后自动关闭文件

### 2. 读取

==reader==
```
reader = csv.reader(filename)
```

示例程序1：
```
import csv

with open("favorites.csv", "r") as file:

    reader = csv.reader(file)

    # Skip header row
    next(reader)

    for row in reader:
        favorite = row[1]
        print(favorite)
```



==DictReader==
自动分析文件第一行，确定所有列的名称，成为字典的key

示例程序2：
```
import csv

with open("favorites.csv", "r") as file:

    reader = csv.DictReader(file)

    for row in reader:
        favorite = row["language"]
        print(favorite)
```


### 3. 分析
```
import csv

with open("favorites.csv", "r") as file:

    reader = csv.DictReader(file)

    counts = {}

    for row in reader:
        favorite = row["language"]
        if favorite in counts:
            counts[favorite] += 1
        else:
            counts[favorite] = 1

for favorite in counts:
    print(f"{favorite}: {counts[favorite]}")
```

==按序输出==
1. 按key的顺序输出：
```
for favorite in sorted(counts):
    print(f"{favorite}: {counts[favorite]}")
```

2. 按值顺序输出：
使用字典自带的`get`函数获得key右边的值
```
for favorite in sorted(counts, key=counts.get):
    print(f"{favorite}: {counts[favorite]}")
```

3. 按值倒序输出：
```
for favorite in sorted(counts, key=counts.get, reverse=True):
    print(f"{favorite}: {counts[favorite]}")
```


==Counter==
用于计数，会自动初始化为0

```
import csv

from collections import Counter

with open("favorites.csv", "r") as file:

    reader = csv.DictReader(file)

    counts = Counter()

    for row in reader:
        favorite = row["language"]
        counts[favorite] += 1

```
counter类型自带函数`most_common()`，返回一对key，value
因此可以这样排序：
```
for favorite, count in counts.most_common():
    print(f"{favorite}: {count}")
```



## 7.2 relational database 和 SQL

数据库程序，支持数据库语言
SQL(structure query language)是特定的数据库语言，一种声明式语言

遵循CRUD范式
CREATE, INSERT
READ
UPDATE
DELETE, DROP

都在终端中操作

### 7.2.1 数据类型
#### ==SQL的数据类型==
![[Pasted image 20240711155611.png]]
CHAR是字符串而不是单字符，它的长度是固定的。如CHAR 10
VARCHAR是长度可变的
#### ==SQLite的数据类型==
SQLite有SQL的所有数据类型，但是只把它们划分为5种
```
  BLOB       -- binary large objects that are groups of ones and zeros
  INTEGER    -- an integer
  NUMERIC    -- for numbers that are formatted specially like dates
  REAL       -- like a float
  TEXT       -- for strings and the like
```
可以对数据加限制，如
```
NOT NULL
UNIQUE
```
#### ==主键和外键==
外键是引用其它表格中的
主键要求是独一无二的、不重复的，一般是数字，并且一般会设置自动更新插入

### 7.2.2 创建
#### ==创建表格：==
```
CREATE TABLE table(column type,...)
```

学习一种轻量版的SQL：SQLite
SQLite 创建一种二进制文件，所以不用code（code创建文本文件）
#### ==创建数据库==
创建一个SQLite程序：`sqlite3 name.db`
转换成csv：`.mod csv`
导入文件：`.import filename.csv newname
退出SQLite：`.quit

#### 显示数据库的架构：`.schema

### 7.2.3 基本操作

#### 关键字：
https://www.w3schools.com/sql/sql_ref_keywords.asp
```
  AVG
  COUNT
  DISTINCT
  LOWER
  MAX
  MIN
  UPPER
```

==COUNT==：计算列数
```
SELECT COUNT(*) FROM table
```

==DISTINCT==
![[Pasted image 20240707225124.png|500]]

嵌套使用：
![[Pasted image 20240707225217.png|500]]


一些关键字
```
  WHERE       -- adding a Boolean expression to filter our data
  LIKE        -- filtering responses more loosely
  ORDER BY    -- ordering responses
  LIMIT       -- limiting the number of responses
  GROUP BY    -- grouping responses together
```

==WHERE==：
```
SELECT COUNT(*) FROM favorites WHERE language = 'C';
```
可以使用逻辑运算
```
SELECT COUNT(*) FROM favorites WHERE language = 'C' AND problem = 'hello, world';
```

==LIKE==
筛选具有某种模式的数据
常与%和_配合使用。%表示数字或不定数量的字符，_ 表示一个字符
示例：
```
SELECT * FROM Customers  
WHERE CustomerName LIKE '%or%';
```
是筛选CustomerName包含字符串'or'的行

==GROUP== ==BY==:
![[Pasted image 20240707230042.png|500]]

==ORDER== ==BY==:
![[Pasted image 20240707230219.png|700]]
相当于：`SELECT language, COUNT(*) FROM favorites GROUP BY language ORDER BY COUNT(*) ESC;
默认正序。
若要倒序：
![[Pasted image 20240707230259.png]]
根据多标准排序：
```sql
SELECT * FROM table_name ORDER BY column1, column2;
```

这将首先根据column1进行排序，然后在column1相同的情况下，根据column2进行排序。

AS
对于重复出现的变量，可以通过AS关键字替换它。如：
```sql
SELECT language, COUNT(*) AS n FROM favorites GROUP BY language ORDER BY n DESC;
```

==LIMIT==
示例：
```
SELECT language, COUNT(*) AS n FROM favorites GROUP BY language ORDER BY n DESC LIMIT 1;
```


#### SELECT 获取数据库的数据
	从表格中获得列：`SELECT columns FROM table`
	举例：`SELECT * FROM favorites;
	获取限定行的列：`SELECT columns FROM table LIMIT row


#### INSERT （INTO）插入数据
```
INSERT INTO table (column,...) VALUES(value,...);
```
示例：
```
INSERT INTO favorites (language, problem) VALUE('SQL', 'Fiftyville');
```


#### DELETE （FROM）删除
```
DELETE FROM table WHERE condition;
```
注意，单独的`DELETE FROM table`是删除整个数据库

#### UPDATE 更改
```
UPDATE table SET column = value WHERE condition;
```





### 7.2.4 relation
#### 嵌套查询
```sql
SELECT title
FROM shows
WHERE id IN (
    SELECT show_id
    FROM ratings
    WHERE rating >= 6.0
    LIMIT 10
)
```

```sql
SELECT genre FROM genres WHERE show_id = 
(SELECT if FROM shows WHERE title = 'Catweazle');
```

注意，嵌套查询中，括号是必要的，并且分号在括号外


#### JOIN （ON）
连结两个表格，并不是真的合并它们
```sql
SELECT * FROM shows
  JOIN ratings on shows.id = ratings.show_id
  WHERE rating >= 6.0
  LIMIT 10;
```

如果有歧义，需要用点号说明。如：
![[Pasted image 20240711162003.png|300]]


当数据是一对多时，暂时的结果集里会有重复数据

连结也可以这样做：
```sql
SELECT title FROM shows, stars, people
WHERE title.id = stars.show_id
AND people.id = stars.person_id
AND name = 'Steve'
```


嵌套查询也可以通过join实现


#### .timer ON
指令，获得查询时间


The wildcard `%` operator can be used to find all people whose names start with `Steve C` one could employ the syntax `SELECT * FROM people WHERE name LIKE 'Steve C%';`.




### 7.2.5 索引INDEX
建立索引：`CREATE INDEX name ON table(colum,...)
作用：提前检索可能会被大量检索的内容，减少时间成本
缺点：耗内存，并且需要维护
索引建立一种b-tree结构
![[Pasted image 20240711103215.png]]
sqlite里，主键会自动获得一个索引


### 7.2.6 SQL和python
```python
import csv

from cs50 import SQL

# Open database
db = SQL("sqlite:///favorites.db")

# Prompt user for favorite
favorite = input("Favorite: ")

# Search for title
rows = db.execute("SELECT COUNT(*) AS n FROM favorites WHERE problem LIKE ?", favorite)

# Get first (and only) row
row = rows[0]

# Print popularity
print(row["n"])
```


### 7.2.7 竞态条件
问题：多个服务器同时操作，某个变量在被查询时可能正在被更新，导致录入数据错误
解决方案：使用`BEGIN TRANSACTION`, `COMMIT`,  `ROLLBACK`
示例：
```python

db.execute("BEGIN TRANSACTION")

rows = db.execute("SELECT likes FROM posts WHERE id = ?", id);

likes = rows[0]["likes"]

db.execute("UPDATE posts SET likes = ? WHERE id = ?", likes + 1, id);

db.execute("COMMIT")

```

### 7.2.8 SQL注入攻击
问题：用户输入时包含SQL的特定指令字符导致命令错误。如`--`会注释掉后面的东西
以下是有风险的指令示例：
```python

rows = db.execute(f"SELECT * FROM users WHERE username = '{username}' AND password = '{password}'")

```
因为，如果用户输入比如`x'--`，那么以上指令就变成了
```python
rows = db.execute(f"SELECT * FROM users WHERE username = 'x'-- AND password = '{password}'")
```
用户名之后的密码被注释掉了。

解决方案：使用占位符。什么占位符取决于使用的库，大多是？
示例：
```python
rows = db.execute("SELECT COUNT(*) FROM users WHERE username = ? AND password = ?", username, password)
```
