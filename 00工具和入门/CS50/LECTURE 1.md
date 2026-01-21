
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

一些常见终端指令： ^22a5c3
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
	使用示例：`mv hello.c bye.c ^bfcddf
- `rm`, remove删除
	- 使用示例：`rm hello.c
	         `y/n
	- 如果确定删除，不希望出现提示，可以用`rm -f`
	- 删除folder`rm -r
	- `rm -rf problem_set
- `rmdir`, for removing (deleting) directories

- r means recursively
- f means forcibly


#tips ==AVOID MAGIC NUMBER==
做法：用#define或者const变量来代替数字

