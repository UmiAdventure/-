
## 5.1抽象数据结构

举例：
### 队列(queue)
规则：FIFO先进先出
实现方式：数组或链表
两个操作：enqueue和dequeue
enqueue：end to the end
dequeue: move from the top

数组实现：
![[Pasted image 20240704133512.png|300]]
![[Pasted image 20240704133609.png|500]]
front指的是最先排队的那个oldest
enqueue时，front不变，size++。放在哪个位置？——`(front + size) % CAPACITY`
dequeue时，front--

链表实现：
![[Pasted image 20240704134501.png|300]]
使用两个指针始终跟踪头尾:head, tail（头是最先来的）
操作时新建一个指针

### 栈(stack)
是一种数据结构，不是内存的栈
实现方式：数组或链表
规则：LIFO-last in first out
两个操作：push和pop

数组实现：
![[Pasted image 20240704132009.png|300]]
链表实现：
![[Pasted image 20240704132756.png|300]]
这节介绍的都是抽象数据结构


## 5.2 数组
问题引入：如果在程序过程中要实现扩大数组大小应该怎么做？
```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *list = malloc(3 * sizeof(int));
    if (list == NULL)
    {
        return 1;
    }

    list[0] = 1;
    list[1] = 2;
    list[2] = 3;

    int *tmp = malloc(4 * sizeof(int));
    if (tmp == NULL)
    {
        free(list);//--------------------这里要记得释放内存
        return 1;
    }

    for (int i = 0; i < 3; i++)
    {
        tmp[i] = list[i];
    }
    tmp[3] = 4;
	
    free(list);

    list = tmp;//--------------------Remember list of size 4

    free(list);
    return 0;
}
```
缺点：1.不能保证一次就够；2.遍历赋值浪费时间


## 5.3 链表

^da2bde

### ==链表的节点的结构：==
基本模式：
```
typedef struct sllist
{
	VALUE val;
	struct sllist* next;
}
sllnode;
```
举例：
```
typedef struct node
{
    int number;
    struct node *next;
}
node;
```

### ==链表操作：==
![[Pasted image 20240703141810.png|500]]
让list指针永远指向链表第一个节点是很重要的

==1. 创建链表==
```c
node *list = NULL;
//创建一个指针，申请一块node的内存，使指针指向node
node *n = malloc(sizeof(node));
//赋值
(*n).number = 1;
n->number = 1;
//连结链表
n->next = list;//让正在操作的节点指向任何想指向的已有链表,list此时指向的是上一个节点
list = n;//更新list，让list指向新的节点：相当于list一直在退格，n是中间辅助的
//打印链表(倒序)
node *ptr = list;
    while (ptr != NULL)
    {
        printf("%i\n", ptr->number);
        ptr = ptr->next;
    }
//释放内存

```

这样创建的链表（从最前面添加）添加新节点的时间复杂度是1，然而链表查找的时间复杂度是n

也可以从末尾添加：
```c
if (list == NULL)
        {
            // This node is the whole list
            list = n;
        }

        // If list has numbers already
        else
        {
            // Iterate over nodes in list
            for (node *ptr = list; ptr != NULL; ptr = ptr->next)
            {
                // If at end of list
                if (ptr->next == NULL)
                {
                    // Append node
                    ptr->next = n;
                    break;
                }
            }
        }
    }
```

也可以创建有序链表：
```c
#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int number;
    struct node *next;
}
node;

int main(int argc, char *argv[])
{
    // Memory for numbers
    node *list = NULL;

    // For each command-line argument
    for (int i = 1; i < argc; i++)
    {
        // Convert argument to int
        int number = atoi(argv[i]);

        // Allocate node for number
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            return 1;
        }
        n->number = number;
        n->next = NULL;

        // If list is empty
        if (list == NULL)
        {
            list = n;
        }

        // If number belongs at beginning of list
        else if (n->number < list->number)
        {
            n->next = list;
            list = n; 
        }

        // If number belongs later in list
        else
        {
            // Iterate over nodes in list
            for (node *ptr = list; ptr != NULL; ptr = ptr->next)
            {
                // If at end of list
                if (ptr->next == NULL)
                {
                    // Append node
                    ptr->next = n;
                    break;
                }

                // If in middle of list
                if (n->number < ptr->next->number)
                {
                    n->next = ptr->next;
                    ptr->next = n;
                    break;
                }
            }
        }
    }

    // Print numbers
    for (node *ptr = list; ptr != NULL; ptr = ptr->next)
    {
        printf("%i\n", ptr->number);
    }

    // Free memory
    node *ptr = list;
    while (ptr != NULL)
    {
        node *next = ptr->next;
        free(ptr);
        ptr = next;
    }
}
```

==2. 搜索链表==
![[Pasted image 20240703142603.png|400]]
point:新建一个指针
```
bool search(node*)
```

==3. 删除整个链表==
![[Pasted image 20240703143559.png|400]]
使用递归

### ==doubly-linked list==
![[Pasted image 20240703144146.png|400]]
与单向列表不同的操作：1.插入节点 2.删除节点
插入节点时，在指定新节点的new 和prev之后，指定list所指的（原来的第一个）的prev





P.S.==ASCII to i 把字符转换成整数==
`int number = atoi(argv[i]);`
（cpp p365）


## 5.4 树
二叉搜索树
递归、链表
![[Pasted image 20240701090017.png|400]]

==在二叉树里搜索：==
![[Pasted image 20240701090247.png|500]]


==在二叉树里添加节点：==
```c
// Implements a list of numbers as a binary search tree

#include <stdio.h>
#include <stdlib.h>

// Represents a node
typedef struct node
{
    int number;
    struct node *left;
    struct node *right;
}
node;

void free_tree(node *root);
void print_tree(node *root);

int main(void)
{
    // Tree of size 0
    node *tree = NULL;

    // Add number to list
    node *n = malloc(sizeof(node));
    if (n == NULL)
    {
        return 1;
    }
    n->number = 2;
    n->left = NULL;
    n->right = NULL;
    tree = n;

    // Add number to list
    n = malloc(sizeof(node));
    if (n == NULL)
    {
        free_tree(tree);
        return 1;
    }
    n->number = 1;
    n->left = NULL;
    n->right = NULL;
    tree->left = n;

    // Add number to list
    n = malloc(sizeof(node));
    if (n == NULL)
    {
        free_tree(tree);
        return 1;
    }
    n->number = 3;
    n->left = NULL;
    n->right = NULL;
    tree->right = n;

    // Print tree
    print_tree(tree);

    // Free tree
    free_tree(tree);
    return 0;
}

void free_tree(node *root)
{
    if (root == NULL)
    {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void print_tree(node *root)
{
    if (root == NULL)
    {
        return;
    }
    print_tree(root->left);
    printf("%i\n", root->number);
    print_tree(root->right);
}
```


## 5.5 字典
字典是一种储存键(key)和值(value)的数据结构


### 5.5.1 哈希表

==散列(hashing)==
接受任何数量的输入，并映射到有限数量的输出

==哈希表(hash table)==
实际是==数组链表==
时间复杂度：O(n)
![[Pasted image 20240701092632.png|500]]
当桶够多不发生冲突，实际上讲，时间复杂度可以是1


==哈希函数==：
```
#include <ctype.h>

unsigned int hash(const char *word)
{
    return toupper(word[0]) - 'A';
}
```

一个理想的哈希函数的O应该是一个常数
![[Pasted image 20240703155355.png|500]]
大部分情况下，我们使用已有的哈希函数而不是自己写


### 5.5.2 检索tris(O(1))
实际是==数组树==
缺点：占空间太大
![[Pasted image 20240701094726.png|400]]
![[Pasted image 20240701094827.png|300]]



四种数据结构对比
- 数组
	- 不便插入和删除
	- 方便查找
	- 方便排序
	- 长度固定灵活性差
- 链表
	- 方便插入和删除
	- 不便查找
	- 不便排序
- 哈希表
- tries
	- ![[Pasted image 20240702163530.png]]
