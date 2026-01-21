`Axios`，它是一个基于 `Promise` 的 HTTP 客户端，用于浏览器和 Node.js 环境，可用于发送 HTTP 请求。以下是关于 Axios 的详细介绍：

### 特点

- **支持浏览器和 Node.js**：既可以在浏览器端发送 XMLHttpRequests 请求，也能在 Node.js 端发送 http 请求。
- **支持 Promise API**：可以使用 `async/await` 或 `.then()`、`.catch()` 等方式处理请求结果，避免回调地狱。
- **拦截请求和响应**：在请求发送前或响应返回后对数据进行处理，例如添加请求头、统一处理错误等。
- **转换请求和响应数据**：可以对请求数据和响应数据进行格式化处理。
- **取消请求**：支持取消已经发送的请求。
- **自动转换 JSON 数据**：对于请求和响应中的 JSON 数据，Axios 会自动进行解析和序列化。

### 安装

#### 在浏览器中使用

可以通过 CDN 引入：

html

```
<script src="https://cdn.jsdelivr.net/npm/axios/dist/axios.min.js"></script>
```

#### 在 Node.js 项目中使用

使用 npm 或 yarn 进行安装：

bash

```
npm install axios
# 或者
yarn add axios
```

### 基本使用

#### 发送 GET 请求

javascript

```
// 浏览器环境示例
// <script src="https://cdn.jsdelivr.net/npm/axios/dist/axios.min.js"></script>
axios.get('https://jsonplaceholder.typicode.com/todos/1')
  .then(response => {
    console.log(response.data);
  })
  .catch(error => {
    console.error(error);
  });

// Node.js 环境示例
const axios = require('axios');
axios.get('https://jsonplaceholder.typicode.com/todos/1')
  .then(response => {
    console.log(response.data);
  })
  .catch(error => {
    console.error(error);
  });

// 使用 async/await 语法
async function fetchData() {
  try {
    const response = await axios.get('https://jsonplaceholder.typicode.com/todos/1');
    console.log(response.data);
  } catch (error) {
    console.error(error);
  }
}
fetchData();
```

#### 发送 POST 请求

javascript

```
axios.post('https://jsonplaceholder.typicode.com/posts', {
  title: 'foo',
  body: 'bar',
  userId: 1
})
  .then(response => {
    console.log(response.data);
  })
  .catch(error => {
    console.error(error);
  });
```

### 拦截器

可以使用拦截器在请求发送前或响应返回后进行一些操作，例如添加请求头、统一处理错误等。

javascript

```
// 添加请求拦截器
axios.interceptors.request.use(config => {
  // 在发送请求之前做些什么，比如添加请求头
  config.headers.Authorization = 'Bearer your_token';
  return config;
}, error => {
  // 对请求错误做些什么
  return Promise.reject(error);
});

// 添加响应拦截器
axios.interceptors.response.use(response => {
  // 对响应数据做点什么
  return response;
}, error => {
  // 对响应错误做点什么
  return Promise.reject(error);
});
```

### 取消请求

可以使用 `CancelToken` 来取消已经发送的请求。

javascript

```
const CancelToken = axios.CancelToken;
const source = CancelToken.source();

axios.get('https://jsonplaceholder.typicode.com/todos/1', {
  cancelToken: source.token
})
  .then(response => {
    console.log(response.data);
  })
  .catch(thrown => {
    if (axios.isCancel(thrown)) {
      console.log('Request canceled', thrown.message);
    } else {
      console.error(thrown);
    }
  });

// 取消请求
source.cancel('Operation canceled by the user.');
```