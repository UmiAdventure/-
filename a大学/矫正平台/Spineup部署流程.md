## 重要路径
nginx配置在 /etc/nginx/nginx.conf
前端目录在/var/www
后端jar包在/home/spinal_correction_1/spine/backend
日志文件在/home/spinal_correction_1/spine/backend/logs
## 前端部署
1. 打包
```bash
npm run build:prod
```
-  `build:prod` - 生产环境构建：部署到正式生产服务器
- `build:stage` - 预生产/ staging 环境构建：部署到测试/预发布环境

2. 上传生成的dist目录完整内容至服务器【/etc/nginx/html】
```shell
scp -r [你本地dist目录地址，如.../dist/*] spinal_correction_1@121.199.76.100:/etc/nginx/html
```

3. 重启Nginx 容器清除缓存
```
sudo systemctl restart nginx
```

## 后端部署
打包
1. 在根目录clean并install
2. admin上clean并package
3. 把生成的jar包（在admin/target）拖到原jar包目录
4. 服务器杀死原先java进程（占用8080端口的），并运行新jar包
查pid
```
sudo lsof -i:8080 
```
杀
```
sudo kill -9 [pid]
```
进入jar包所在目录，运行启动脚本
```
./start.sh
```
检查一下是否启动多个java
```
ps -ef | grep java
```

