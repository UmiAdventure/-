# 1. 方法
## 00 library
- 字符串方法 https://www.w3schools.com/js/js_string_methods.asp
- number方法 https://www.w3schools.com/js/js_number_methods.asp
- 数组方法 https://www.w3schools.com/js/js_array_methods.asp

## document.querySelector() 
是 JavaScript 中一个非常实用的方法，它属于 Document 对象和 Element 对象的 API，主要用于在文档中==查询匹配指定 CSS 选择器的第一个元素==。下面从基本语法、使用示例、注意事项等方面详细介绍。
基本语法
`const element = document.querySelector(selectors);`
参数：
selectors：一个字符串，表示有效的 CSS 选择器，例如元素选择器（如 'div'）、类选择器（如 '.my-class'）、ID 选择器（如 '#my-id'），也可以是组合的复杂选择器（如 'div.my-class'）。
返回值：
如果找到匹配的元素，则==返回文档中第一个匹配指定选择器的 Element 对象==。
如果没有找到匹配的元素，则返回 null。
使用示例
1. ==使用 ID 选择器==
```html
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
</head>

<body>
    <div id="myDiv">这是一个带有 ID 的 div 元素</div>
    <script>
        // 使用 ID 选择器查找元素
        const divElement = document.querySelector('#myDiv');
        if (divElement) {
            console.log(divElement.textContent);
        }
    </script>
</body>

</html>
```
在上述代码中，document.querySelector('#myDiv') 通过 ID 选择器 #myDiv 找到了对应的 div 元素，并将其存储在 divElement 变量中，最后打印出该元素的文本内容。

2. 按类名选择
```javascript
const firstItem = document.querySelector('.item'); // 对应 <div class="item">
```
2. 按标签名选择
```javascript
const firstParagraph = document.querySelector('p'); // 对应第一个 <p> 标签
```
2. 组合选择器
```javascript
// 选择 class 为 "container" 下的第一个 <button>
const btn = document.querySelector('.container button');

// 选择同时有 class "active" 和 "highlight" 的元素
const activeEl = document.querySelector('.active.highlight');
```


5. 属性选择器
```javascript
// 选择 name 属性为 "email" 的输入框
const emailInput = document.querySelector('input[name="email"]');

// 选择 data-id="123" 的元素
const dataEl = document.querySelector('[data-id="123"]');
```


## every



## filter
`filter`用法
```JavaScript
const evenNumbers = numbers.filter(function(number) {  
  return number % 2 === 0;  
});
```
或
```JavaScript
const evenNumbers = numbers.filter(number => number % 2 === 0);
```

```js
del(id){
	this.list = this.list.filter(item=>item.id !== id)
}
```


## find
find() 是数组的一个方法，用于查找数组中满足特定条件的第一个元素，并返回该元素。如果没有找到符合条件的元素，则返回 undefined。以下是关于 find() 方法的详细介绍：
语法
收起
javascript
arr.find(callback(element[, index[, array]])[, thisArg])
参数
callback：一个用于测试数组每个元素的函数，它可以接收以下三个参数：
element：当前正在处理的数组元素。
index（可选）：当前元素在数组中的索引。
array（可选）：调用 find() 方法的数组本身。
thisArg（可选）：执行 callback 函数时使用的 this 值。
返回值
返回数组中第一个满足 callback 函数条件的元素，如果没有元素满足条件，则返回 undefined。


## forEach

## join
把数组中的所有元素转换为一个字符串。元素之间会通过指定的分隔符进行连接。

```js
const fruits = ['Apple', 'Banana', 'Orange'];
// 使用默认分隔符
const result1 = fruits.join(); 
console.log(result1); // 输出: "Apple,Banana,Orange"

// 指定分隔符
const result2 = fruits.join(' - '); 
console.log(result2); // 输出: "Apple - Banana - Orange"
```

## reduce
```js
arr.reduce(callback(accumulator, currentValue[, index[, array]])[, initialValue])
```

- **`callback`**：一个用于处理数组中每个元素的==回调函数==，该回调函数接受以下参数：
    
    - **`accumulator`**：==累加器==，用于累积回调函数的返回值。它是上一次调用回调函数时返回的结果，或者是初始值（如果提供了初始值）。
    - **`currentValue`**：当前正在处理的==数组元素==。
    - **`index`（可选）**：当前正在处理的数组元素的索引。
    - **`array`（可选）**：调用 `reduce` 方法的数组。
    ==注意先是sum后是item==
- **`initialValue`（可选）**：作为第一次调用回调函数时的第一个参数的值。如果没有提供初始值，则将使用数组的第一个元素作为初始值，并且回调函数将从数组的第二个元素开始执行。

示例：
```js
let total = this.list.reduce((sum,item) => sum+item.num,0)
```


## slice
提取部分元素或字符

```js
str.slice([beginIndex[, endIndex]])
```

```js
// 示例字符串
const str = 'Hello, World!';

// 从索引 7 开始提取到字符串末尾
const slice4 = str.slice(7);
console.log(slice4); // 输出: 'World!'

// 从索引 0 开始提取到索引 5（不包括索引 5 的字符）
const slice5 = str.slice(0, 5);
console.log(slice5); // 输出: 'Hello'

// 使用负数索引
const slice6 = str.slice(-6, -1);
console.log(slice6); // 输出: 'World'

```


## setTimeout

`let timeoutId = setTimeout(callback, delay, [param1, param2, ...]);`
参数
callback：这是一个必需的参数，它是在延迟时间结束后要执行的函数。可以是一个匿名函数，也可以是已经定义好的具名函数。
delay：同样是必需参数，指定延迟的时间，单位是毫秒（1 秒 = 1000 毫秒）。如果省略该参数，默认值为 0，表示尽快执行（但不是立即执行，而是将任务放入任务队列等待当前同步代码执行完）。
param1, param2, ...：可选参数，这些参数会作为参数传递给 callback 函数。
返回值
setTimeout 函数会返回一个唯一的定时器标识符（timeoutId），它是一个非零的整数。这个标识符可以用于后续取消该定时器，通过调用 clearTimeout(timeoutId) 方法。


## toFixed
`toFixed()` 方法，它是 JavaScript 中 `Number` 对象的一个方法，主要用于将数字转换为指定小数位数的字符串表示形式，并且会进行四舍五入

```
num.toFixed(digits)
```
num可以是求值表达式：
```
(this.fullScore/this.list.length).toFixed(1)
```

## unshift
unshift() 是数组对象的一个方法，用于在数组的开头添加一个或多个元素，并==返回新的数组长度==。
==不可以写成list=list.unshift的样子==
语法
```javascript
arr.unshift(element1[, ...[, elementN]])
```
参数：element1, ..., elementN 表示要添加到数组开头的一个或多个元素。
返回值：调用 unshift() 方法后数组的新长度。

```js
this.list.unshift({

              id: +new Date(),

              subject:this.subject,

              score: this.score

            })
```
这里赋值，subject==不需要引号==


# 2. 箭头函数

==箭头函数的作用域继承它的父级==
#### 基本语法

```js
// 无参数的箭头函数
const func1 = () => console.log('无参数的箭头函数');

// 单个参数的箭头函数
const func2 = param => param * 2;

// 多个参数的箭头函数
const func3 = (param1, param2) => param1 + param2;

// 函数体包含多条语句
const func4 = (a, b) => {
    const sum = a + b;
    return sum * 2;//注意这里需要return
};
```


当箭头函数的函数体是一个简单的表达式（如 `sum + item.price`），并且==没有使用花括号== `{}` 包裹时，箭头函数会==隐式返回该表达式的值==。
如果给箭头函数的函数体加上花括号 `{}`，那么就需要使用 `return` 语句显式地返回结果，因为==花括号表示函数体包含多条语句（即使实际上只有一条），不会隐式返回。==
```js
const totalPrice = this.list.reduce((sum,item)=>sum+item.price,0)

const totalPrice = list.reduce((sum, item) => {
	return sum + item.price; 
}, 0);
```

如果返回值是==对象，需要在{ }外加（）==用以区别



# 3 ==localStorage== 
`localStorage` 是 HTML5 新增的一个会话存储对象，它允许网页在浏览器中存储键值对形式的数据，且数据不会过期，除非手动删除

==只能存储字符串类型的数据==。因此，在存储其他类型的数据（如对象、数组、布尔值、数字等）时，需要==先将其转换为字符串（转json）==。读取数据时，再将字符串转换回原始的数据类型。
### setItem
基本语法
```js
localStorage.setItem(key, value);
```
参数说明
key：必需，为一个字符串类型的值，它是用于标识存储的数据项的==键==。后续可以通过这个键来获取或删除对应的数据。
value：必需，同样是字符串类型的值，代表要存储在 localStorage 里的==数据==。如果要存储其他类型的数据（如对象、数组、数字等），需要先将其转换为字符串。

```js
// 存储字符串
localStorage.setItem('username', 'Alice');
// 存储对象（需先转换为 JSON 字符串）
const user = { name: 'Bob', age: 25 };
localStorage.setItem('userInfo', JSON.stringify(user));
```
### getItem

```js
// 获取字符串
const username = localStorage.getItem('username');
console.log(username); 
// 获取对象（获取后需将 JSON 字符串转换回对象）
const userInfoString = localStorage.getItem('userInfo');
const userInfo = JSON.parse(userInfoString);
console.log(userInfo); 
```
上面获取对象并转回原类型的可以合在一起：
```js
const unserInfo = JSON.parse(localStorage.getItem('userInfo'))
```

还有其它方法，请自己查

### 使用场景
缓存数据：对于一些不经常变化的数据，如用户的偏好设置、主题选择等，可以存储在 localStorage 中，避免每次页面加载时都从服务器获取数据，从而提高页面加载速度。
离线应用：在一些离线 Web 应用中，可以使用 localStorage 存储必要的数据，使用户在没有网络连接的情况下也能访问部分功能。
记录用户状态：例如记录用户是否已经登录、是否已经阅读过某些提示信息等，以便在页面刷新或重新打开时恢复用户的状态。