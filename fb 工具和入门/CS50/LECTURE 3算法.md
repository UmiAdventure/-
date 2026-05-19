

## 2.1时间复杂度
==大O表示法(big O notation)==：某算法最多大约使用的步骤数
- O(n^2)
- O(n log n)
- O(n)
- O(log n)
- O(1)某个常数

==Ω（omega）==：表示某算法最少大约使用的步骤数

==θ==：若某算法的O和Ω一样，则可以表示为θ

## 2.2搜索
- 线性搜索
	- O(n)
#tips  `利用return 0
```
#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // An array of integers
    int numbers[] = {20, 500, 10, 5, 100, 1, 50};

    // Search for number
    int n = get_int("Number: ");
    for (int i = 0; i < 7; i++)
    {
        if (numbers[i] == n)
        {
            printf("Found\n");
            return 0;
        }
    }
    printf("Not found\n");
    return 1;
}
```
- 二分搜索（分而治之）
	- O(log n)
	- 第一步：排序
	- 伪代码：![[Pasted image 20240625102941.png|600]]

## 2.3排序
见[[04 可能是算法]]
