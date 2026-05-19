## spring、SpringBoot、springcloud
**Spring 是基础框架，Spring Boot 是为了简化 Spring 开发的工具，Spring Cloud 是基于 Spring Boot 的微服务全家桶**。

以前我们用 Spring 开发项目的时候，需要==配置一大堆 XML== 文件，包括 Bean 的定义、数据源配置、事务配置等等，非常繁琐。而且还要==手动管理各种 jar 包的依赖关系==，很容易出现版本冲突的问题。部署的时候还要单独==搭建 Tomcat 服务器==，整个过程很复杂。Spring Boot 就是为了解决这些痛点而生的。
“==约定大于配置==”是 Spring Boot 最核心的理念。它预设了很多==默认配置==，比如默认使用内嵌的 Tomcat 服务器，默认的日志框架是 Logback 等等。这样，我们开发者就==只需要关注业务逻辑==，不用再纠结于各种配置细节。
==自动装配==也是 Spring Boot 的一大特色，它会==根据项目中引入的依赖自动配置合适的 Bean==。比如说，我们引入了 Spring Data JPA，Spring Boot 就会自动配置数据源；比如说，我们引入了 Spring Security，Spring Boot 就会自动配置安全相关的 Bean。
Spring Boot 还提供了很多==开箱即用的功能==，比如 Actuator 监控、DevTools 开发工具、==Spring Boot Starter== 等等。Actuator 可以让我们轻松监控应用的健康状态、性能指标等；DevTools 可以加快开发效率，比如自动重启、热部署等；Spring Boot Starter 则是一些预配置好的依赖集合，让我们可以快速引入某些常用的功能。