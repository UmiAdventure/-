
## 1 数据绑定——mustache/插值表达式
{{ }}
总之就是把名称解析为数据
```
<view>{{msg}}</view>

<image src="{{imgsrc}}"></image>

<view>{{age>=18?'go on':'not yet'}}</view>

<view>{{age*2}}</view>
```

## 2 事件绑定
把用户在渲染层的行为反映到逻辑层

### 2.1 事件的属性
target：是哪个盒子被动了
currentTarget：是哪个盒子触发了
detail

P.S.以上三个属性都是对象！比如target在传参的时候会用到

### 2.2 bindtap
类似click

#### bindtap="事件处理函数"

函数（方法）定义在js里，传入一个形参==e/event-->事件参数对象==
```
btnTapHandler(e){
	
}
```

#### 给data重新赋值——this.setData方法
```
this.setData({
	a:x  //进行赋值操作
})
```

	示例代码：
```
	add3(){

    console.log('here'),

    this.setData({

      cnt:this.data.cnt + 3

    })

  },
```

#### ==事件传参==
wxml传入：data-参数名="{{x}}"
js获取：event.target.dataset.参数名（方法的形参还是e/event，不过==event是一个对象==）
```html
<button type="primary" bind:tap="add" data-n="{{3}}">hi</button>
```

```js
  add(e){

    console.log('here'),

    this.setData({

      cnt:this.data.cnt + e.target.dataset.n

    })

  },
```

### 2.3 bindinput
获取输入
#### `<input bindinput="事件处理函数">`
注意标签是input

#### 输入和data同步
用value属性绑定该文本框和某个data
用事件处理函数实现同步
可选：用wxss美化文本框

```js
  data: {

    msg:'请输入...'

  },
  inputHandler(e){

    this.setData({

      msg:e.detail.value

    })

  },  
```

wxml：
```html
<input value="{{msg}}" bindinput="inputHandler"></input>
```


## 3 条件渲染
### 3.1 wx:if
```
<view wx:if="{{a > 0}}">a > 0</view>

<view wx:elif="{{a == 0}}">a = 0</view>

<view wx:else> {{a}}  </view>
```

### 3.2结合block
```
<block wx:if="{{a}}">

  <view>Hello</view>

  <view>World</view>

</block>
```
block的特殊之处在于，它不是组件，不会做任何渲染
如果用view则会有一个盒子

### 3.3hidden
```
<view hidden="{{a}}">a=0</view>
```
hidden是切换display，而不是移除

## 4列表渲染 wx:for
### 默认索引是index，当前项是item
也可用wx:for-index="",wx:for-item=""来指定

### wx:key=""

```
<view wx:for="{{list}}" wx:key="id">{{item.name}}</view>
```

```
	list:[

      {id:1,name:'apple'},

      {id:2,name:'banana'},

      {id:3,name:'watermelon'}

    ]
```


```
<view class="icons" wx:for="{{categoriesList}}" wx:key="id">

  <image src="{{item.icon}}"></image>

  <text>{{item.name}}</text>

</view>
```