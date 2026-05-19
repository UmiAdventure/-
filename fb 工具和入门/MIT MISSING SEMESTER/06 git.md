讲解git的数据模型和内部实现的细节

版本控制系统 (VCSs) 是一类用于追踪源代码（或其他文件、文件夹）改动记录的工具。


## 历史记录建模：关联快照
Git将历史记录建模为某个顶层目录中的文件和文件夹的集合.
git把文件夹叫tree，文件则是flob
现在我们有了一个文件/文件夹的模型，快照则是被追踪的最顶层的树。
历史就是一系列的快照

但是git不是简单地线性模拟历史，git使用==有向无环图==来模拟历史.
每个快照指向父节点
可以从某个快照分叉你的历史，就像：
![[Pasted image 20240902160951.png]]
这样可以平行地做两件事，比如在可运行的状态继续开发，同时修改bug，最后新建一个快照合并。就像：
![[Pasted image 20240902161156.png]]

快照在git里的术语是提交（commit）

## 数据模型及其伪代码表示
以伪代码的形式来学习 Git 的数据模型，可能更加清晰：

```
// 文件就是一组数据
type blob = array<byte>

// 一个包含文件和目录的目录
type tree = map<string, tree | blob>

// 每个提交都包含一个父辈，元数据和顶层树
type commit = struct {
    parents: array<commit>//实际是id的数组而不是commit的
    author: string
    message: string
    snapshot: tree
}
这是一种简洁的历史模型。
```

## 如何对实际数据进行存储和寻址

git的磁盘数据存储是一个<hash，对象>的哈希表

### 对象
Git 中的==对象==可以是 blob、tree或commit：

`type object = blob | tree | commit`

Git 在储存数据时，所有的对象都会基于它们的 SHA-1 哈希 进行寻址。

```java
objects = map<string, object>

def store(object):
    id = sha1(object)
    objects[id] = object

def load(id):
    return objects[id]
```

Blobs、树和提交都一样，它们都是对象。当它们引用其他对象时，它们并没有真正的在硬盘上保存这些对象，而是仅仅保存了它们的哈希值作为引用。都是指针

相当于object表里存储的是实际数据，而引用的都是哈希值（指针
P.S.git主要由C实现

### 引用
引用给对象的哈希值赋予人类可读的名字


对象和引用几乎是git的全部
在硬盘上，Git 仅存储对象和引用：因为其数据模型仅包含这些东西。

## git命令
https://missing-semester-cn.github.io/2020/version-control/