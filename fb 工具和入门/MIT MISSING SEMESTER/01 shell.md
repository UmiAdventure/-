#linux #shell
# 0参考资料
- 网页版手册页>https://man7.org/linux/man-pages/index.html
- the bash guide>https://guide.bash.academy/ 
- shellcheck>https://github.com/koalaman/shellcheck

# 1
shell是实现命令行或文本的主要工具之一。
终端是能显示shell的窗口。
有多种种类，包括bash、powershell（Windows）等等。其核心功能都是一样的：<u>它允许你执行程序，输入并获取某种半结构化的输出</u>

# 2
## 打开shell
Windows：菜单+W，输入cmd
`$` 符号表示您现在的身份不是 root 用户
## 命令
- date
- cat 打印文件内容
- tail 打印输入的最后n行，使用参数-n数字
一些实用命令[[LECTURE 1#^22a5c3]] ^a53485


## 参数
命令空格后面的东西
- 如echo是重复给出的参数的命令
![[Pasted image 20240827112624.png|300]]

参数由空格分隔。如果是多单词参数，要使用引号（单或双）或者转义符`\`
如：`mkdir my\ phto`


# 3.环境变量
shell怎么知道每个命令如何执行？
	自带程序，能够确定程序的位置。通过环境变量搜索程序

环境变量是在启动shell时设置的东西

<u>shell 是一个编程环境</u>，所以它具备变量、条件、循环和函数（<u>编写shell脚本</u>）。当你在 shell 中执行命令时，您实际上是在执行一段 shell 可以解释执行的简短代码。如果你要求 shell 执行某个指令，但是该指令并不是 shell 所了解的编程关键字，那么它会去咨询 _环境变量_ `$PATH`。它会列出当 shell 接到某条指令时，进行程序搜索的路径。

## <u>路径变量$PATH</u>
运行echo $PATH会得到一个由：分隔的列表
![[Pasted image 20240827143538.png]]
![[Pasted image 20240827144010.png]]每次键入程序名称，都会在计算机上搜索这个路径列表，寻找程序

## <u>which</u>
用来查看某个程序的<u>绝对位置</u>
![[Pasted image 20240827143842.png]]

## <u>路径</u>
shell 中的路径是一组被分割的目录，在 Linux 和 macOS 上使用 `/` 分割，而在 Windows 上是 `\`。路径 `/` 代表的是系统的根目录，所有的文件夹都包括在这个路径之下，在 Windows 上每个盘都有一个根目录（例如： `C:\`）
Linux 文件系统中，如果某个路径以 `/` 开头，那么它是一个 _绝对路径_，其他的都是 _相对路径_ 。相对路径是指相对于当前工作目录的路径，当前工作目录可以使用 `pwd` 命令来获取。

## <u>pwd</u>
知道<u>目前</u>所在相对位置，然后可以前进或后退

## <u>cd</u>
注意：返回母级也可以用cd，也可以越级
如
![[Pasted image 20240827144538.png]]
另外`cd~`是返回家目录（home directory）
	家目录是在Unix、Linux、macOS等操作系统中，为每个用户分配的一个私有目录。通常是/home/username
`cd-`切换到之前所在的目录。由此可以实现在两个不同的目录之间切换
`cd/`返回根目录（linux）

## <u>ls</u>
`ls..`将列出上一级目录的所有文件
tips：在ls后cd可以使用tab来自动补全

P.S.ls是Linux的命令，Windows的等效命令是dir

# 4标记和选项

大多数的命令接受<u>标记和选项</u>（带有值的标记），它们以 - 开头，并可以改变程序的行为

一般，把-和单个字母的组合称为标志，不带任何值；带值的是选项
如-a是标志，-c是选项

## `-h` 或 `--help` 
可以打印帮助信息，以便了解有哪些可用的标记或选项。例如`ls --help`显示如下（部分）：
![[Pasted image 20240827152904.png]]

<u>-l</u>（是小写L）
这个参数可以更加详细地列出目录下文件或文件夹的信息。
![[Pasted image 20240827155751.png]]
这个参数可以更加详细地列出目录下文件或文件夹的信息。首先，本行第一个字符 d 表示 missing 是一个目录。然后接下来的九个字符，每三个字符构成一组。  它们分别代表了文件所有者（missing），用户组（users） 以及其他所有人具有的权限。其中 - 表示该用户不具备相应的权限。
read 查看目录的文件列表
write 允许在该目录中重命名、创建或删除文件。
	如果对某文件有w而其目录没有，那么你只可以清空它而不能删除它
execute 允许进入该目录（搜索
	所以x是rw的必要条件


## <u>man</u>
网页>https://man7.org/linux/man-pages/index.html
手册页，显示更多关于命令的用法
注意，man是一个程序，它以另一个程序（要查询的）为参数。例：`man ls`
手册页提供了与--help得到的信息相似，但这个界面更便于浏览和阅读。通常在底部，你还会找到示例、编写者信息、更多信息的位置等信息。

# 5组合
 在程序间创建连接，文件交互

## 流
在 shell 中，程序有两个主要的“流”：它们的输入流和输出流。 通常，一个程序的输入输出流都是终端。键盘作为输入，显示器作为输出。 但是，我们也可以重定向这些流

<u>重定向</u>最简单的方法是<u>尖括号</u>

### `< file` 和 `> file`
这两个命令可以将程序的输入输出流分别重定向到文件：
"<"表示将这个程序的输入重定向为这个文件的内容，">"表示将前面程序的输出重定向到这个文件中。

举例
```shell
echo hello > hello.txt
```
把echo的输出写入hello.tet

举例
```shell
cat < hello.txt
```
把文件的内容当cat的输入

举例，实现复制
```shell
cat < hello.txt > hello2.txt
```

### `>>` 向一个文件追加内容
append而非>的覆盖

### 管道`|`
将左边的输出作为右边的输入
```
 ls -l / | tail -n1
```
输出ls帮助里的最后一行
[[#^a53485|注]]

管道不仅可以用来处理文字，还可以处理图像甚至视频

# 6 root

## root
unix系统的root用户相当于管理员，拥有相当大的权限

通常在不以根用户的身份直接登录系统，因为这样可能会因为某些错误的操作而破坏系统。
有一件事情是您必须作为根用户才能做的，那就是向 `sysfs` 文件写入内容。系统被挂载在 `/sys` 下，`sysfs` 文件则暴露了一些内核（kernel）参数。

## sudo
在需要root身份时，使用 <u>sudo 命令</u>。以 su（super user 或 root 的简写）的身份执行一些操作。 当您遇到拒绝访问（permission denied）的错误时，通常是因为此时您必须是根用户才能操作。然而，请再次确认您是真的要执行此操作。

```shell
$ sudo find -L /sys/class/backlight -maxdepth 2 -name '*brightness*'
/sys/class/backlight/thinkpad_screen/brightness
$ cd /sys/class/backlight/thinkpad_screen
$ sudo echo 3 > brightness
An error occurred while redirecting file 'brightness'
open: Permission denied
```
出乎意料的是，我们还是得到了一个错误信息。毕竟，我们已经使用了 sudo 命令！关于 shell，有件事我们必须要知道。|、>、和 < 是通过 shell 执行的，而不是被各个程序单独执行。 echo 等程序并不知道 | 的存在，它们只知道从自己的输入输出流中进行读写。 回到上面更改屏幕亮度命令执行的报错，为了能让 sudo echo 命令输出的亮度值写入 brightness 文件， shell (权限为当前用户) 会先尝试打开 brightness 文件，但此时操作 shell 的不是根（root）用户，所以系统拒绝了这个打开操作，提示无权限。

明白这一点后，我们可以这样操作：
```
$ echo 3 | sudo tee brightness
```

此时打开 /sys 文件的是 ==tee== 这个程序，并且该程序以 root 权限在运行，因此操作可以进行。 这样您就可以在 /sys 中愉快地玩耍了，例如修改系统中各种 LED 的状态（路径可能会有所不同）：
```
$ echo 1 | sudo tee /sys/class/leds/input6::scrolllock/brightness
```

tee命令：将内容写入一个文件，同时将它输出到标准输出
`sudo tee`：run tee as root

## sudo su
==或者==使用`sudo su`命令 以root身份执行

## 应用
```shell
cd leds/input4\:\:scrolllock/
echo 1 | sudo tee brightness
```
上面程序打开键盘的led灯，由此可以设置当收到邮件时led灯闪烁
# 7 打开文件
xdg-open
但要先安装xdg-utils

# 课后练习


[习题解答](https://missing-semester-cn.github.io/missing-notes-and-solutions/2020/solutions//course-shell-solution) 

1. 本课程需要使用类 Unix shell，例如 Bash 或 ZSH。如果您在 Linux 或者 MacOS 上面完成本课程的练习，则不需要做任何特殊的操作。如果您使用的是 Windows，则您不应该使用 cmd 或是 Powershell；您可以使用 [Windows Subsystem for Linux](https://docs.microsoft.com/en-us/windows/wsl/) 或者是 Linux 虚拟机。使用 `echo $SHELL` 命令可以查看您的 shell 是否满足要求。如果打印结果为 `/bin/bash` 或 `/usr/bin/zsh` 则是可以的。
2. 在 `/tmp` 下新建一个名为 `missing` 的文件夹。
3. 用 `man` 查看程序 `touch` 的使用手册。
4. 用 `touch` 在 `missing` 文件夹中新建一个叫 `semester` 的文件。
5. 将以下内容一行一行地写入 `semester` 文件：
    
    ```
     #!/bin/sh
     curl --head --silent https://missing.csail.mit.edu
    ```
    
    第一行可能有点棘手， `#` 在 Bash 中表示注释，而 `!` 即使被双引号（`"`）包裹也具有特殊的含义。 单引号（`'`）则不一样，此处利用这一点解决输入问题。更多信息请参考 [Bash quoting 手册](https://www.gnu.org/software/bash/manual/html_node/Quoting.html)
    
6. 尝试执行这个文件。例如，将该脚本的路径（`./semester`）输入到您的 shell 中并回车。如果程序无法执行，请使用 `ls` 命令来获取信息并理解其不能执行的原因。
7. 查看 `chmod` 的手册(例如，使用 `man chmod` 命令)
    
8. 使用 `chmod` 命令改变权限，使 `./semester` 能够成功执行，不要使用 `sh semester` 来执行该程序。您的 shell 是如何知晓这个文件需要使用 `sh` 来解析呢？更多信息请参考：[shebang](https://en.wikipedia.org/wiki/Shebang_(Unix))
    
9. 使用 `|` 和 `>` ，将 `semester` 文件输出的最后更改日期信息，写入主目录下的 `last-modified.txt` 的文件中
    
10. 写一段命令来从 `/sys` 中获取笔记本的电量信息，或者台式机 CPU 的温度。注意：macOS 并没有 sysfs，所以 Mac 用户可以跳过这一题。




## 笔记：
- 一定要先用pwd确定现在位置
- 第6题，报错permission denied,使用`ls -l`查看发现没有执行权限。原因是通过touch创建的是空文件，默认为文本文件。文本文件不是可执行程序。
- 第8题，可以用`chmod 777 semester`，我用的是`chmod a=rwx`
- 第9题
```shell
./semester | grep last-modified > ~/last-modified.txt
```
解释：./semester得出一串东西，里面包含last-modified；把执行semester后的一串当作grep的输入，在其中查找last-modified；把查找得到的写入家目录中的txt
grep是高级查找命令
- 第10题
答案1：
```shell
cat /sys/class/power_supply/BAT1/capacity
```
答案2：
先查找
```shell
find /sys -type f -name '*capacity*'
```

## ==***Q***==：
我用上面的查找命令只找到了`/sys/devices/LNXSYSTM:00/LNXSYBUS:00/ACPI0004:00/PNP0C0A:00/power_supply/BAT1/capacity
没有答案1的路径。但答案1的路径确实存在。
btw以上路径也可行。
文心说不同的路径只是代表了不同的访问方式和不同的目录结构层次。