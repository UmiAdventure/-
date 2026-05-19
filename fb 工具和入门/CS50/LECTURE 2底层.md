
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

^2fba4f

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

