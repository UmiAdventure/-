
## next跳过空格，nextLine读整行
如果你==先读数字、再读整行字符串，必须手动吞换行==！
```
int n = sc.nextInt(); 
sc.nextLine(); // 吃掉上一个剩下的换行符 
String s = sc.nextLine();
```
字符没有读法

## 输出数组
`System.out.println(nums);`（会输出 `[1,2,3]`，带括号逗号，全错）
要遍历输出
```
for(int i = 0; i < nums.length; i++){
    if(i != 0) System.out.print(" ");
    System.out.print(nums[i]);
}
System.out.println(); // 最后统一换行
```
## 格式化输出
```
float a = in.nextFloat();
System.out.printf("%.3f", a);
```

前导零
```
int n = in.nextInt(); 
System.out.printf("%09d", n);
```