## 日志处理
日志处理通常是一个比较典型的数据整理应用场景，因为我们经常需要在日志中查找某些信息

哪些用户曾经尝试过登录我们的服务器：
```
ssh myserver journalctl
```

把涉及 sshd 的信息过滤出来：
```bash
ssh myserver journalctl | grep sshd
```
注意，这里我们使用管道将一个远程服务器上的文件传递给本机的 `grep` 程序

把这么大的文件流直接传输到我们本地的电脑上再进行过滤是对流量的一种浪费。因此我们采取另外一种方式，我们先在远端机器上过滤文本内容，然后再将结果传输到本机。 注意下面的引号
```bash
ssh myserver 'journalctl | grep sshd | grep "Disconnected from"' | less
```
==`less`== 为我们创建来一个文件分页器

为了进一步节省流量，我们甚至可以将当前过滤出的日志保存到文件中，这样后续就不需要再次通过网络访问该文件了
```bash
$ ssh myserver 'journalctl | grep sshd | grep "Disconnected from"' > ssh.log
$ less ssh.log
```

## ==sed== 
是一个基于文本编辑器 ed 构建的 “流编辑器” 。
在 sed 中，最常用的是 s，即 替换 命令。
s 命令的语法如下：<u>s/REGEX/SUBSTITUTION/</u>, 其中 REGEX 部分是我们需要使用的正则表达式，而 SUBSTITUTION 是用于替换匹配结果的文本。
例：
```bash
ssh myserver journalctl
 | grep sshd
 | grep "Disconnected from"
 | sed 's/.*Disconnected from //'
```

又例：
```bash
echo 'ababcab' | sed 's/\(ab\)*'//g'
```

## ==正则表达式==

- `.` 除换行符之外的 “任意单个字符”
- `*` 匹配前面字符零次或多次
- `+` 匹配前面字符一次或多次
- `[abc]` 匹配 `a`, `b` 和 `c` 中的任意一个
- `(RX1|RX2)` 任何能够匹配 `RX1` 或 `RX2` 的结果
- `^` 行首
- `$` 行尾

sed 的正则表达式有些时候是比较奇怪的，它需要你在这些模式前添加 `\`才能使其具有特殊含义。或者，您也可以添加 -E 选项来支持这些匹配（在sed后面加-E，这样后面不需要写很多`\`）

### 贪婪
`*` 和 `+` 在默认情况下是贪婪模式，也就是说，它们会尽可能多的匹配文本。
因此上面的指令对于下面的这条记录会把第二个Disconnected from（含）之前的东西，包括用户名删掉
```
Jan 17 03:13:00 thesquareplanet.com sshd[2631]: Disconnected from invalid user Disconnected from 46.97.239.16 port 55920 [preauth]
```

对于某些正则表达式的实现来说，您可以给 * 或 + 增加一个 ? 后缀使其变成非贪婪模式，但是很可惜 sed 并不支持该后缀。不过，我们可以切换到 perl 的命令行模式，该模式支持编写这样的正则表达式：

```bash
perl -pe 's/.*?Disconnected from //'
```









