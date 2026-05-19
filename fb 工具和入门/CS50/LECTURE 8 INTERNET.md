#html #css #js 
# 1 INTERNET PRIMER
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

# 2 HTML 
https://www.w3schools.com/html/
超文本标记语言
不是编程语言，是标记语言，只是呈现信息，可以用来模拟一个网页
HTML由<u>标签(tags)</u>组成，每个标签可能具有一些描述它的<u>属性(attributes)</u>

标签就是盒子。搭建网站就是用标签分隔盒子，用样式控制外观和位置（[[LECTURE 8 INTERNET#^3bf9c5|CSS]]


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

# 3 正则表达式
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


# 4 CSS 

^3bf9c5

https://www.w3schools.com/css/
叠层样式表
![[Pasted image 20240723103640.png]]
用来美化HTML
CSS中键值之间是用冒号来连接的。多个属性用分号隔开

## 常见：
![[Pasted image 20240714114330.png]]
![[Pasted image 20240714114345.png]]

## style属性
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

## HTML实体
有一些特殊符号，如上面的&#169是版权符号


## 语义标签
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



## style标签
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

# 5 JavaScript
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

