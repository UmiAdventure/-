应用：AI客服，政策查询，AI搜索
元素：知识库、检索、回答

## 流程
![[Pasted image 20260317200003.png]]

### 准备知识库
- 收集知识
- 切分文档
	![[Pasted image 20260317200256.png]]
- 转成文本向量——词嵌入
	- 如何选择合适的向量模型
	https://huggingface.co/spaces/mteb/leaderboard
	![[Pasted image 20260317200720.png]]
- 向量存储——向量数据库
	- 主要作用:嵌入文本【可以直接知识块存入数据库】，存储向量，相似度分析
	- 常见数据库:Chromadb、FAISS等

### 检索
- 基于文本相似度的检索
- 基于关键字检索
	- 先构建关键字和对应文档的映射表
	- ![[Pasted image 20260317201325.png]]

### 生成
- 提示词构造
![[Pasted image 20260317201648.png]]


## 优化
### 检索优化

检索时用小文本块；生成时用大文本块
#### 摘要检索
![[Pasted image 20260317202129.png]]
准备的时候用llm把大知识块生成摘要

#### 子问题检索
![[Pasted image 20260317202306.png]]

#### 句子窗口检索
![[Pasted image 20260317202352.png]]


#### 多路召回
怎么整合不同检索方式得到的结果
![[Pasted image 20260317202625.png]]

#### rerank
![[Pasted image 20260317202700.png]]


### 生成优化
检索出了很多文档，怎么组织在一起

#### refine
葫芦娃救爷爷
![[Pasted image 20260317202928.png]]

#### 多文档场景的refine
![[Pasted image 20260317203025.png]]
分到同一个包，可以用聚类or相似性分组

#### tree-summarize
![[Pasted image 20260317203206.png]]



### 改写提问
![[Pasted image 20260317203325.png]]


#### 利用元数据
![[Pasted image 20260317203440.png]]

## 
![[Pasted image 20260317203710.png]]
![[Pasted image 20260317203808.png]]
![[Pasted image 20260317203846.png]]