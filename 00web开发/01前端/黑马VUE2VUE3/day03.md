

## 二、Vue生命周期

思考：什么时候可以发送初始化渲染请求？（越早越好）什么时候可以开始操作dom？（至少dom得渲染出来）

Vue生命周期：就是一个Vue实例从创建 到 销毁 的整个过程。

生命周期四个阶段：① 创建 ② 挂载 ③ 更新 ④ 销毁

1.创建阶段：创建响应式数据

2.挂载阶段：渲染模板

3.更新阶段：修改数据，更新视图

4.销毁阶段：销毁Vue实例

![68206593781](assets/1682065937815.png)





## ==三、Vue生命周期钩子==

Vue生命周期过程中，会**自动运行一些函数**，被称为【**生命周期钩子**】→  让开发者可以在【**特定阶段**】运行**自己的代码**

==记住这个图↓==  create：准备数据；mount：渲染模板
==![68206604029](assets/1682066040295.png)==
![[Pasted image 20250212100909.png]]
```js
  <script>
    const app = new Vue({
      el: '#app',
      data: {
        count: 100,
        title: '计数器'
      },
      // 1. 创建阶段（准备数据）
      beforeCreate () {
        console.log('beforeCreate 响应式数据准备好之前', this.count)
      },
      created () {
        console.log('created 响应式数据准备好之后', this.count)
        // this.数据名 = 请求回来的数据
        // 可以开始发送初始化渲染的请求了
      },

      // 2. 挂载阶段（渲染模板）
      beforeMount () {
        console.log('beforeMount 模板渲染之前', document.querySelector('h3').innerHTML)
      },
      mounted () {
        console.log('mounted 模板渲染之后', document.querySelector('h3').innerHTML)
        // 可以开始操作dom了
      },

      // 3. 更新阶段(修改数据 → 更新视图)
      beforeUpdate () {
        console.log('beforeUpdate 数据修改了，视图还没更新', document.querySelector('span').innerHTML)
      },
      updated () {
        console.log('updated 数据修改了，视图已经更新', document.querySelector('span').innerHTML)
      },

      // 4. 卸载阶段
      beforeDestroy () {
        console.log('beforeDestroy, 卸载前')
        console.log('清除掉一些Vue以外的资源占用，定时器，延时器...')
      },
      destroyed () {
        console.log('destroyed，卸载后')
      }
    })
  </script>
```


卸载实例的指令：`app.$destroy`

要使用在钩子中的数据，把它写成this.name

## ==五、案例-小黑记账清单==

### 1.需求图示：

![68207197208](assets/1682071972085.png)

### 2.需求分析

1.基本渲染

2.添加功能

3.删除功能

4.饼图渲染

### 3.思路分析

1.基本渲染  

- 立刻发送请求获取数据 created
- 拿到数据，存到data的响应式数据中
- 结合数据，进行渲染 v-for
- 消费统计  —> 计算属性

2.添加功能

- 收集表单数据 v-model，使用指令修饰符处理数据
- 给添加按钮注册点击事件，对输入的内容做非空判断，发送请求
- 请求成功后，对文本框内容进行清空
- ==重新渲染列表==

3.删除功能

- 注册点击事件，获取当前行的id
- 根据id发送删除请求
- ==需要重新渲染==

4.饼图渲染

- echarts https://echarts.apache.org/handbook/zh/get-started/
- 初始化一个饼图 ==echarts.init(dom)==    ==mounted钩子中渲染==
- 根据数据试试更新饼图 ==echarts.setOptions({...})==
### 总结：
- 使用await，外层函数前需加async
- ==发送请求，都写个const res=，不管是get，post，delete...==
- 删除按键一般用`<a>


## 六、工程化开发和脚手架

### 1.开发Vue的两种方式

- 核心包传统开发模式：基于html / css / js 文件，直接引入核心包，开发 Vue。
- **工程化开发模式：基于构建工具（例如：webpack）的环境中开发Vue。**

![68209003907](assets/1682090039070.png)



工程化开发模式优点：

   提高编码效率，比如使用JS新语法、Less/Sass、Typescript等通过webpack都可以编译成浏览器识别的ES3/ES5/CSS等

工程化开发模式问题：

- webpack配置**不简单**
- **雷同**的基础配置
- 缺乏**统一的标准**

为了解决以上问题，所以我们需要一个工具，生成标准化的配置



### 2.脚手架Vue CLI

####   基本介绍：

   Vue CLI 是Vue官方提供的一个**全局命令工具**

   可以帮助我们**快速创建**一个开发Vue项目的**标准化基础架子**。【集成了webpack配置】

####    使用步骤：

1. 全局安装（只需安装一次即可） yarn global add @vue/cli 或者 npm i @vue/cli -g ==我用的npm==
2. 查看vue/cli版本： vue --version
3. 创建项目架子：==**vue create project-name**==(项目名不能使用中文)
4. 启动项目：**yarn serve** 或者 ==**npm run serve**==(命令不固定，不一定是server，==找package.json==)（运行之前确定当前路径）
![[Pasted image 20250212162311.png]]


## ==七、项目目录介绍和运行流程==

### 1.项目目录介绍

![68209214852](assets/1682092148521.png)


### 2.运行流程

![68209403287](assets/1682094032876.png)
main.js导入app.vue，基于app.vue创建结构渲染index.html
.$mount()相当于el：

## 八、组件化开发

​     

​     组件分类：普通组件、根组件。


![68216885237](assets/1682168852372.png)





## 九、根组件 App.vue

### 1.根组件介绍

==整个应用最上层的组件，包裹所有普通小组件==

![68216913168|400](assets/1682169131688.png)



### 2.组件是由三部分构成

- 语法高亮插件

![68216926426](assets/1682169264266.png)

- 三部分构成

  - template：结构 （==有且只能一个==根元素【vue3没有这个要求】）
  - script:   js逻辑 
  -  style： 样式 (可支持less，需要装包)
==输入vue可以快捷生成模板==


- ==让组件支持less==

  （1） style标签，lang="less" 开启less功能 

  （2） 装包: yarn add less less-loader -D 或者npm i less less-loader -D


## 十、普通组件的注册使用-局部注册
### 2.步骤：

8. 创建.vue文件（三个组成部分）
9. 在使用的组件内先导入再注册，最后使用


### 4.注意：

组件名规范 —> 大驼峰命名法， 如 HmHeader

### ==5.语法：==
```js
// 导入需要注册的组件
import 组件对象 from '.vue文件路径'
import HmHeader from './components/HmHeader'

export default {  // 局部注册
  components: {
   '组件名': 组件对象,
    HmHeader:HmHeaer,
    HmHeader
  }
}
```





## 十一、普通组件的注册使用-全局注册

### 2.步骤

10. 创建.vue组件（三个组成部分）
11. **main.js**中进行全局注册

### 3.使用方式

当成HTML标签直接使用

> <组件名></组件名>

### 4.注意

组件名规范 —> 大驼峰命名法， 如 HmHeader

### ==5.语法==

Vue.component('组件名', 组件对象)

例：

```js
// 导入需要全局注册的组件
import HmButton from './components/HmButton'
Vue.component('HmButton', HmButton)
```



## 十二、综合案例

### 1.小兔仙首页启动项目演示

### 2.小兔仙组件拆分示意图

![68226549162](assets/1682265491628.png)



### 3.开发思路

12. 分析页面，按模块拆分组件，搭架子  (局部或全局注册)

13. 根据设计图，编写组件 html 结构 css 样式 (已准备好)

14. 拆分封装通用小组件  (局部或全局注册)

   将来 → 通过 js 动态渲染，实现功能

