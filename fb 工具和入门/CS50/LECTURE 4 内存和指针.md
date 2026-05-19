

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
```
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
```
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



