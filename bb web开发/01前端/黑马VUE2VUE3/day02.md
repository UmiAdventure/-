


## 二、指令修饰符

### 1.什么是指令修饰符？

​	所谓指令修饰符就是通过“.”指明一些指令**后缀** 不同的**后缀**封装了不同的处理操作  —> 简化代码

### 2.按键修饰符

-  `@keyup.enter`  ==—>当点击enter键的时候才触发==
原理：
相当于事件函数加个条件判断
```js
if(e.key === 'enter'){

}
```
代码演示：

```js
  <div id="app">
    <h3>@keyup.enter  →  监听键盘回车事件</h3>
    <input v-model="username" type="text">
  </div>
  <script src="https://cdn.jsdelivr.net/npm/vue@2/dist/vue.js"></script>
  <script>
    const app = new Vue({
      el: '#app',
      data: {
        username: ''
      },
      methods: {
        
      }
    })
  </script>
```

### 3.v-model修饰符

- ==v-model.trim  —>去除首位空格==
- ==v-model.number —>转数字==

```js
姓名：<input v-model.trim="username" type="text"><br>
年纪：<input v-model.number="age" type="text"><br>
```

### 4.事件修饰符

- ==@事件名.stop —> 阻止冒泡==
- ==@事件名.prevent  —>阻止默认行为==
- ==@事件名.stop.prevent —>可以连用 即阻止事件冒泡也阻止默认行为==

```js
 <style>
    .father {
      width: 200px;
      height: 200px;
      background-color: pink;
      margin-top: 20px;
    }
    .son {
      width: 100px;
      height: 100px;
      background-color: skyblue;
    }
  </style>

 <div id="app">
    <h3>v-model修饰符 .trim .number</h3>
    姓名：<input v-model="username" type="text"><br>
    年纪：<input v-model="age" type="text"><br>

    
    <h3>@事件名.stop     →  阻止冒泡</h3>
    <div @click="fatherFn" class="father">
      <div @click="sonFn" class="son">儿子</div>
    </div>

    <h3>@事件名.prevent  →  阻止默认行为</h3>
    <a @click href="http://www.baidu.com">阻止默认行为</a>
  </div>

  <script src="https://cdn.jsdelivr.net/npm/vue@2/dist/vue.js"></script>
  <script>
    const app = new Vue({
      el: '#app',
      data: {
        username: '',
        age: '',
      },
      methods: {
        fatherFn () {
          alert('老父亲被点击了')
        },
        sonFn (e) {
          // e.stopPropagation()
          alert('儿子被点击了')
        }
      }
    })
  </script>
```



## ==三、v-bind对样式控制的增强-操作class==

为了方便开发者进行样式控制， Vue 扩展了 v-bind 的语法，可以==针对 **class 类名** 和 **style 行内样式** 进行控制== 。

### 1.语法：

```html
<div> :class = "对象/数组">这是一个div</div>
```



### 2.对象语法

当class动态绑定的是**对象**时，**键就是类名，值就是布尔值**，如果值是**true**，就有这个类，否则没有这个类

```html
<div class="box" :class="{ 类名1: 布尔值, 类名2: 布尔值 }"></div>
```

​ 适用场景：一个类名，来回切换
==类名记得加引号！==
==类名是自己创建的css==
==布尔值如果是表达式，不需要加引号==

例：
```html
<div v-for="(item,index) in fruitList" :key="item.id" :class="{'tr active':item.isChecked,'tr':!item.isChecked}" >
```

### 3.数组语法

当class动态绑定的是**数组**时 → 数组中所有的类，都会添加到盒子上，本质就是一个 class 列表

```html
<div class="box" :class="[ 类名1, 类名2, 类名3 ]"></div>
```

   使用场景:批量添加或删除类




## 五、v-bind对有样式控制的增强-操作style

### 1.语法


```html
<div class="box" :style="{ CSS属性名1: CSS属性值, CSS属性名2: CSS属性值 }"></div>
```
带-的css属性名会报错（js不支持），修改方法：1.加单引号；2.改成驼峰表示
便于控制单个盒子


### 3.进度条案例


## 六、v-model在其他表单元素的使用

### 1.讲解内容：

常见的表单元素都可以用 v-model 绑定关联  →  快速 **获取** 或 **设置** 表单元素的值

它会==根据  **控件类型** 自动选取  **正确的方法** 来更新元素==

```js
输入框  input:text   ——> value
文本域  textarea	 ——> value
复选框  input:checkbox  ——> checked
单选框  input:radio   ——> checked
下拉菜单 select    ——> value
...
```
如
`v-model` 绑定到 `checked` 属性，通过 `value` 指定选项值。

```html
<input type="radio" value="male" v-model="gender">
<input type="radio" value="female" v-model="gender">
<!-- 选中男时，gender 为 'male' -->
```

## 七、computed计算属性（见码仓）

### 1.概念

基于**现有的数据**，计算出来的**新属性**。 ==**依赖**的数据变化，**自动**重新计算。==

### 2.语法

1. 声明在 **computed 配置项**中，一个计算属性对应一个函数
2. 使用起来和普通属性一样使用  {{ 计算属性名}}  

### 3.注意

1. computed配置项和data配置项是**同级**的
2. computed中的计算属性**虽然是==函数的写法**，但他**依然是个属性（函数返回的）。可以被赋值和修改，可以用于函数和方法**==
3. computed中的计算属性**不能**和data中的属性**同名**
4. 使用computed中的计算属性和使用data中的属性是一样的用法
5. computed中计算属性内部的**this**依然**指向的是Vue实例**

   ==计算属性会对计算出来的结果缓存，再次使用直接读取缓存，（除非依赖项变化，否则不再执行）==


### 4.reduce方法

```js
arr.reduce(callback(accumulator, currentValue[, index[, array]])[, initialValue])
```

- **`callback`**：一个用于处理数组中每个元素的回调函数，该回调函数接受以下参数：
    
    - **`accumulator`**：累加器，用于累积回调函数的返回值。它是上一次调用回调函数时返回的结果，或者是初始值（如果提供了初始值）。
    - **`currentValue`**：当前正在处理的数组元素。
    - **`index`（可选）**：当前正在处理的数组元素的索引。
    - **`array`（可选）**：调用 `reduce` 方法的数组。
    
- **`initialValue`（可选）**：作为第一次调用回调函数时的第一个参数的值。如果没有提供初始值，则将使用数组的第一个元素作为初始值，并且回调函数将从数组的第二个元素开始执行。

示例：
```js
let total = this.list.reduce((sum,item) => sum+item.num,0)
```





## 九、计算属性的完整写法（可修改

**既然计算属性也是属性，能访问，应该也能修改了？**

1. ==计算属性默认的简写，只能读取访问，不能 "修改"==
==简写：写成方法；完整：写成对象==
1. 如果要 "修改"  → 需要写计算属性的完整写法
2. 
完整写法代码演示

```js
computed: {
	name:{
		get(){
			return
		},
		set(){
		}
	}
}
```




## 十一、watch侦听器（监视器）

### 1.作用：

​	**监视数据变化**，执行一些业务逻辑或异步操作

### 2.语法：

3. watch同样声明在跟data同级的配置项中

4. 简单写法： 简单类型数据直接监视

5. 完整写法：添加额外配置项

   ```js
   data: { 
     words: '苹果',
     obj: {
       words: '苹果'
     }
   },

   watch: {
     // 该方法会在数据变化时，触发执行
     数据属性名 (newValue, oldValue) {
       一些业务逻辑 或 异步操作。 
     },
     '对象.属性名' (newValue, oldValue) {//对象名不能有.要加引号
       一些业务逻辑 或 异步操作。 
     }
   }
   ```

## ==十二、翻译案例-代码实现==

```js
  <script>
      // 接口地址：https://applet-base-api-t.itheima.net/api/translate
      // 请求方式：get
      // 请求参数：
      // （1）words：需要被翻译的文本（必传）
      // （2）lang： 需要被翻译成的语言（可选）默认值-意大利
      // -----------------------------------------------
      
      const app = new Vue({
        el: '#app',
        data: {
           //words: ''
           obj: {
            words: ''
          },
          result: '', // 翻译结果
          // timer: null // 延时器id
        },
        // 具体讲解：(1) watch语法 (2) 具体业务实现
        watch: {
          // 该方法会在数据变化时调用执行
          // newValue新值, oldValue老值（一般不用）
          // words (newValue) {
          //   console.log('变化了', newValue)
          // }

          'obj.words' (newValue) {
            // console.log('变化了', newValue)
            // 防抖: 延迟执行 → 干啥事先等一等，延迟一会，一段时间内没有再次触发，才执行
            clearTimeout(this.timer)
            this.timer = setTimeout(async () => {
              const res = await axios({
                url: 'https://applet-base-api-t.itheima.net/api/translate',
                params: {
                  words: newValue
                }
              })
              this.result = res.data.data
              console.log(res.data.data)
            }, 300)
          }
        }
      })
    </script>
```

- clearTimeout在每次变化之前都把计时清零
- setTimeout [[js#setTimeout]]
- await 关键字实现异步操作的同步化。暂停 async 函数的执行，直到 Promise 对象被解决（resolved）或被拒绝（rejected），然后返回 Promise 的解决值。在这段代码里，await 会等待 axios 发起的请求完成，拿到响应结果后再继续执行后续代码。（先网络请求后赋值
- async 关键字：置于函数声明之前，表明这是一个异步函数。异步函数总是返回一个 Promise 对象，如果函数内部没有显式返回 Promise，JavaScript 会自动将返回值包装成 Promise

## 十三、watch侦听器

### 1.语法

完整写法 —>添加额外的配置项

6. deep:true 对复杂类型进行深度监听（如一个对象的多个属性
7. immdiate:true ==初始化后立刻执行一次==

```js
data: {
  obj: {
    words: '苹果',
    lang: 'italy'
  },
},

watch: {// watch 完整写法
  对象: {
    deep: true, // 深度监视
    immdiate:true,//立即执行handler函数
    handler (newValue) {
      console.log(newValue)
    }
  }
}

```

### 2.需求

![68205051572](assets/1682050515722.png)



- 当文本框输入的时候 右侧翻译内容要时时变化
- 当下拉框中的语言发生变化的时候 右侧翻译的内容依然要时时变化
- 如果文本框中有默认值的话要立即翻译

### 3.代码实现

```js
 <script> 
      const app = new Vue({
        el: '#app',
        data: {
          obj: {
            words: '小黑',
            lang: 'italy'
          },
          result: '', // 翻译结果
        },
        watch: {
          obj: {
            deep: true, // 深度监视
            immediate: true, // 立刻执行，一进入页面handler就立刻执行一次
            handler (newValue) {
              clearTimeout(this.timer)
              this.timer = setTimeout(async () => {
                const res = await axios({
                  url: 'https://applet-base-api-t.itheima.net/api/translate',
                  params: newValue
                })
                this.result = res.data.data
                console.log(res.data.data)
              }, 300)
            }
          } 
        }
      })
    </script>
```

### ==4.总结==

watch侦听器的写法有几种？

1.简单写法

```js
watch: {
  数据属性名 (newValue, oldValue) {
    一些业务逻辑 或 异步操作。 
  },
  '对象.属性名' (newValue, oldValue) {
    一些业务逻辑 或 异步操作。 
  }
}
```

2.完整写法

```js
watch: {// watch 完整写法
  数据属性名: {
    deep: true, // 深度监视(针对复杂类型)
    immediate: true, // 是否立刻执行一次handler
    handler (newValue) {
      console.log(newValue)
    }
  }
}
```



## ==十四、综合案例-购物车案例==



![68205100897](assets/1682051008978.png)



需求说明：

8. 渲染功能
9. 删除功能
10. 修改个数
11. ==全选反选——用computed==
12. ==统计 选中的 总价 和 总数量 ——reduce==
13. ==持久化到本地：缓存到后端或者本地——watch（涉及到前后端通信==



实现思路：

1.基本渲染：  v-for遍历、:class动态绑定样式

2.删除功能 ： v-on 绑定事件，获取当前行的id

3.修改个数 ： v-on绑定事件，获取当前行的id，进行筛选出对应的项然后增加或减少

4.全选反选 

14. 必须所有的小选框都选中，全选按钮才选中 → every
15. 如果全选按钮选中，则所有小选框都选中
16. 如果全选取消，则所有小选框都取消选中

声明计算属性，判断数组中的每一个checked属性的值，看是否需要全部选

5.统计 选中的 总价 和 总数量 ：通过计算属性来计算**选中的**总价和总数量

6.持久化到本地： 在数据变化时都要更新下本地存储 watch


==出现的问题==
methods中方法需要的参数在html中没有传入








