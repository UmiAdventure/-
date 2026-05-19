# 1 shell脚本
大多数 shell 都有自己的一套脚本语言，包括<u>变量、控制流和自己的语法</u>。shell 脚本与其他脚本语言不同之处在于，shell 脚本针对 shell 所从事的相关工作进行了优化。因此，创建命令流程（pipelines）、将结果保存到文件、从标准输入中读取输入，这些都是 shell 脚本中的原生操作，这让它比通用的脚本语言更易用。

## 变量
- 赋值
```shell
foo=bar
```
注意，不可以加等号。错误示例：foo = bar。这样解释器会把foo看成程序，=和bar看做参数。
- 访问变量中存储的数值，其语法为 `$foo`
- `echo $foo`

## 字符串
Bash 中的字符串通过 `'` 和 `"` 分隔符来定义，但是它们的含义并不相同。
<u>以 ' 定义的字符串为原义字符串</u>，其中的变量不会被转义，而 <u>" 定义的字符串会将变量值进行替换</u>。
![[Pasted image 20240827212837.png|150]]

## 流程控制
`bash` 也支持 `if`, `case`, `while` 和 `for` 这些控制流关键字

## 函数
```shell
mcd () {
    mkdir -p "$1"
    cd "$1"
}
```
- 可以直接在shell中输入函数，然后可以用；
- 也可以写入文件：`source mcd.sh`执行名为 mcd.sh 的脚本文件


- $1 是脚本的第一个参数，类似于`argv`。与其他脚本语言不同的是，bash 使用了很多特殊的变量来表示参数、错误代码和相关变量。下面列举了其中一些变量，更完整的列表可以参考>https://www.tldp.org/LDP/abs/html/special-chars.html。

$0 - 脚本名
$1 到 $9 - 脚本的参数。 $1 是第一个参数，依此类推。
$@ - 所有参数
$# - 参数个数
$? - 前一个命令的返回值
	可以用`ehco $?`检查上一条命令是否出错。
	例`echo hello` `ehco $?`返回值将是0
$\$ - 当前脚本的进程识别码
!! - 完整的上一条命令，包括参数。常见应用：当你因为权限不足执行命令失败时，可以使用 sudo !! 再尝试一次。
$_ - 上一条命令的最后一个参数。如果你正在使用的是交互式 shell，你可以通过按下 Esc 之后键入 . 来获取这个值。




![[Pasted image 20240827215050.png|400]]

## 命令替换
把输出存储到变量中
`foo=$(pwd)`
（$用来转义）
`echo "we are in $(pwd)"

## 进程替换
<( CMD ) 会执行 CMD 并将结果输出到一个临时文件中，并将 <( CMD ) 替换成临时文件名。
【cmd代指任何命令】
这在我们希望返回值通过文件而不是 STDIN 传递时很有用。
例如， `diff <(ls foo) <(ls bar)` 会显示文件夹 foo 和 bar 中文件的区别。
再如，`cat <(ls) <(ls ..)`将输出本级目录和母级目录

## 应用
```shell
#!/bin/bash

echo "Starting program at $(date)" # date会被替换成日期和时间

echo "Running program $0 with $# arguments with pid $$"

for file in "$@"; do
    grep foobar "$file" > /dev/null 2> /dev/null
    # 如果模式没有找到，则grep退出状态为 1
    # 我们将标准输出流和标准错误流重定向到Null，因为我们并不关心这些信息
    #2>是重定向标准错误流
    if [[ $? -ne 0 ]]; then
        echo "File $file does not have any foobar, adding one"
        echo "# foobar" >> "$file"
    fi
done
```
在条件语句中，我们比较 $? 是否等于 0。 Bash 实现了许多类似的比较操作，您可以查看 test 手册>https://man7.org/linux/man-pages/man1/test.1.html 在 bash 中进行比较时，尽量使用双方括号 \[\[ ]] 而不是单方括号 \[ ]，这样会降低犯错的几率，尽管这样并不能兼容 sh。 更详细的说明参见>http://mywiki.wooledge.org/BashFAQ/031

）


## 通配符
- 通配符 - 当你想要利用通配符进行匹配时，你可以分别<u>使用 `?` 和 `*` 来匹配一个或任意个字符</u>。例如，对于文件 `foo`, `foo1`, `foo2`, `foo10` 和 `bar`, `rm foo?` 这条命令会删除 `foo1` 和 `foo2` ，而 `rm foo*` 则会删除除了 `bar` 之外的所有文件。

- 花括号 `{}` - 当你有一系列的指令，其中包含一段公共子串时，可以用花括号来自动展开这些命令。这在批量移动或转换文件时非常方便。
```shell
convert image.{png,jpg}
# 会展开为
convert image.png image.jpg
```

- 可以笛卡尔积展开，甚至可以省略
```shell
# 下面命令会创建 foo/a, foo/b, ... foo/h, bar/a, bar/b, ... bar/h 这些文件
touch {foo,bar}/{a..h}
touch foo/x bar/y
```

- 也可以结合通配使用
```shell
mv *{.py,.sh} folder
# 会移动所有 *.py 和 *.sh 文件
```

```shell
mkdir foo bar

# 下面命令会创建 foo/a, foo/b, ... foo/h, bar/a, bar/b, ... bar/h 这些文件
touch {foo,bar}/{a..h}
touch foo/x bar/y
# 比较文件夹 foo 和 bar 中包含文件的不同
diff <(ls foo) <(ls bar)
# 输出
# < x
# ---
# > y
```

## Python
这是一段 Python 脚本，作用是将输入的参数倒序输出：

```shell
#!/usr/local/bin/python
import sys
for arg in reversed(sys.argv[1:]):
    print(arg)
```

内核知道去用 python 解释器而不是 shell 命令来运行这段脚本，是因为脚本的开头第一行的 shebang

shebang告诉shell Python的位置。

由于每个设备中Python的位置可能不一样，在 `shebang` 行中使用 [`env`](https://man7.org/linux/man-pages/man1/env.1.html) 命令是一种好的实践，它会利用环境变量中的程序来解析该脚本，这样就提高了您的脚本的可移植性。`env` 会利用我们第一节讲座中介绍过的 `PATH` 环境变量来进行定位。 
使用了 `env` 的 shebang 看上去是这样的 `#!/usr/bin/env python`。

## shellcheck
https://github.com/koalaman/shellcheck
检查sh/bash 脚本中的错误

shell 函数和脚本有如下一些不同点：

- 函数只能与 shell 使用相同的语言，脚本可以使用任意语言。因此在脚本中包含 shebang 是很重要的。
- 函数仅在定义时被加载，脚本会在每次被执行时加载。这让函数的加载比脚本略快一些，但每次修改函数定义，都要重新加载一次。
- 函数会在当前的 shell 环境中执行，脚本会在单独的进程中执行。因此，函数可以对环境变量进行更改，比如改变当前工作目录，脚本则不行。脚本需要使用 export 将环境变量导出，并将值传递给环境变量。
- 与其他程序语言一样，函数可以提高代码模块性、代码复用性并创建清晰性的结构。shell 脚本中往往也会包含它们自己的函数定义。


# 2 Shell 工具
## 查看命令用法
### -l或--help
### man
### tldr
- 网页版
- 安装后直接运行`tldr cmd`


## 查找文件
### find

在当前目录下查找名称为src类型为文件夹的
```shell
find . -name src -type d
```
 查找所有文件夹路径中包含test的python文件
```
find . -path '*/test/*.py' -type f
```
 查找前一天修改的所有文件
```
find . -mtime -1
```
 查找所有大小在500k至10M的tar.gz文件
```
find . -size +500k -size -10M -name '*.tar.gz
```


注意：type表示的是文件f或目录d，而不是文件类型。
要按文件类型查找要在名称里

如果您希望模式匹配时是不区分大小写，可以使用<u> -iname</u> 选项


也可以执行操作
删除全部扩展名为.tmp 的文件
```
find . -name '*.tmp' -exec rm {} \;
```
查找全部的 PNG 文件并将其转换为 JPG
```
find . -name '*.png' -exec convert {} {}.jpg \;
```



### fd
它有很多不错的默认设置，例如输出着色、默认支持正则匹配、支持 unicode 并且我认为它的语法更符合直觉。以模式 PATTERN 搜索的语法是 <u>fd PATTERN</u>。
例`fd ".*py"`

### locate
通过<u>编译索引或建立数据库</u>而不是每次都搜索文件的方式来实现更加快速地搜索
例`locate missing-semester


## 查找代码
### grep

`-R`遍历整个目录

 `-C` ：获取查找结果的上下文（Context）
 举例来说， `grep -C 5` 会输出匹配结果前后五行。
 
 `-v` 将对结果进行反选（Invert），也就是输出不匹配的结果

```shell
# 查找所有使用了 requests 库的文件
rg -t py 'import requests'
# 查找所有没有写 shebang 的文件（包含隐藏文件）
rg -u --files-without-match "^#!"
# 查找所有的foo字符串，并打印其之后的5行
rg foo -A 5
# 打印匹配的统计信息（匹配的行和文件的数量）
rg --stats PATTERN
```


我们有很多办法可以对 `grep -R` 进行改进，例如使其忽略 `.git` 文件夹，使用多 CPU 等等。
因此也出现了很多它的替代品，包括 [ack](https://beyondgrep.com/), [ag](https://github.com/ggreer/the_silver_searcher) 和 [rg](https://github.com/BurntSushi/ripgrep)。

## 查找使用过的命令
### history
在标准输出中打印 shell 中的历史命令。
可以利用管道将输出结果传递给 grep 进行模式搜索。 `history | grep find` 会打印包含 find 子串的命令。

 ### Ctrl+R 
 对命令历史记录进行回溯搜索。
 敲 Ctrl+R 后您可以输入子串来进行匹配，查找历史命令行。
反复按下就会在所有搜索结果中循环。

### zsh
(已安装待完善)
在 zsh 中，使用方向键上或下也可以完成这项工作。

Ctrl+R 可以配合 fzf 使用。fzf 是一个通用的模糊查找工具，它可以和很多命令一起使用。这里我们可以对历史命令进行模糊查找并将结果以赏心悦目的格式输出。

另外一个和历史命令相关的技巧我喜欢称之为 基于历史的自动补全。 这一特性最初是由 fish shell 创建的，它可以根据您最近使用过的开头相同的命令，动态地对当前的 shell 命令进行补全。这一功能在 zsh 中也可以使用，它可以极大的提高用户体验。

你可以修改 shell history 的行为，例如，如果在命令的开头加上一个空格，它就不会被加进 shell 记录中。当你输入包含密码或是其他敏感信息的命令时会用到这一特性。 为此你需要在 .bashrc 中添加 HISTCONTROL=ignorespace 或者向 .zshrc 添加 setopt HIST_IGNORE_SPACE。 如果你不小心忘了在前面加空格，可以通过编辑 .bash_history 或 .zhistory 来手动地从历史记录中移除那一项。

## 文件夹导航

查看文件夹结构
- `list -R
- `tree
- broot

之前对所有操作我们都默认一个前提，即您已经位于想要执行命令的目录下，但是如何才能高效地在目录间随意切换呢？有很多简便的方法可以做到，比如设置 alias，使用 [ln -s](https://man7.org/linux/man-pages/man1/ln.1.html) 创建符号连接等。而开发者们已经想到了很多更为精妙的解决方案。

由于本课程的目的是尽可能对你的日常习惯进行优化。因此，我们可以使用 [`fasd`](https://github.com/clvv/fasd) 和 [autojump](https://github.com/wting/autojump) 这两个工具来查找最常用或最近使用的文件和目录。

Fasd 基于 [_frecency_](https://developer.mozilla.org/en-US/docs/Mozilla/Tech/Places/Frecency_algorithm) 对文件和文件排序，也就是说它会同时针对频率（_frequency_）和时效（_recency_）进行排序。默认情况下，`fasd` 使用命令 `z` 帮助我们快速切换到最常访问的目录。例如， 如果您经常访问 `/home/user/files/cool_project` 目录，那么可以直接使用 `z cool` 跳转到该目录。对于 autojump，则使用 `j cool` 代替即可。

还有一些更复杂的工具可以用来概览目录结构，例如 [`tree`](https://linux.die.net/man/1/tree), [`broot`](https://github.com/Canop/broot) 或更加完整的文件管理器，例如 [`nnn`](https://github.com/jarun/nnn) 或 [`ranger`](https://github.com/ranger/ranger)。


![[Pasted image 20240828151214.png]]