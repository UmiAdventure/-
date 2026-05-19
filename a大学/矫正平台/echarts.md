## dataZoom 区域缩放组件
问题：实时折线图显示从始至终的数据，导致x轴间距随数据变多而减小。
解决方法：设置最多显示数据，并添加dataZoom组件以实现左右拖动查看更早数据
官网：`https://echarts.apache.org/zh/option.html#dataZoom`
参考：`https://blog.csdn.net/youyudehan/article/details/134314012?spm=1001.2014.3001.5506
示例代码：
```js
const updateChart = () => {

    if (chartInstance) {

        const totalPoints = xAxis.value.length;

        const showLastPoints = 50;

        const startPercent = totalPoints > showLastPoints

            ? ((totalPoints - showLastPoints) / totalPoints) * 100

            : 0;

        const option = {

            title: { text: title.value },

            tooltip: { trigger: 'axis' },

            xAxis: {

                type: "category",

                data: xAxis.value,

                axisLabel: { rotate: 45, interval: 'auto' }

            },

            yAxis: { type: "value" },

            dataZoom: [

                {

                    type: 'slider',

                    start: startPercent,

                    end: 100,

                    height: 20,

                    bottom: 10

                },

                {

                    type: 'inside',

                    start: startPercent,

                    end: 100

                }

            ],

            series: [

                {

                    data: yAxis.value,

                    type: "line",

                    symbol: 'circle',     // 显示数据点

                    symbolSize: 6,        // 点的大小

                    label: {

                        show: true,       // 显示数值标签

                        position: 'top',  // 标签位置：top, bottom, left, right

                        color: '#333',    // 标签颜色

                        fontSize: 12,

                        formatter: '{c}'  // 显示数据值

                    },

                    smooth: smooth.value,

                    lineStyle: { width: 2 }

                },

            ],

        }

        chartInstance.setOption(option)

    }

}
```
效果如下
![[29f0576b049fcc51842c2743385e221d.png]]