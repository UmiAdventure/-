# 前设
## 网站资源

1.课程相关
- 目录>https://uufyjevghz.feishu.cn/docx/DP78d2U5TosTOTx9QCbcjp8GnBh
- 2024官网（先挂梯子）>https://cs50.harvard.edu/x/2024/
- 视频>https://www.bilibili.com/video/BV1jV411Q7L5/?spm_id_from=333.788.top_right_bar_window_custom_collection.content.click&vd_source=e8c1f456aee592bec883ddca81f19f1a
- 作业源码>https://github.com/csfive/CS50x
- 相关学习资源>https://uufyjevghz.feishu.cn/docx/G9aCdihKHo7FByxVZmMcZuyAnQg
- 配套讲解>https://uufyjevghz.feishu.cn/docx/ESvadWWRLocQXlxAFcHcQ6FZnBe
- 
2.实用相关
- rubber duck>https://cs50.ai/chat
- 函数库>https://manual.cs50.io/
- vs编译器>https://cs50.dev/
## 提交
检查指令：check50 cs50/problems/2024/x/scrabble
提交指令：submit50 cs50/problems/2024/x/scrabble
style50 scrabble.c
使用`debug50 ./hello`进行调试

## 课程安排
![[Pasted image 20240605163809.png|300]]![[Pasted image 20240605164219.png|300]]![[Pasted image 20240605164309.png|200]]





















# lecture 0
>https://cs50.harvard.edu/x/2024/notes/0/#computer-science
>![[lecture0.pdf]]
## 0.1计算机如何表示信息

bit、二进制
byte（字节）=8 bit

- 表示数字
- 表示字母——ASCII![[Pasted image 20240605173520.png]]
- 表示更多人类语言符号——统一码Unicode
	是ASCII的超集
	使用特殊的表达
- 表示图像
	图像每一个像素都由3个数字决定，每个数字1个字节（8比特），可能有256种数值
	所以，3兆的图片，100万像素
	Red, green, and blue (called `RGB`) is a combination of three numbers.

## 0.2开盒
代码是计算机内算法的实现手段

- 算法举例：二分法
![[Pasted image 20240616191347.png|400]]


- 伪代码

```
1  Pick up phone book
2  Open to middle of phone book
3  Look at page
4  If person is on page
5      Call person
6  Else if person is earlier in book
7      Open to middle of left half of book
8      Go back to line 3
9  Else if person is later in book
10     Open to middle of right half of book
11     Go back to line 3
12 Else
13     Quit
```

- 代码中核心的一些东西：
![[Pasted image 20240616192027.png|300]]

- AI
`large language models` look at patterns in large blocks of language. Such language models attempt to create a best guess of what words come after one another or alongside one another.

## 0.3 scratch
>https://scratch.mit.edu/



















# LECTURE 1
## 1.1 VS Code
![[Pasted image 20240617153244.png|500]]

终端基本命令
- 新建文件code hello.c
- 编译make hello
- 运行./hello
## 1.2 Linux终端指令
GUI（graphical user interface）图形用户界面：带有菜单和按钮的界面
CLI（command-line interface ）命令行界面
习惯使用CLI代替GUI

一些常见终端指令：
- `cd`,change directories 打开某个目录
	示例：`cd folder1
	cd只能到目前所在目录下的子目录，如果要
	返回上一级（母）：`cd ..
	返回根目录：`cd`
- `pwd`,present working directories
	使用方法：直接回车
- `mkdir`, for making a directory
	使用方法：加新建文件夹名
- `cp`, copy备份
	- 复制文件：把文件复制到同目录`cp source destination`source是原文件名，destination是复制后新文件的名称
	- 可以把文件复制到另一文件夹下
	- 复制folder：`cp -r source destination
- `ls`,list
	展示所在目录的所有文件
	使用方法：直接回车
-  `mv`, move重命名
	使用示例：`mv hello.c bye.c
- `rm`, remove删除
	- 使用示例：`re hello.c
	         `y/n
	- 如果确定删除，不希望出现提示，可以用`re -f`
	- 删除folder`re -r
	- `re -rf problem_set
- `rmdir`, for removing (deleting) directories

- r means recursively
- f means forcibly


#tips ==AVOID MAGIC NUMBER==
做法：用#define或者const变量来代替数字
















# LECTURE 2底层
## 2.1编译
### 2.1.1编译：把源代码转化为机器代码

### 2.1.2背后实际的命令：
如C语言使用的一种编译器clang

配合命令行参数使用
- 如编译`clang -o hello hello.c
- 如果要使用第三方库，要使用额外的命令行参数
- 如`clang -o hello hello.c -l cs50

### 2.1.3 编译步骤
- 预处理
	- 预处理的对象：以`#` 开头的
		头文件其实代替的是一些写好的函数的原型
	- 预处理就是把`#`代替的东西还原回去
		如`#include<stdio.h>  --->  int printf(string format,...);
- 编译
	- 把源代码转化成汇编语言
	- ![[Pasted image 20240619225725.png|400]]
- 汇编
	- 把汇编语言转化成机器语言（01）
- 链接
	- 组合用到的文件成为一个，如`hello.c  stdio.c

反编程（把机器代码转化成源代码）
可能但难

==云编译器中可以使用`debug50 ./hello`进行调试==


## 2.2 内存
![[Pasted image 20240620120018.png|500]]

数组
单独的变量在内存中是单独的，而数组存储了一连串挨着的值的内存块
![[Pasted image 20240620121632.png|500]]

字符
'H''I''!'在内存中的存储如下（不一定是挨着的）：
![[Pasted image 20240620122015.png|500]]


字符串
字符串在内存中以数组的形式存储，末尾是NUL（00000000）。所以字符串可以输出如下：
![[Pasted image 20240620121759.png|500]]

 
## 2.3 tips
#tips==为了效率考虑，尽量不要在循环的条件中调用函数，如`strlen`==
例如使用：
```
for(int i=0, int len=strlen(s); i<len; i++)
```
而不是
```
for(int i=0; i<strlens(s); i++)
```



## 2.4 `ctype.h
`toupper()`把小写字母转换为大写字母，如果大写则返回原数值，如：
```
printf("%c", toupper(s[i]));
```

#tips 不要重复造轮子


## 2.5 命令行参数
`Command-line arguments` are those arguments that are passed to your program at the command line. For example, all those statements you typed after `clang` are considered command line arguments. You can use these arguments in your own programs!

基本形式：
```
int main(int argc, char *argv[])
```

main 函数通常使用 char* argv[] 或 char** argv 来接收命令行参数

argc（argument count）是一个整数，表示传递给程序的命令行参数的数量（包括程序名称本身）。
argv（argument vector）是一个指向字符指针的指针（或字符指针数组），用于存储命令行参数。

argv[0] 通常是程序的名称，argv[1] 是第一个命令行参数，依此类推。因此可以用`argc>=2`判断是否输入了内容。如以下程序：
```
#include <cs50.h>

int main(int argc, char* argv[])
{
    if (argc == 2)
    {
        printf("hello, %s\n", argv[1]);
    }
    else
    {
        printf("hello, world\n");
    }
}

```
最后一个argv的下标是argc-1
示例用法：
```
#include<stdio.h>

int main(int argc, char* argv[])
{
	for(int i=0;i<argc;i++){
		printf("%s",argv[i]);
	}
}
```
注意：所有argv都是字符串所以不可以当作整数等使用，错误示例：`int num=argv[1]-5;
## 2.6 退出状态/返回值
```
#include <cs50.h>
#include <stdio.h>

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Missing command-line argument\n");
        return 1;
    }
    printf("hello, %s\n", argv[1]);
    return 0;
}
```
查询返回值：`echo $?`

## 2.7 密码学
明文+秘钥—（密码）—秘文












# LECTURE 3算法

## 2.1时间复杂度
==大O表示法(big O notation)==：某算法最多大约使用的步骤数
- O(n^2)
- O(n log n)
- O(n)
- O(log n)
- O(1)某个常数

==Ω（omega）==：表示某算法最少大约使用的步骤数

==θ==：若某算法的O和Ω一样，则可以表示为θ

## 2.2搜索
- 线性搜索
	- O(n)
#tips  `利用return 0
```
#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // An array of integers
    int numbers[] = {20, 500, 10, 5, 100, 1, 50};

    // Search for number
    int n = get_int("Number: ");
    for (int i = 0; i < 7; i++)
    {
        if (numbers[i] == n)
        {
            printf("Found\n");
            return 0;
        }
    }
    printf("Not found\n");
    return 1;
}
```
- 二分搜索（分而治之）
	- O(log n)
	- 第一步：排序
	- 伪代码：![[Pasted image 20240625102941.png|600]]

## 2.3排序
见[[04 可能是算法]]









# LECTURE 4 内存和指针
A POINTER IS NOTHING MORE THAN AN ADDRESS
## 4.1 16进制
计算机内存用16进制（0 x）表示
为什么用16进制？16进制的两位数占8个比特，即1个字节
2进制快速转换成16进制——从右往左，每四位为一组，代表16进制的一位（因为16是2^4 )

## 4.2 指针
- `printf("%p",&a);
p-pointer
-  `*`-去那里
- 指针占用8字节
![[Pasted image 20240625132416.png|300]]
- 空指针NULL-声明一个指针而不马上赋值时要让它指向NULL：`int *ptr = NULL;


## 4.3 零地址
NULL-零地址
NUL-字符串的终止

## 4.4 valgrind
检查内存使用情况错误的程序


## 4.5 内存
![[Pasted image 20240625223239.png|600]]
所有课堂上提到的内存知识，都是指RAM

==4.5.1堆和栈==
![[Pasted image 20240625154822.png|200]]
malloc申请的内存来自堆（heap），带变量和参数的函数使用的是栈（stack）
栈：静止的数据
堆：动态的数据

==4.5.2 缓冲区溢出==
![[Pasted image 20240625161148.png|300]]
由于不知道输入的大小，可能导致缓冲区溢出


==4.5.3 call function==
![[Pasted image 20240626095727.png|500]]
![[Pasted image 20240626100042.png|500]]

每个函数存储的变量和参数在不同的栈帧上，当函数调用完毕，对应的帧消失。所以传递数值的函数不能改变main函数的值，而指针则是指向main在的帧。如：
![[Pasted image 20240625155716.png|200]]



## 4.6 File I/O

FILE* 和指针不是一个东西

### ==4.6.1 一些函数==
![[Pasted image 20240625164002.png|100]]
`1. fopen()
![[Pasted image 20240626100622.png|500]]
operation：
- r读取
- w重写
- a接着写
如果既要写又要读，要建两个指向同个文件的file pointer

`2.fclose()
![[Pasted image 20240626100803.png|500]]

`3.fgetc()
![[Pasted image 20240626100928.png|500]]
第一次调用fget函数，得到的是文件的第一个character

可以用来得到文件内所以character，示例程序：
```
char ch;
while((ch = fgetc(ptr))!=EOF)//______EOF means end of file
	printf("%c",ch);
```

`4.fputc()
![[Pasted image 20240626101731.png]]
write a single character to a file
character记得加单引号

可以用来复制文件，示例代码：
```
char ch;
while((ch = fgetc(ptr))!=EOF)
	fputc(ch,ptr2);
```


`5.fread()
![[Pasted image 20240626102139.png|500]]

如下面代码表示：从ptr文件里读取40字节的内容，并把它存储在数组arr里
![[Pasted image 20240626102314.png|400]]
再如：
![[Pasted image 20240626102525.png|400]]
也可以用来获得一个character（注意第一个变量是地址）：
![[Pasted image 20240626102622.png|400]]


`6.fwrite()
![[Pasted image 20240626102747.png|500]]

![[Pasted image 20240626102935.png]]


### ==4.6.2 基本使用示例程序：==
```c
#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    // Open CSV file
    FILE *file = fopen("phonebook.csv", "a");//-----a表示append，在原文件后接着写

    // Get name and number
    char *name = get_string("Name: ");
    char *number = get_string("Number: ");

    // Print to file
    fprintf(file, "%s,%s\n", name, number);

    // Close file
    fclose(file);
}
```


#tips 调用任何返回指针的函数后，都应该检查它是否为NULL
如`malloc / strcmp / fopen`
所以这里最好加上
```
if(file==NULL){
	return 1;
}
```


### 4.6.3复制文件示例代码：
```c
#include <stdio.h>
#include <stdint.h>

//构建类型为uint8_t的结构体。意为：大小为8bit的unsigned的int。此类型存储在头文件stdint.h中
typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    FILE *src = fopen(argv[1], "rb");//-----rb——以二进制读取文件
    FILE *dst = fopen(argv[2], "wb");

    BYTE b;

    while (fread(&b, sizeof(b), 1, src) !=0)
    {
        fwrite(&b, sizeof(b), 1, dst);
    }

    fclose(dst);
    fclose(src);
}
```

### 4.6.4 音量调节
```
// Modifies the volume of an audio file

  

#include <stdint.h>

#include <stdio.h>

#include <stdlib.h>

  

// Number of bytes in .wav header

const int HEADER_SIZE = 44;

  

int main(int argc, char *argv[])

{

    // Check command-line arguments

    if (argc != 4)

    {

        printf("Usage: ./volume input.wav output.wav factor\n");

        return 1;

    }

  

    // Open files and determine scaling factor

    FILE *input = fopen(argv[1], "r");

    if (input == NULL)

    {

        printf("Could not open file.\n");

        return 1;

    }

  

    FILE *output = fopen(argv[2], "w");

    if (output == NULL)

    {

        printf("Could not open file.\n");

        return 1;

    }

  

    float factor = atof(argv[3]);

  

    // TODO: Copy header from input file to output file

    uint8_t header[HEADER_SIZE];

    fread(header,HEADER_SIZE,1,input);

    fwrite(header,HEADER_SIZE,1,output);

    // TODO: Read samples from input file and write updated data to output file

    int16_t buffer;

    while (fread(&buffer, sizeof(int16_t), 1, input))

    {

        // Update volume of sample

        buffer *= factor;

  

        // Write updated sample to new file

        fwrite(&buffer, sizeof(int16_t), 1, output);

    }

    // Close files

    fclose(input);

    fclose(output);

}
```


## 4.7 typedef
基本形式
![[Pasted image 20240626092712.png|400]]

结构体也可以用tepedef
```
struct Student {
    char name[50];
    int age;
};
typedef struct Student {
    char name[50];
    int age;
} Student_t;

```













# LECTURE 5 数据结构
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
```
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
```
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
```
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
```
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
```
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














# LECTURE 6 Python（3）

## 6.1 与C语言的区别
- 不需要编译，用解释器直接运行`python hello.py`
- 不用标准库
- 不用main函数
- 不用分号
- ……

引用标准库：`import cs50`
引用标准库中的某个函数：`from cs50 import get_string`
如果自己写的程序中有函数名称与引用库中某个函数的名称相同，可以使用第一种引用方法，在要使用库中的函数时写：`cs50.get_string`



## 6.2 变量
变量类型
- bool
- int 
- float 
- str
只能通过赋值来声明变量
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

打印浮点数精度：`print(f"z:50f")

不存在整数溢出问题

### 4. 条件
- Python的缩进是有具体意义的、强制的

- 使用if、elif、else
```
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
三个变量表示从0开始，到100-1，i每次+2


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







# LECTURE 7 SQL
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















# LECTURE 8 INTERNET
## 8.1 INTERNET PRIMER
——how we interact with internet
网络不是某种分离的实体，而是一系列规则
### 路由器

数据如何传递？
以数据包的形式，通过路由器传递（不一定是直线，有可能迂回）
![[Pasted image 20240713175605.png|500]]
让每个网络都互联（物理意义的）显然是不可能的，解决方案是使用路由器。
路由器的传递是让数据包靠近它要去的地方，每个路由器只管自己一次，然后扔给下一个，类似递归的思想
packet-数据包
router-路由器 ^fff033

一个解决IPv4不够用的方案是使用路由器。让所有连结同一个路由器的设备使用同一个IP地址。就是说每个设备有个private IP，而路由器的public IP才是实际有效的、与互联网沟通的IP



### DNS(domain name system)服务器
（域名系统服务器）
作用：查询域名的IP地址
可以把DNS理解为字典。如下所示：
![[Pasted image 20240712193721.png|500]]
![[Pasted image 20240713172729.png|500]]
DNS是有分层的系统，如果本地DNS不能回答IP地址，逐层往上。最高层的是根服务器，它知道所有地址


### DHCP
动态主机配置协议
作用：回答“我的DNS服务器和路由器应该是什么”的问题，使计算机自动配置
分配给你一个IP地址


### protocols


 #### ==IP-internet protocol==
 IP规定数据包如何从一这到那。[[#^fff033|参见上条]]
每个计算机都有独一无二的IP地址，源地址和目的地址使得信息传递成为可能
IP地址的形式如下（IPv4）：
```
#.#.#.#
```
每一位代表0-255，使用十进制，1个IP地址是4个字节，32比特
因此不同的IP地址大约有4亿个。

#### ==TCP==
可能是路由器过载
TCP的作用
1. 保证交付。在数据包上标序列号，这使得
	- 一堆被拆开的数据包被接收后可以组装回去
	- 有丢失时可以检测到
2. 提供端口号（port number）。使得能够在看到数据包时判断是什么类型的数据
	目前最常见的两种端口号是
	80  HTTP
	443 HTTPS
	![[Pasted image 20240713181041.png|400]]



#### 传递数据的协议
IP规范化地址；TCP通过序列号保证数据的传输，同时帮助服务器进行多任务处理
![[Pasted image 20240713181622.png|500]]
相当于TCP在数据外面包了一层，IP在这外面又包了第二层。当被接收时，先检查最外层的IP，剥掉，检查TCP，剥掉
- 当信息从一个位置发送到另一个位置时，会发送源 IP 地址、目标 IP 地址和 TCP 端口号。
- 这些协议还用于将大文件分割成多个部分或数据包。例如，一张猫的大照片可以分成多个数据包发送。当数据包丢失时，TCP/IP 可以再次向原始服务器请求丢失的数据包。
- 当所有数据都已发送和接收后，TCP 将进行确认。


#### HTTP
超文本传输协议：规定了网页浏览器以及网页服务器如何通信的协议
是应用层面的协议
![[Pasted image 20240713183356.png|500]]
![[Pasted image 20240713183627.png|500]]

举例，`https://www.example.com`这样的URL实际省略了最后的`/`，`/`代表一个文件夹。表示隐式代表正在访问该网页的根目录；
路径是`/`后面的内容，可以是文件，也可以是文件夹。如：`https://www.example.com/folder/file.html`
（现在大多数服务器省略.html后缀）
`www`——主机名
`com`——顶级域名（有很多，如edu cn...） ^b33ab1

#### GET & POST
两种向服务器请求信息的方式
举例，在浏览器上输入>http://www.harvard.edu
实际<u>计算机向服务器</u>发送了数据包，数据包的外面是以上谈到的IP等等，里面可能是这样的文本：
```
  GET / HTTP/2
  Host: www.harvard.edu
```
形如：
![[Pasted image 20240713184121.png]]
GET是要进行的操作，而HTTP/2只是HTTP的版本
另外还有一个<u>键值对</u>，键是host，值是www.harvard.edu
<u>服务器会返回</u>如下内容：
```
  HTTP/2 200
  Content-Type: text/html
  ...
```
确认正在使用的版本，一个数字是返回的<u>状态码</u>
说明信封里是什么类型的内容
![[Pasted image 20240713183906.png]]

可以在[cs50.dev](https://cs50.dev/)上分析 HTTP 协议的工作情况。例如，在终端窗口中输入以下内容：
```
  curl -I https://www.harvard.edu/
```
curl模拟浏览器的功能

状态码
```
  200 OK
  301 Moved Permanently
  302 Found
  304 Not Modified
  304 Temporary Redirect
  401 Unauthorized
  403 Forbidden
  404 Not Found
  418 I'm a Teapot
  500 Internal Server Error
  503 Service Unavailable
```

## 8.2 HTML 超文本标记语言
https://www.w3schools.com/html/
不是编程语言，是标记语言，只是呈现信息，可以用来模拟一个网页
HTML由<u>标签(tags)</u>组成，每个标签可能具有一些描述它的<u>属性(attributes)</u>

创建HTML文件：`code name.html`
运行使能够使用：`http-server
### 示例代码：
```html
<!DOCTYPE html>

<!-- Demonstrates HTML -->

<html lang="en">
    <head>
        <title>hello, title</title>
    </head>
    <body>
        hello, body
    </body>
</html>
```
拆解：
`<!DOCTYPE html>`-- 文档类型声明
<!-- Demonstrates HTML -->--注释
`<html lang="en">`
- HTML是标签。‘嘿浏览器，我的HTML来了’
- 标签之后的是属性。属性可以有值，这些值通过等号与属性关联，也是一个键值对。
`</html>`--关闭标签/结束标签

head和body也是标签。在任何开始标签和结束标签之间的东西通常被称作一个<u>元素</u>
在这里有html元素、head元素、body元素


### 段落标签
缩进和空格没有实际意义，要分段，使用段落标签：
```html
<p>
</p>
```

### 小标题（n最多可以到6）：
```html
<hn>
</hn>
```

加粗、斜体、下划线
b、i、u
### 列表
#### 无序列表标签：
```html
<ul>
    <li>foo</li>
    <li>bar</li>
    <li>baz</li>
</ul>
```
#### 有序列表标签：
```html
<ol>
    <li>foo</li>
    <li>bar</li>
    <li>baz</li>
</ol>
```
可以通过属性来指定从几开始，如：
```html
<ol start=6>
```

### 表格
```html
<!DOCTYPE html>

<!-- Demonstrates table -->

<html lang="en">
    <head>
        <title>table</title>
    </head>
    <body>
        <table>
            <tr>
                <td>1</td>
                <td>2</td>
                <td>3</td>
            </tr>
            <tr>
                <td>4</td>
                <td>5</td>
                <td>6</td>
            </tr>
            <tr>
                <td>7</td>
                <td>8</td>
                <td>9</td>
            </tr>
            <tr>
                <td>*</td>
                <td>0</td>
                <td>#</td>
            </tr>
        </table>
    </body>
</html>
```
tr——表格行
td——表格数据，即单元格

### 图片
形如：
```html
<img src=X.../>
```
示例：
```html
<!DOCTYPE html>

<!-- Demonstrates image -->

<html lang="en">
    <head>
        <title>image</title>
    </head>
    <body>
        <img alt="photo of bridge" src="bridge.png">
    </body>
</html>
```
说明：`<img alt="photo of bridge" src="bridge.png">`指定一个图片标签，通过属性链接到图片，并配文字

### 视频
```html
<!DOCTYPE html>

<!-- Demonstrates video -->

<html lang="en">
    <head>
        <title>video</title>
    </head>
    <body>
        <video controls muted>
            <source src="video.mp4" type="video/mp4">
        </video>
    </body>
</html>
```
controls muted也是属性，默认=true，但不写。有些属性不需要值。

### 超链接
```html
<!DOCTYPE html>

<!-- Demonstrates link -->

<html lang="en">
    <head>
        <title>link</title>
    </head>
    <body>
       Visit <a href="https://www.harvard.edu">Harvard</a>.
    </body>
</html>
```
输入url不会自动识别为超链接
需要使用<u>锚标签</u> a
超链接引用属性（hyper reference）：href = "url"
在锚标签结束前写下文本Harvard。显示大概是这样：Visit <u>Harvard</u>
	这些文本是人为设置的，你甚至可以写上另外一个url（钓鱼


可以夹着文字，如下面的‘or’
可以为每个连接设置ID，如： ^4ac571
```html
<body>
       Visit <a href="https://www.harvard.edu" id="harvard">Harvard</a>
       or <a href="https://www.yale.edu/" id="yale">Yale</a>.
</body>
```

### meta标签
Meta tags are used to hold information about the data within the HTML file.
如，以下是一个让网页内容自适应屏幕的meta标签：
```html
<head>
   <meta name="viewport" content="initial-scale=1, width=device-width">
   <title>meta</title>
</head>
```
再如做网页预览：
```html
<head>
	<meta property="og:title" content="CS50">
    <meta property="og:description" content="Introduction to the intellectual enterprises of computer science and the art of programming.">
    <meta property="og:image" content="cat.jpg">
    <title>meta</title>
</head>
```

### 表单
form表单是一个包含表单元素的区域。用于向服务器传输数据，从而实现用户与Web服务器的交互
input标签大多在form标签里面。input标签是self closing tag，它中间不夹任何东西。形如：
```html
<input name=X type=Y />
```
div标签：用于给出一个分区。有些需要分区的地方，实际上并不是段落，使用div更合理。[[Z#^8c7461]]
示例代码
![[Pasted image 20240713224146.png]]
![[Pasted image 20240713224310.png]]
### 搜索
URL不仅可以带有[[#^b33ab1|路径]]，还可以有键对值（以？）为前缀。形如：
https://www.example.com/path?key=value&key=value
如谷歌可以使用q=xxx来搜索


可以实现链接到谷歌的搜索
```html
<!DOCTYPE html>

<!-- Demonstrates form -->

<html lang="en">
    <head>
        <title>search</title>
    </head>
    <body>
        <form action="https://www.google.com/search" method="get">
            <input name="q" type="search">
            <input type="submit" value="Google Search">
        </form>
    </body>
</html>
```
还可以指定一些属性，改变这个搜索界面功能
```html
<!DOCTYPE html>

<!-- Demonstrates additional form attributes -->

<html lang="en">
    <head>
        <title>search</title>
    </head>
    <body>
        <form action="https://www.google.com/search" method="get">
            <input autocomplete="off" autofocus name="q" placeholder="Query" type="search">
            <button>Google Search</button>
        </form>
    </body>
</html>
```


检查HTML是否有效的网站：>https://validator.w3.org/

## 8.3 正则表达式
Regular expressions/ regexes
一种使用模式来验证输入的方法，确保用户提供的数据符合特定格式
如：
```html
<!DOCTYPE html>

<!-- Demonstrates type="email" -->

<html lang="en">
    <head>
        <title>register</title>
    </head>
    <body>
        <form>
            <input autocomplete="off" autofocus name="email" placeholder="Email" type="email">
            <button>Register</button>
        </form>
    </body>
</html>
```

<html lang="en">
    <head>
        <title>register</title>
    </head>
    <body>
        <form>
            <input autocomplete="off" autofocus name="email" placeholder="Email" type="email">
            <button>Register</button>
        </form>
    </body>
</html>

再如：
```html
<!DOCTYPE html>

<!-- Demonstrates pattern attribute -->

<html lang="en">
    <head>
        <title>register</title>
    </head>
    <body>
        <form>
            <input autocomplete="off" autofocus name="email" pattern=".+@.+\.edu" placeholder="Email" type="email">
            <button>Register</button>
        </form>
    </body>
</html>
```

正则表达式的模式：
https://cs50.harvard.edu/x/2024/notes/8/developer.mozilla.org/en-US/docs/Web/JavaScript/Guide/Regular_expressions
![[Pasted image 20240713165930.png|500]]

然而这种方式不能很好确保输入的有效性。因为客户端是不可控的，在开发者模式下，用户可以看到完整的HTML并可以进行修改。


## 8.4 CSS 叠层样式表
https://www.w3schools.com/css/
![[Pasted image 20240723103640.png]]
用来美化HTML
CSS中键值之间是用冒号来连接的。多个属性用分号隔开

![[Pasted image 20240714114330.png]]
![[Pasted image 20240714114345.png]]

### style属性
格式如下：
```html
<p style="这个标签的样式"></p>
```
可以使用style标签，也可以在某些标签中用style属性，示例如下： ^8c7461
```html
<!DOCTYPE html>

<!-- Removes outer DIV -->

<html lang="en">
    <head>
        <title>css</title>
    </head>
    <body style="text-align: center">
        <div style="font-size: large">
            John Harvard
        </div>
        <div style="font-size: medium">
            Welcome to my home page!
        </div>
        <div style="font-size: small">
            Copyright &#169; John Harvard
        </div>
    </body>
</html>
```

### HTML实体
有一些特殊符号，如上面的&#169是版权符号


### 语义标签
使用div标签无法区分每段的功能，可以使用语义标签，这在实现上没有区别，但是更明晰。如把上面的代码写成：
```html
<!DOCTYPE html>

<!-- Uses semantic tags instead of DIVs -->

<html lang="en">
    <head>
        <title>css</title>
    </head>
    <body style="text-align: center">
        <header style="font-size: large">
            John Harvard
        </header>
        <main style="font-size: medium">
            Welcome to my home page!
        </main>
        <footer style="font-size: small">
            Copyright &#169; John Harvard
        </footer>
    </body>
</html>
```



### style标签
可以在head标签里夹style标签。上面的代码可以写成：
```html
<!-- Demonstrates class selectors -->

<html lang="en">
    <head>
        <style>

            .centered
            {
                text-align: center;
            }

            .large
            {
                font-size: large;
            }

            .medium
            {
                font-size: medium;
            }

            .small
            {
                font-size: small;
            }

        </style>
        <title>css</title>
    </head>
    <body class="centered">
        <header class="large">
            John Harvard
        </header>
        <main class="medium">
            Welcome to my home page!
        </main>
        <footer class="small">
            Copyright &#169; John Harvard
        </footer>
    </body>
</html>
```

注意，style标签里的花括号和分号不可以省

可以设置某个标签的格式，如：
可以设置在某个条件下标签的格式，如设置当光标在标签上悬停时出现下划线，如：
```html
<style>

a
{
	color: red;
	text-decoration: none;
}

a:hover
{
	text-decoration: underline
}
</style>
```



可以设置[[#^4ac571|ID]]的格式，ID用井号表示：
```html
<style>

#harvard
{
	color: red;
}

#yale
{
	color: blue;
}
</style>
```


### 类
可以在style标签里面创建类，这样在style代码里要调整成该格式时可以直接使用。类的属性是class。
如可以直接写
```html
<body class="centered">
```
用点号表示类，创建形式如下：
```html
.centered
{
    text-align: center;
}

.large
{
    font-size: large;
}

.medium
{
    font-size: medium;
}

.small
{
    font-size: small;
}
```
一个类可以打包多个属性，如：
```
.centered
{
    text-align: center;
    color： red；
}
```


### css文件
可以把上面在style标签里创建的类写到css文件，使用link标签来引用
```html
<link href="style.css" rel="stylesheet">
```



## 第三方框架
有些已有的模板可用，如Bootstrap
引用Bootstrap，在头部用link标签链接Bootstrap：
```html
<head>
      <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/css/bootstrap.min.css" rel="stylesheet" integrity="sha384-T3c6CoIi6uLrA9TneNEoa7RxnatzjcDSCmG1MXxSR1GAsXEV/Dwwykc2MPK8M2HN" crossorigin="anonymous">
    <title>favorites</title>
</head>
```

这些第三方框架会有很多已有的类，可以直接使用：
```html
<form action="https://www.google.com/search" class="mt-4" method="get">
	<input autocomplete="off" autofocus class="form-control form-control-lg mb-4 mx-auto w-50" name="q" placeholder="Query" type="search">
	<button class="btn btn-light">Google Search</button>
	<button class="btn btn-light" name="btnI">I'm Feeling Lucky</button>
</form>
```

## 8.5 JavaScript
https://www.w3schools.com/js/
https://developer.mozilla.org/en-US/docs/Web/JavaScript

### 基本语法
#### 变量
JS中变量不声明类型，当第一次声明变量，用var开头
```JavaScript
var a = 44;
```

#### 条件
if, else if, else, switch, ?:都适用

#### 循环
do while, while, for 都适用
循环每一个key：
```JavaScript
for(var key in object)
{
}
```
循环每一个value：
```JavaScript
for(var key of object)
{
}
```
如对下面这个数组，使用`for(var day in wkArray`，输出的是key即0123...
使用`for(var day od wkArray`输出的是值，即Monday...
![[Pasted image 20240714172136.png|300]]
#### 函数
使用function关键字
函数可以是无名的

#### 数组
```JavaScript
var nums = [1,2,3];
```
可以是不同类型的
```JavaScript
var mixed = [1, true, 3.33, 'five'];
```
#### 面对对象编程
变量和数组都是对象。
数组的map（）函数用来对数组中每个元素都使用函数
![[Pasted image 20240714173003.png|500]]
注意在上面这段代码中，直接在map函数里面写完了一个匿名函数


#### events
用onclick属性

### HTML与JavaScript

可以用script标签来写js，也可以用外部文件

html中可以用onsubmit属性来调用上面的JavaScript代码，但不提倡这样做。一个例子：
```html
<!DOCTYPE html>

<!-- Demonstrates onsubmit -->

<html lang="en">
    <head>
        <script>

            function greet()
            {
                alert('hello, ' + document.querySelector('#name').value);
            }

        </script>
        <title>hello</title>
    </head>
    <body>
        <form onsubmit="greet(); return false;">
            <input autocomplete="off" autofocus id="name" placeholder="Name" type="text">
            <input type="submit">
        </form>
    </body>
</html>
```


更好的做法是：
```html
<!DOCTYPE html>

<!-- Demonstrates onsubmit -->

<html lang="en">
    <head>
        <script>

            function greet()
            {
                alert('hello, ' + document.querySelector('#name').value);
            }

        </script>
        <title>hello</title>
    </head>
    <body>
        <form onsubmit="greet(); return false;">
            <input autocomplete="off" autofocus id="name" placeholder="Name" type="text">
            <input type="submit">
        </form>
    </body>
</html>
```



### 监听：
```html
<!DOCTYPE html>

<!-- Demonstrates DOMContentLoaded -->

<html lang="en">
    <head>
        <script>

            document.addEventListener('DOMContentLoaded', function() {
                document.querySelector('form').addEventListener('submit', function(e) {
                    alert('hello, ' + document.querySelector('#name').value);
                    e.preventDefault();
                });
            });

        </script>
        <title>hello</title>
    </head>
    <body>
        <form>
            <input autocomplete="off" autofocus id="name" placeholder="Name" type="text">
            <input type="submit">
        </form>
    </body>
</html>
```


```html
<!DOCTYPE html>

<!-- Demonstrates programmatic changes to style -->

<html lang="en">
    <head>
        <title>background</title>
    </head>
    <body>
        <button id="red">R</button>
        <button id="green">G</button>
        <button id="blue">B</button>
        <script>

            let body = document.querySelector('body');
            document.querySelector('#red').addEventListener('click', function() {
                body.style.backgroundColor = 'red';
            });
            document.querySelector('#green').addEventListener('click', function() {
                body.style.backgroundColor = 'green';
            });
            document.querySelector('#blue').addEventListener('click', function() {
                body.style.backgroundColor = 'blue';
            });

        </script>
    </body>
</html>
```
JavaScript把css的-改成大写字母，用驼峰表示法



```html
<!DOCTYPE html>

<html lang="en">
    <head>
        <script>

            // Toggles visibility of greeting
            function blink()
            {
                let body = document.querySelector('body');
                if (body.style.visibility == 'hidden')
                {
                    body.style.visibility = 'visible';
                }
                else
                {
                    body.style.visibility = 'hidden';
                }
            }

            // Blink every 500ms
            window.setInterval(blink, 500);

        </script>
        <title>blink</title>
    </head>
    <body>
        hello, world
    </body>
</html>
```



```html
<!DOCTYPE html>

<html lang="en">

    <head>
        <title>autocomplete</title>
    </head>

    <body>

        <input autocomplete="off" autofocus placeholder="Query" type="text">

        <ul></ul>

        <script src="large.js"></script>
        <script>
      
            let input = document.querySelector('input');
            input.addEventListener('keyup', function(event) {
                let html = '';
                if (input.value) {
                    for (word of WORDS) {
                        if (word.startsWith(input.value)) {
                            html += `<li>${word}</li>`;
                        }
                    }
                }
                document.querySelector('ul').innerHTML = html;
            });

        </script>

    </body>
</html>
```



```html
<!DOCTYPE html>

<html lang="en">
    <head>
        <title>geolocation</title>
    </head>
    <body>
        <script>
          
            navigator.geolocation.getCurrentPosition(function(position) {
                document.write(position.coords.latitude + ", " + position.coords.longitude);
            });

        </script>
    </body>
</html>
```




### DOM
Document Object Model
![[Pasted image 20240714175907.png]]
![[Pasted image 20240714180020.png]]



jQuery是一个JavaScript库，其中一个功能是简化输入
如
![[Pasted image 20240714180320.png]]
简化成
![[Pasted image 20240714180335.png]]









# LECTURE 9 FLASK
## FLASK
python的第三方库，使得用python实现网络应用更方便