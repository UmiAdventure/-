https://stonecoding.net/system/nginx/nginx.html

静态文件访问和请求转发
## 介绍
Nginx 是一个高性能的 ==HTTP== 和==反向代理== Web 服务器。
目的：处理服务器并发问题
经常用于：
- ==反向代理==，将客户端的 HTTP 请求转发到后端服务器进行处理（用户请求-nginx-服务器
正向：代理客户端；反向：代理服务端，对客户端是透明的
- ==负载均衡==，将客户端的请求分配到多个后端服务器上进行处理，轮询、加权重
- Web 服务器，处理静态文件

## 安装方法
1. 包管理器
apt,yum...，需要访问外网
2. 编译安装
自己上传安装包，可以自定义一些配置
3. docker

测试是否启动nginx，访问localhost80端口，若启动会看到欢迎页

![[Nginx笔记.pdf]]
## 命令
`nginx -V`
`nginx -s reload

## 配置
nginx.conf
结构
![[Pasted image 20251110174126.png|300]]
events块：服务器和客户端网络连接的配置
server块相当于一个虚拟主机
代理：proxy_pass
负载均衡配置：upstream
示例：`https://www.cnblogs.com/bluestorm/p/4574688.html`
```
`user www www;`

`worker_processes 2;`

`error_log logs``/error``.log;`

`#error_log logs/error.log notice;`

`#error_log logs/error.log info;`

`pid logs``/nginx``.pid;`

`events {`

`use epoll;`

`worker_connections 2048;`

`}`

`http {`

`include mime.types;`

`default_type application``/octet-stream``;`

`#log_format main '$remote_addr - $remote_user [$time_local] "$request" '`

`# '$status $body_bytes_sent "$http_referer" '`

`# '"$http_user_agent" "$http_x_forwarded_for"';`

`#access_log logs/access.log main;`

`sendfile on;`

`# tcp_nopush on;`

`keepalive_timeout 65;`

`# gzip压缩功能设置`

`gzip` `on;`

`gzip_min_length 1k;`

`gzip_buffers 4 16k;`

`gzip_http_version 1.0;`

`gzip_comp_level 6;`

`gzip_types text``/html` `text``/plain` `text``/css` `text``/javascript` `application``/json` `application``/javascript` `application``/x-javascript` `application``/xml``;`

`gzip_vary on;`

`# http_proxy 设置`

`client_max_body_size 10m;`

`client_body_buffer_size 128k;`

`proxy_connect_timeout 75;`

`proxy_send_timeout 75;`

`proxy_read_timeout 75;`

`proxy_buffer_size 4k;`

`proxy_buffers 4 32k;`

`proxy_busy_buffers_size 64k;`

`proxy_temp_file_write_size 64k;`

`proxy_temp_path` `/usr/local/nginx/proxy_temp` `1 2;`

`# 设定负载均衡后台服务器列表`

`upstream backend {`

`#ip_hash;`

`server 192.168.10.100:8080 max_fails=2 fail_timeout=30s ;`

`server 192.168.10.101:8080 max_fails=2 fail_timeout=30s ;`

`}`

`# 很重要的虚拟主机配置`

`server {`

`listen 80;`

`server_name itoatest.example.com;`

`root` `/apps/oaapp``;`

`charset utf-8;`

`access_log logs``/host``.access.log main;`

`#对 / 所有做负载均衡+反向代理`

`location / {`

`root` `/apps/oaapp``;`

`index index.jsp index.html index.htm;`

`proxy_pass http:``//backend``;`

`proxy_redirect off;`

`# 后端的Web服务器可以通过X-Forwarded-For获取用户真实IP`

`proxy_set_header Host $host;`

`proxy_set_header X-Real-IP $remote_addr;`

`proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;`

`proxy_next_upstream error timeout invalid_header http_500 http_502 http_503 http_504;`

`}`

`#静态文件，nginx自己处理，不去backend请求tomcat`

`location ~*` `/download/` `{`

`root` `/apps/oa/fs``;`

`}`

`location ~ .*\.(gif|jpg|jpeg|bmp|png|ico|txt|js|css)$`

`{`

`root` `/apps/oaapp``;`

`expires 7d;`

`}`

`location` `/nginx_status` `{`

`stub_status on;`

`access_log off;`

`allow 192.168.10.0``/24``;`

`deny all;`

`}`

`location ~ ^/(WEB-INF)/ {`

`deny all;`

`}`

`#error_page 404 /404.html;`

`# redirect server error pages to the static page /50x.html`

`#`

`error_page 500 502 503 504` `/50x``.html;`

`location =` `/50x``.html {`

`root html;`

`}`

`}`

`## 其它虚拟主机，server 指令开始`

`}`
```

重写，把http80的请求默认转到https的443端口


### mqtt代理

前端代码：
![[Pasted image 20251116161822.png]]
![[Pasted image 20251116161854.png]]

### try_files
前端路由
![[Pasted image 20251116162103.png]]
try_files $uri $uri/ /index.html;
依次尝试匹配存在的文件、目录，如果都不存在则返回index.html，这样前端路由就可以接管请求。
若缺少，直接访问只能访问根目录，直接访问其它无法重定位