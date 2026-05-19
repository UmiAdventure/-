把重复代码抽出来。
![[Pasted image 20251023111856.png]]
根据条件pointcut把join point从target object中抽出来，抽出来的代码叫advice，在编译时再把它weaving回去

## 定义pointcut
![[Pasted image 20251023112035.png]]
within：在指定包内调用才编代码

![[Pasted image 20251023112624.png]]


![[Pasted image 20251023112930.png]]