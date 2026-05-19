

### ==码仓里有练习和案例代码==

$0在网页开发者模式检查选中的元素中代表this，控制台使用

vscode中输入`.header`得到`<div class="header"></div>`

## 常用标签

### 1. div

### 2. span

- **解释**：`<span>` 是==行内元素==，常用于对文本的一部分进行样式或行为上的处理，==不产生换行==效果。在 Vue 中，可用于对特定文本应用 Vue 指令。
- **示例**：


```vue
<template>
  <p>
    这是一段 <span :style="{ color: 'red' }">{{ highlightText }}</span> 文本。
  </p>
</template>

<script>
export default {
  data() {
    return {
      highlightText: '高亮'
    };
  }
};
</script>
```

### ==3.表单元素==

==基本的属性==
==value；type；name==

==autofocus==
autofocus 是 HTML 中的一个布尔属性，用于指定页面加载完成后自动聚焦到某个表单元素（如输入框、文本域或按钮）。这一特性常用于需要用户立即输入的场景（如搜索框、登录表单等）。
基础语法
```html
<!-- 文本输入框自动聚焦 -->
<input type="text" autofocus>

<!-- 多行文本域自动聚焦 -->
<textarea autofocus></textarea>
```
一些浏览器如safasi禁止autofocus


#### input

- **解释**：`<input>` 标签用于创建各种==表单输入元素==，如文本框、密码框、复选框等。在 Vue 中，常使用 `v-model` 指令实现双向数据绑定。
- ==它不需要反标签==

下面是各种表单的示例：
```html
文本
<input type="text" id="username" name="username" placeholder="请输入用户名">
<input type="password" id="password" name="password" placeholder="请输入密码">

单选
<input type="radio" id="male" name="gender" value="male"> 
<input type="radio" id="female" name="gender" value="female">

复选
<input type="checkbox" id="reading" name="hobbies" value="reading"> 
<label for="reading">阅读</label>
<input type="checkbox" id="swimming" name="hobbies" value="swimming"> 
<label for="swimming">游泳</label>

```

下面是vue中的使用示例，更多见码仓
```vue
<template>
  <div>
    <input v-model="inputValue" type="text" placeholder="请输入内容">
    <p>你输入的内容是: {{ inputValue }}</p>
  </div>
</template>

<script>
export default {
  data() {
    return {
      inputValue: ''
    };
  }
};
</script>
```

#### form 标签

`<form>` 标签用于创建 HTML 表单，用于用户输入数据。表单中的数据可以通过 HTTP 请求提交到服务器。

html

```html
<form action="submit.php" method="post">
    <!-- 表单元素将放在这里 -->
    <input type="submit" value="提交表单">
</form>
```

- `action` 属性指定表单数据提交的 URL。
- `method` 属性指定表单数据提交的方式，常见的有 `get` 和 `post`


####  textarea 标签

`<textarea>` 标签用于创建多行文本输入框。


```html
<form>
    <label for="message">留言:</label>
    <textarea id="message" name="message" rows="4" cols="50" placeholder="请输入留言内容"></textarea>
    <input type="submit" value="提交">
</form>
```
- `rows` 属性指定文本框的行数。
- `cols` 属性指定文本框的列数。

#### 下拉表单
`<select>` 标签用于创建下拉列表，`<option>` 标签用于定义下拉列表中的选项。

```html
<form>
    <label for="country">选择国家:</label>
    <select id="country" name="country">
        <option value="china">中国</option>
        <option value="usa">美国</option>
        <option value="uk">英国</option>
    </select>
    <input type="submit" value="提交">
</form>
```

- `value` 属性指定选项提交时的值。
### 4. button

### ==5. ul>和 li==

- **解释**：`<ul>` 是无序列表标签，`<li>` 是列表项标签，它们通常一起使用来创建列表。
- `<li>`（List Item）：表示列表中的一个项目，==必须作为 `<ul> `或 `<ol> `的直接子元素==。
- 在 Vue 中，可使用 `v-for` 指令动态渲染列表。
- **示例**：

```vue
<template>
  <div>
    <ul>
      <li v-for="(item, index) in items" :key="index">
        {{ item }}
      </li>
    </ul>
  </div>
</template>

<script>
export default {
  data() {
    return {
      items: ['苹果', '香蕉', '橙子']
    };
  }
};
</script>
```


### 6. img

```
<img src="图像文件的路径" alt="图像的替代文本">
```

### 7. a

- **解释**：`<a>` 标签用于创建超链接，在 Vue 中可通过 `:href` 动态绑定链接地址，也可使用 `@click` 阻止默认跳转行为实现自定义逻辑。
- **示例**：


```vue
<template>
  <div>
    <a :href="linkUrl" target="_blank">点击访问链接</a>
    <a @click.prevent="customClick">自定义点击事件</a>
  </div>
</template>

<script>
export default {
  data() {
    return {
      linkUrl: 'https://www.example.com'
    };
  },
  methods: {
    customClick() {
      console.log('执行自定义点击逻辑');
    }
  }
};
</script>
```

### 8. br
换行

### 9.label

`<label>` 标签是一个非常实用的元素，主要用于为表单元素（如 `<input>、<select>、<textarea>` 等）添加描述性文本

### 10.strong
加粗显示

### 11.表格
- `<tr>` 是 “table row” 的缩写，用于定义 HTML 表格中的一行
- `<th>` 是 “table header” 的缩写，用于定义表格的表头单元格。表头单元格通常用于标识表格中某一列或某一行的数据内容，其文本默认会加粗显示。
- `<thead>` 标签用于对表格的表头内容进行分组。它通常包含一个或多个 `<tr>` 元素，这些 `<tr>` 元素中的单元格一般使用 `<th>` 标签定义。使用 `<thead>` 标签可以让表格结构更加清晰，同时在 CSS 样式设置和 JavaScript 操作时也更方便
- `<tbody>` 标签用于对表格的主体数据进行分组。它包含表格中除表头和表尾（如果有 `<tfoot>` 标签）之外的所有行。

```js
<table border="1">
    <thead>
        <tr>
            <th>产品名称</th>
            <th>价格</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <td>手机</td>
            <td>3000 元</td>
        </tr>
        <tr>
            <td>电脑</td>
            <td>5000 元</td>
        </tr>
    </tbody>
</table>

```
![[Pasted image 20250625103346.png]]












`unshift`在开头添加元素

`trim`去除字符串两段空格，返回新的字符串