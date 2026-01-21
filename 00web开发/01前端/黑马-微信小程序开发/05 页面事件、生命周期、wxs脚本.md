# 页面事件
## 1 下拉刷新
[[03 配置和网络数据请求#^1075e0]]

## 2 上拉触底

要做的事情：
1.设置loading图标
2.触底时更新关键数据，并调用网络数据请求函数
3.节流处理和数据加载完毕处理

直接看案例
```html
<view wx:for="{{colorList}}" wx:key="index" style="background-color: rgba({{item}});" class='box'>{{index}}-{{item}}</view>

```

```js
  data: {

    colorList:[],

    isLoading:false

  },
  
  getColor(){

    this.setData({

      isLoading:true

    })

    wx.showLoading({

      title: 'loading...',

    })

    wx.request({

      url: 'https://applet-base-api-t.itheima.net/api/color',

      method:'GET',

      success:({data:res})=>{

        console.log(res)

        this.setData({

          colorList:[...this.data.colorList, ...res.data]   /*拼接数组*/

        })

      },

      complete:()=>{

        wx.hideLoading()

        this.setData({

          isLoading:false

        })

      }

    })

  },

  onLoad(options) {

    this.getColor()

  },
```

# 生命周期
https://developers.weixin.qq.com/miniprogram/dev/reference/api/Page.html

# wxs
过滤器
JavaScript