## 进程和线程
进程是**操作系统==资源分配==的最小单位**。
每个进程有==独立虚拟地址空间==、独立**页表**，==内存相互隔离==；创建、切换开销大，一个进程==崩溃不影响==其他进程。
线程是==**CPU 调度==的最小单位**。
线程依附进程存在，==**共享当前进程的地址空间和同一张页表**==；切换开销小，共享资源通信方便，一个线程==异常可能导致整个进程崩溃==。

本质的区别是是否单独占有内存地址空间及其它系统资源（比如 I/O）：

进程单独占有一定的内存地址空间，所以进程间存在内存隔离，数据是分开的，数据共享复杂但是同步简单，各个进程之间互不干扰；而线程共享所属进程占有的内存地址空间和资源，数据共享简单，但是同步复杂。
进程单独占有一定的内存地址空间，一个进程出现问题不会影响其他进程，不影响主程序的稳定性，可靠性高；一个线程崩溃可能影响整个程序的稳定性，可靠性较低。
进程单独占有一定的内存地址空间，进程的创建和销毁不仅需要保存寄存器和栈信息，还==需要资源的分配回收以及页调度，开销较大==；线程只需要保存寄存器和栈信息，开销较小。
另外一个重要区别是，进程是操作系统进行资源分配的基本单位，而线程是操作系统进行调度的基本单位，即 CPU 分配时间的单位 。
## ==线程的生命周期，包括各状态及转换关系。==
![[Pasted image 20260414090830.png]]
![[Pasted image 20260414091031.png]]
```
- NEW → start() → RUNNABLE
- RUNNABLE → 竞争 synchronized 失败 → BLOCKED
- RUNNABLE → wait()/join() → WAITING
- RUNNABLE → sleep(long)/wait(long) → TIMED_WAITING
- WAITING/TIMED_WAITING → 被唤醒 / 超时 → RUNNABLE
- RUNNABLE → 执行结束 → TERMINATED
```
	-   **追问1**：`wait`和`notify`/`notifyAll`同时唤醒所有线程会有什么性能和安全问题？如何提高性能？
```
性能问题：
- **惊群效应**：大量线程同时唤醒，激烈竞争锁，CPU 飙升。
- **无效竞争**：多数线程条件不满足，抢到锁又再次 wait，浪费资源。
- **性能抖动**：STW 时间变长，系统响应不稳定。
安全问题：
唤醒后所有线程都去竞争锁，可能导致条件被破坏：例如一个生产者唤醒多个消费者，第一个消费者消费了资源，第二个消费者发现资源为空可能出错（如果未做循环检查）。

尽量使用 notify() 而非 notifyAll()
使用 Condition 实现精准唤醒，避免全部唤醒。
减少锁粒度，分段控制等待队列
```
#### 并发和并行
|        |                     |                     |
| ------ | ------------------- | ------------------- |
| **并发** | 多个任务在**同一时间段内**交替执行 | **逻辑同时**，物理上可能是分时交替 |
| **并行** | 多个任务在**同一时刻**真正同时执行 | **物理同时**，需要多核或多CPU  |
#### 并发三个问题
==原子性、可见性、有序性==

#### 管程
管程是并发编程中的一种同步结构，封装了互斥锁和条件变量保证了在同一时刻，**只有一个线程**可以进入管程内部执行受保护的代码。Java 中每个对象都自带一个管程，由 ==synchronized 和 wait/notify== 协作实现。
#### 用户线程、守护线程

|                         |                             |                                      |
| ----------------------- | --------------------------- | ------------------------------------ |
| **用户线程**（User Thread）   | 普通线程，执行应用程序的业务逻辑            | ==JVM 会**等==待所有用户线程执行完毕**后才退出        |
| **守护线程**（Daemon Thread） | 为其他线程提供服务的后台线程（如垃圾回收、JIT编译） | **只要所有用户线程都结束了，JVM 就会立即退出**，不会等待守护线程 |

## sleep,wait,notify
#### ==sleep和wait区别==
wait是对象方法，必须在synchronized被调用，调用会释放锁，有无参有参两种，可以通过notify、到时、interrupt被唤醒
![[Pasted image 20260502135320.png]]
#### ==notify 和 notifyAll 的区别==
notify()	唤醒一个正在等待该对象监视器的线程（具体哪个由 JVM 调度器决定，通常不是公平【公平：fifo】的）
notifyAll()	唤醒所有正在等待该对象监视器的线程

`notify()` 的陷阱：==信号丢失==
某个生产者调用 notify()，可能唤醒一个仍然条件不满足的消费者（例如缓冲区仍空），该消费者检查条件后再次 wait()。此时可能没有其他线程被唤醒，而真正可以消费的线程仍在等待 → 系统可能永久阻塞。

notify() 唤醒开销小（只有一个线程上下文切换）。
notifyAll() 唤醒所有线程，可能导致“惊群效应”

安全优先于微优化，除非你非常确定所有等待线程条件相同，否则推荐使用 notifyAll()。

#### 为什么wait要在synchronized
避免“丢失唤醒”（Lost Wake-Up）
wait()／notify() 机制依赖于共享条件变量的检查与修改的原子性。如果不在同步块中调用，就会出现以下典型的竞态条件：

线程 A 检查条件（例如队列为空），发现不满足，准备调用 wait()。
在 A 调用 wait() 之前，线程 B 修改了条件（例如往队列中放了数据），并调用了 notify()。
由于 A 尚未进入等待状态，B 的 notify() 没有唤醒任何线程。
A 随后调用 wait() 进入休眠，但条件已经满足，却永远没人唤醒它 → 丢失唤醒。

==synchronized保证在线程 A 持有锁期间，线程 B 无法获得锁==

#### wait的虚假唤醒
说明：
如图，如果一个线程抢到了锁，wait，由于wait释放锁，会再被竞争，当它第二次抢到，直接在wait醒来而没有经过判断
解决方法：
if换成while
![[Pasted image 20260502150157.png]]

## ==线程间通信==

线程之间传递信息的方式有多种，比如说使用 volatile 和 synchronized 关键字共享对象、使用 `wait()` 和 `notify()` 方法实现生产者-消费者模式、使用 Exchanger 进行数据交换、使用 Condition 实现线程间的协调等。

#### [简单说说 volatile 和 synchronized 的使用方式？](https://javabetter.cn/sidebar/sanfene/javathread.html#%E7%AE%80%E5%8D%95%E8%AF%B4%E8%AF%B4-volatile-%E5%92%8C-synchronized-%E7%9A%84%E4%BD%BF%E7%94%A8%E6%96%B9%E5%BC%8F)

多个线程可以==通过 volatile 和 synchronized 关键字访问和修改同一个对象==，从而实现信息的传递。

[关键字 volatile](https://javabetter.cn/thread/volatile.html) 可以用来修饰成员变量，告知程序任何对该变量的==访问均需要从共享内存中获取，并同步刷新回共享内存==，保证所有线程对变量访问的==可见性==。

[关键字 synchronized](https://javabetter.cn/thread/synchronized-1.html) 可以修饰方法，或者同步代码块，确保多个线程在==同一个时刻只有一个线程在==执行方法或代码块。

```
class SharedObject {
    private String message;
    private boolean hasMessage = false;

    public synchronized void writeMessage(String message) {
        while (hasMessage) {
            try {
                wait();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        this.message = message;
        hasMessage = true;
        notifyAll();
    }

    public synchronized String readMessage() {
        while (!hasMessage) {
            try {
                wait();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        hasMessage = false;
        notifyAll();
        return message;
    }
}

public class Main {
    public static void main(String[] args) {
        SharedObject sharedObject = new SharedObject();

        Thread writer = new Thread(() -> {
            sharedObject.writeMessage("Hello from Writer!");
        });

        Thread reader = new Thread(() -> {
            String message = sharedObject.readMessage();
            System.out.println("Reader received: " + message);
        });

        writer.start();
        reader.start();
    }
}
```

#### [wait() 和 notify() 方法的使用方式了解吗？](https://javabetter.cn/sidebar/sanfene/javathread.html#wait-%E5%92%8C-notify-%E6%96%B9%E6%B3%95%E7%9A%84%E4%BD%BF%E7%94%A8%E6%96%B9%E5%BC%8F%E4%BA%86%E8%A7%A3%E5%90%97)

一个线程==调用共享对象的 `wait()` 方法==时，它会进入该对象的等待池，释放已经持有的锁，进入等待状态。

一个线程调用 `notify()` 方法时，它会唤醒在该对象等待池中等待的一个线程，使其进入锁池，等待获取锁。

```
class MessageBox {
    private String message;
    private boolean empty = true;

    public synchronized void produce(String message) {
        while (!empty) {
            try {
                wait();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        empty = false;
        this.message = message;
        notifyAll();
    }

    public synchronized String consume() {
        while (empty) {
            try {
                wait();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        empty = true;
        notifyAll();
        return message;
    }
}

public class Main {
    public static void main(String[] args) {
        MessageBox box = new MessageBox();

        Thread producer = new Thread(() -> {
            box.produce("Message from producer");
        });

        Thread consumer = new Thread(() -> {
            String message = box.consume();
            System.out.println("Consumer received: " + message);
        });

        producer.start();
        consumer.start();
    }
}
```

[Condition](https://javabetter.cn/thread/condition.html) 也提供了类似的方法，==`await()` 负责阻塞、`signal()` 和 `signalAll()`== 负责通知。
通常==与锁 [ReentrantLock](https://javabetter.cn/thread/reentrantLock.html) 一起使用==，为线程提供了一种等待某个条件成真的机制，并允许其他线程在该条件变化时通知等待线程。

#### [Exchanger 的使用方式了解吗？](https://javabetter.cn/sidebar/sanfene/javathread.html#exchanger-%E7%9A%84%E4%BD%BF%E7%94%A8%E6%96%B9%E5%BC%8F%E4%BA%86%E8%A7%A3%E5%90%97)

Exchanger 是一个同步点，可以==在两个线程之间交换数据==。一个线程调用 `exchange()` 方法，将数据传递给另一个线程，同时接收另一个线程的数据。

```
class Main {
    public static void main(String[] args) {
        Exchanger<String> exchanger = new Exchanger<>();

        Thread thread1 = new Thread(() -> {
            try {
                String message = "Message from thread1";
                String response = exchanger.exchange(message);
                System.out.println("Thread1 received: " + response);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        });

        Thread thread2 = new Thread(() -> {
            try {
                String message = "Message from thread2";
                String response = exchanger.exchange(message);
                System.out.println("Thread2 received: " + response);
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        });

        thread1.start();
        thread2.start();
    }
}
```

#### [CompletableFuture 的使用方式了解吗？](https://javabetter.cn/sidebar/sanfene/javathread.html#completablefuture-%E7%9A%84%E4%BD%BF%E7%94%A8%E6%96%B9%E5%BC%8F%E4%BA%86%E8%A7%A3%E5%90%97)

CompletableFuture 是 Java 8 引入的一个类，支持异步编程，允许线程在完成计算后将结果传递给其他线程。

```
class Main {
    public static void main(String[] args) {
        CompletableFuture<String> future = CompletableFuture.supplyAsync(() -> {
            // 模拟长时间计算
            return "Message from CompletableFuture";
        });

        future.thenAccept(message -> {
            System.out.println("Received: " + message);
        });
    }
}
```


## 线程安全
线程安全是指在并发环境下，多个线程访问共享资源时，程序能够正确地执行，而不会出现数据不一致的问题。

为了保证线程安全，可以使用 ==synchronized== 关键字对方法加锁，对代码块加锁。线程在执行同步方法、同步代码块时，会获取类锁或者对象锁，其他线程就会阻塞并等待锁。

如果需要==更细粒度的锁==，可以使用 ==ReentrantLock== 并发重入锁等。

如果需要保证变量的==内存可见性==，可以使用 ==volatile== 关键字。

对于简单的==原子变量==操作，还可以使用 ==Atomic 原子类==。

对于线程独立的数据，可以使用 ==ThreadLocal 来为每个线程提供专属的变量副本==。

对于需要==并发容器==的地方，可以使用 ==ConcurrentHashMap、CopyOnWriteArrayList== 等。

## ==线程创建==
### ==方式==
有三种，分别是继承 Thread 类、实现 Runnable 接口、实现 Callable 接口。【还有线程池】

![二哥的 Java 进阶之路](https://cdn.paicoding.com/stutymore/javathread-20240407172652.png)

第一种需要==重写父类 Thread 的 `run()` 方法，并且调用 `start()` 方法启动线程==。

```java
class ThreadTask extends Thread {
    public void run() {
        System.out.println("看完二哥的 Java 进阶之路，上岸了!");
    }

    public static void main(String[] args) {
        ThreadTask task = new ThreadTask();
        task.start();
    }
}
```

这种方法的缺点是，如果 ThreadTask 已经==继承==了另外一个类，就不能再继承 Thread 类了，因为 Java 不支持多重继承。

第二种需要==重写 Runnable 接口的 `run()` 方法==，并==将实现类的对象作为参数传递给 Thread== 对象的构造方法，最后调用 `start()` 方法启动线程。

```java
class RunnableTask implements Runnable {
    public void run() {
        System.out.println("看完二哥的 Java 进阶之路，上岸了!");
    }

    public static void main(String[] args) {
        RunnableTask task = new RunnableTask();
        Thread thread = new Thread(task);
        thread.start();
    }
}
```

这种方法的优点是可以避免 Java 的单继承限制，并且更符合面向对象的编程思想，因为 Runnable 接口将任务代码和线程控制的代码解耦了。

第三种需要==重写 Callable 接口的 `call()` 方法==，然后==创建 FutureTask 对象，参数为 Callable 实现类的对象==；紧接着==创建 Thread 对象，参数为 FutureTask 对象==，最后调用 `start()` 方法启动线程。

```java
class CallableTask implements Callable<String> {
    public String call() {
        return "看完二哥的 Java 进阶之路，上岸了!";
    }

    public static void main(String[] args) throws ExecutionException, InterruptedException {
        CallableTask task = new CallableTask();
        FutureTask<String> futureTask = new FutureTask<>(task);
        Thread thread = new Thread(futureTask);
        thread.start();
        System.out.println(futureTask.get());
    }
}
```

>补充：
>`FutureTask<V>`既可作为 `Runnable` 提交给线程执行，又可作为 `Future` 获取异步结果或取消任务。包装 `Callable` 或 `Runnable`，配合线程池或 `Thread` 使用。

这种方法的优点是可以获取线程的执行结果。


线程池：
```
ExecutorService pool = Executors.newFixedThreadPool(5);
pool.submit(() -> System.out.println("task"));
pool.shutdown();
```
线程复用，减少创建/销毁开销；统一管理生命周期；可控制最大并发数。

### 适用场景
- **Thread**：简单临时小任务，写测试用，业务基本不用
- **Runnable**：==无需返回值==、普通异步任务
- **Callable**：需要线程执行**返回结果**、异步拿结果
- **线程池**：项目所有多线程场景，统一管控并发、避免无限创建线程

### run和start
调用 `start()` 会==创建一个新的线程==，并==异步==执行 `run()` 方法中的代码。
直接调用 `run()` 方法只是一个普通的同步方法调用，所有代码都在当前线程中执行，不会创建新线程。没有新的线程创建，也就达不到多线程并发的目的。



## ==synchronized==
synchronized 是Java 中的==关键字==,是一种==同步锁==。
#### 三种用法

| 用法         | 写法示例                                          | 锁对象                       |
| ---------- | --------------------------------------------- | ------------------------- |
| **修饰实例方法** | `public synchronized void method() {}`        | 当前实例对象（`this`）            |
| **修饰静态方法** | `public static synchronized void method() {}` | 当前类的 Class 对象（`类名.class`） |
| **修饰代码块**  | `synchronized(obj) { ... }`                   | 括号中指定的任意对象                |

虽然可以使用synchronized 来定义方法,但synchronized并==不属于方法定义==的一部分,因此,synchronized 关键字==不能被继承==。必须显式地在子类的这个方法中加上synchronized 关键字才可以。当然,还可以在子类方法中调用父类中相应的方法。

静态方法加 `synchronized` 后，==类名调用和对象调用有竞争关系==
静态方法锁的是 ==Class 对象==（例如 MyClass.class）。
无论通过==类名调用==（MyClass.method()）还是通过==实例调用==（new MyClass().method()），它们竞争的是同一把锁（Class 对象锁）。

#### 例程

![[Pasted image 20260502143229.png]]
![[Pasted image 20260502143250.png|400]]

另一种实现：
使用代码块加锁和重写runnable
```
public class TicketSell implements Runnable {
    private int ticket = 10;
    // 锁对象
    private final Object lock = new Object();

    @Override
    public void run() {
        while (true) {
            // 加锁
            synchronized (lock) {
                if (ticket <= 0) {
                    break;
                }
                try {
                    Thread.sleep(100);
                } catch (InterruptedException e) {
                    e.printStackTrace();
                }
                System.out.println(Thread.currentThread().getName() 
                        + " 卖出第：" + ticket + " 张票");
                ticket--;
            }
        }
    }

    public static void main(String[] args) {
        TicketSell task = new TicketSell();
        new Thread(task, "售票员A").start();
        new Thread(task, "售票员B").start();
        new Thread(task, "售票员C").start();
    }
}
```
#### ==synchronized和reentrantlock区别==
synchronized 是==JVM 内置关键字==，由 JVM 内部的 Monitor 机制实现，ReentrantLock是==JDK提供的类==，基于 ==AQS== 实现。
synchronized 可以自动加锁和解锁，ReentrantLock 需要==手动 lock() 和 unlock()==
![[Pasted image 20260502145303.png]]

#### [并发量大的情况下，使用 synchronized 还是 ReentrantLock？](https://javabetter.cn/sidebar/sanfene/javathread.html#%E5%B9%B6%E5%8F%91%E9%87%8F%E5%A4%A7%E7%9A%84%E6%83%85%E5%86%B5%E4%B8%8B-%E4%BD%BF%E7%94%A8-synchronized-%E8%BF%98%E6%98%AF-reentrantlock)

我更倾向于 ReentrantLock，因为：

- ReentrantLock 提供了超时和公平锁等特性，可以应对更复杂的并发场景。
- ReentrantLock 允许更细粒度的锁控制，能有效减少锁竞争。
- ReentrantLock 支持条件变量 Condition，可以实现比 synchronized 更友好的线程间通信机制。
## ReentrantLock
Lock 是 JUC 中的一个接口，最常用的实现类包括可重入锁 ReentrantLock、读写锁 ReentrantReadWriteLock 等。
### 例程
![[Pasted image 20260502144942.png]]
![[Pasted image 20260502145108.png|400]]
==lambda表达式创建线程↑==

### AQS
AQS 是一个抽象类，它维护了一个共享变量 state 和一个==CLH 双向==阻塞队列，为 ReentrantLock 等类提供底层支持。
状态 ==state 由 volatile 变量修饰==，用于保证多线程之间的可见性
AQS 的思想是，如果被请求的共享资源处于空闲状态，则当前线程成功获取锁；否则，将当前线程加入到等待队列中，当其他线程释放锁时，从等待队列中挑选一个线程，把锁分配给它。

#### 公平非公平
非公平锁 
线程请求获取锁时，不先检查等待队列，直接通过 ==CAS 竞争修改 state== 同步状态；
若 CAS 抢占成功，直接获取锁执行；
若抢占==失败，再进入 AQS 队列尾部==排队、阻塞；
锁释放时，唤醒队列后继节点线程竞争锁。

公平锁 
线程请求获取锁时，首先==判断 AQS 等待队列==是否有前驱节点；
若队列有排队线程，当前线程直接==入队尾==部排队，不尝试 CAS 抢占；
只有队首唤醒的线程，才有资格尝试获取同步状态；
严格按照线程到达顺序依次获取锁。

#### ReentrantLock 怎么依赖 AQS
ReentrantLock 内部有 Sync 内部类，继承 AQS

加锁：调用 lock() → 底层 AQS ==acquire()==
尝试修改 state 抢锁
抢到就占有
抢不到进 CLH 队列阻塞

解锁：调用 unlock() → 底层 AQS ==release()==
把 state 减到 0
唤醒队列下一个线程

==可重入==
同一个线程再次加锁，state +1；解锁 - 1，减到 0 才真正释放。
## JMM
Java 内存模型是 Java 虚拟机规范中定义的一个抽象模型，==用来描述多线程环境中共享变量的内存可见性==

主内存 + 线程工作内存
共享变量放主内存
线程读写自己的工作内存


### JMM如何保证线程之间的内存可见性的？

可见性保证：
- **volatile** 关键字
- **synchronized** 关键字（互斥锁
- **Lock** 接口（显式锁

### `volatile`关键字的作用？底层如何实现可见性？

**作用**：

1. 保证**可见性**
2. 禁止**指令重排序**
3. 不保证原子性

**底层**
- **内存屏障**
- **写屏障**：对 volatile 变量写操作后，立即将工作内存**刷新到主内存**
- **读屏障**：对 volatile 变量读操作前，**使本地缓存失效**，强制从主内存读取

- `volatile`为什么不能保证原子性？对`i++`操作会有什么问题？如何解决？（引出Atomic类、synchronized、Lock）
```
因为只保证单个读写不保证复合操作
i++ 分 3 步：
读 → 加 → 写
这样的话，就会有多个线程读取到相同的值，然后对这个值进行加 1 操作，最终导致结果小于 100000。
volatile 只保证每一步可见，不保证整体不被打断 → 线程安全问题
解决方案：
AtomicInteger（CAS 无锁，性能高）
synchronized
Lock
```


## ==volatile==
保证可见性、有序性
### 可见性
当线程对 volatile 变量进行写操作时，JVM 会在这个变量==写入之后==插入一个==写屏障==指令，这个指令会强制将本地内存中的变量值==刷新到主内存==中。

![三分恶面渣逆袭：volatile写插入内存屏障后生成的指令序列示意图](https://cdn.paicoding.com/tobebetterjavaer/images/sidebar/sanfene/javathread-28.png)


```
StoreStore;   // 保证写入之前的操作不会重排
volatile_write(); // 写入 volatile 变量
StoreLoad;    // 保证写入后，其他线程立即可见
```

当线程对 volatile 变量进行读操作时，JVM 会插入一个==读屏障==指令，这个指令会强制让本地内存中的变量==值失效==，从而==重新==从主内存中==读取最新==的值。

![三分恶面渣逆袭：volatile写插入内存屏障后生成的指令序列示意图](https://cdn.paicoding.com/tobebetterjavaer/images/sidebar/sanfene/javathread-29.png)


### 有序性
JVM 会在 volatile 变量的读写前后插入 “==内存屏障==”，以约束 CPU 和编译器的优化行为：

StoreStore 屏障可以禁止普通写操作与 volatile 写操作的重排
StoreLoad 屏障会禁止 volatile 写与 volatile 读重排
LoadLoad 屏障会禁止 volatile 读与后续普通读操作重排
LoadStore 屏障会禁止 volatile 读与后续普通写操作重排


### ==volatile和synchronized==
volatile 关键字用于==修饰变量==，确保该变量的更新操作对所有线程是==可见的==，即一旦某个线程修改了 volatile 变量，其他线程会立即看到最新的值。

synchronized 关键字用于==修饰方法或代码块==，确保同一时刻只有一个线程能够执行该方法或代码块，从而实现==互斥访问==。

### 为什么双重校验锁dcl要加volatile
```java
public class Singleton {
    // 关键：使用 volatile 禁止指令重排序
    private static volatile Singleton instance;

    // 私有构造方法，防止外部 new
    private Singleton() {}

    public static Singleton getInstance() {
        // 第一次检查（无锁）：如果实例已存在，直接返回，避免进入同步块
        if (instance == null) {
            // 加锁：只有第一次检查为 null 时才进入
            synchronized (Singleton.class) {
                // 第二次检查（有锁）：防止多个线程同时通过第一次检查后重复创建
                if (instance == null) {
                    instance = new Singleton(); // 真正创建实例
                }
            }
        }
        return instance;
    }
}
```
instance = new Singleton() 并非原子操作，它包含三个步骤：
==分配内存==空间
==初始化==对象
将 instance ==指向==分配的内存地址

指令重排会变成：1→3→2
其他线程判断 instance != null，直接返回==未初始化完成的空对象==，报错。

DCL 不加 volatile 会因指令重排序，出现拿到未初始化完毕的单例对象；volatile 禁止指令重排，保证对象初始化完成再赋值，线程安全。

>dcl：实现单例懒加载
### volatile 适用场景 & 必须用锁场景
适合用 volatile
只做单一赋值、状态标记，无复合操作：
布尔开关：boolean isStop 停止标记
单纯状态标识、配置刷新标记
只读、一次性赋值的共享变量
特点：读多写少、简单赋值、没有 i++ / 判断 + 赋值

必须用锁（synchronized/Lock）
复合操作：i++、自增、更新统计
判断 + 修改 组合逻辑
多线程并发修改共享变量，需要原子性
售票、库存扣减、余额修改

## ==ThreadLocal==
[ThreadLocal](https://javabetter.cn/thread/ThreadLocal.html) 是一种用于实现线程局部变量的工具类。它允许==每个线程都拥有自己的独立副本==，从而实现==线程隔离==。
每个线程访问的变量副本都是独立的，==避免了共享变量引起的线程安全问题==。由于 ThreadLocal 实现了变量的线程独占，使得变量不需要同步处理，因此能够==避免资源竞争==。
ThreadLocal 可用于跨方法、跨类时传递上下文数据，==不需要在方法间传递参数==。
### 用法
使用 ThreadLocal 通常分为四步：

①、创建 ThreadLocal

```
//创建一个ThreadLocal变量
public static ThreadLocal<String> localVariable = new ThreadLocal<>();
```

②、设置 ThreadLocal 的值

```
//设置ThreadLocal变量的值
localVariable.set("沉默王二是沙雕");
```

③、获取 ThreadLocal 的值

```
//获取ThreadLocal变量的值
String value = localVariable.get();
```

④、删除 ThreadLocal 的值

```
//删除ThreadLocal变量的值
localVariable.remove();
```

### 怎么实现的
创建一个 ThreadLocal 对象并调用 set 方法时，其实是在当前线程中初始化了一个 ==ThreadLocalMap==。
内部维护了一个 Entry ==数组==，==key 是 ThreadLocal 对象==，==value 是线程的局部变量==。
==Entry 继承了 WeakReference==，它限定了 key 是一个弱引用，弱引用的好处是==当内存不足==时，JVM 会==回收== ThreadLocal 对象，并且将其对应的 Entry.value 设置为 null，这样可以在很大程度上==避免内存泄漏==。
1、通过 ThreadLocal 的 set 方法将对象存入 Map 中。
2、通过 ThreadLocal 的 get 方法从 Map 中取出对象。
3、Map 的大小由 ThreadLocal 对象的多少决定。
![[Pasted image 20260502184212.png|400]]

### 为什么 key 用弱引用 value 用强引用
key弱，让 ThreadLocal 对象在没有外部强引用时能够被 GC 回收。一旦 key 被回收，ThreadLocalMap 在==进行 set、get 的时候就会对 key 为 null 的 Entry 进行清理==。`ThreadLocal` 变量在业务代码中被置为 `null` 或超出作用域时，由于 ==`Thread -> ThreadLocalMap -> Entry -> key(-->ThreadLocal)` 这条引用链==的存在，**这个 `ThreadLocal` 对象永远不会被回收**，造成内存泄漏。

value强，用户通常只通过 ThreadLocal.get() 持有 value，易出现没有其他强引用指向该 value 对象的情况，这时候如果是弱会被回收。因此 value 必须用强引用，保证在 key 仍有效时（线程还在，且外部仍在引用该 ThreadLocal），用户数据==不会被意外回收==。
![[Pasted image 20260502185536.png]]
### 内存泄漏怎么规避
ThreadLocalMap 的 Key 是 弱引用，但 Value 是强引用。
如果一个==线程一直在运行，并且 value 一直指向某个强引用对象==，那么这个对象就不会被回收，从而导致内存泄漏。
解决：
使用完 ThreadLocal 后，及时==调用 remove() 方法==释放内存空间。
```
try {
    threadLocal.set(value);
    // 执行业务操作
} finally {
    threadLocal.remove(); // 确保能够执行清理
}
```

#### [你每次操作都会remove吗？](https://javabetter.cn/sidebar/sanfene/javathread.html#%E4%BD%A0%E6%AF%8F%E6%AC%A1%E6%93%8D%E4%BD%9C%E9%83%BD%E4%BC%9Aremove%E5%90%97)

我不是每次操作都 remove，主要是根据使用场景来决定的。在一些短生命周期的场景中，比如处理单个 HTTP 请求的上下文信息，我通常会在请求结束时统一 remove。
>意思是当请求==到达时==（例如在 Filter 或拦截器中），调用 `addReqInfo(reqInfo)`，将当前请求的用户信息==存到==当前线程的 `ThreadLocal` 里
>后续在==同一个请求的处理过程==中（Controller、Service、DAO 等任何方法），只要当前线程没变，都可以通过 `getReqInfo()` 拿到这份数据，而不需要显式地作为参数层层传递。
>在请求处理结束（例如 finally 块或拦截器的 afterCompletion 方法）调用 clear()
>
```java
public class ReqInfoContext {
    private static TransmittableThreadLocal<ReqInfo> contexts = new TransmittableThreadLocal<>();
    
    public static void addReqInfo(ReqInfo reqInfo) {
        contexts.set(reqInfo);
    }

    public static void clear() {
        contexts.remove(); // 清除ThreadLocal中的数据
    }

    public static ReqInfo getReqInfo() {
        return contexts.get();
    }
}
```

但在一些需要跨多个方法调用保持状态的场景中，就不会每次都 remove。

我的使用原则是：
- 在==方法级别==使用时，==try-finally== 保证 remove
- 在==请求级别==使用时，通过==拦截器或 Filter 统一==清理
- 如果存储的==对象比较大==，使用完==立即 remove==
- ==定期检查== ThreadLocal 的使用情况，避免遗漏

### 应用
用来存储用户信息。
![技术派：ThreadLocal](https://cdn.paicoding.com/stutymore/javathread-20240316103919.png)
登录后的用户每次访问接口，都会在请求头中携带一个 token，在控制层可以根据这个 token，解析出用户的基本信息。
假如在服务层和持久层也要用到用户信息，就可以在==控制层拦截请求把用户信息存入 ThreadLocal。==
![技术派实战源码：控制层拦截请求](https://cdn.paicoding.com/stutymore/javathread-20240316104501.png)

这样我们在任何一个地方，都可以取出 ThreadLocal 中存的用户信息。
![技术派实战源码：从ThreadLocal中取出信息](https://cdn.paicoding.com/stutymore/javathread-20240316104629.png)

很多其它场景的 cookie、session 等等数据隔离都可以通过 ThreadLocal 去实现。

### ==配合 Redis 做登录校验的完整流程==
- 登录成功后生成唯一 token ，将 ==Token 作为 key==，==用户信息序列化后存入 Redis==，并返回客户端。
- 后续请求携带 token，过滤器/拦截器从 Redis 中获取用户信息，存入 ThreadLocal 中。
- 业务代码通过 ThreadLocal 直接获取用户信息，无需重复查询 Redis。
- 请求结束后清理 ThreadLocal，防止内存泄漏和线程复用问题。
- 登出时删除 Redis 中的 token 即可。

## ==线程池==
线程池是用来==管理和复用线程==的工具，它可以减少线程的创建和销毁开销。

在 Java 中，==ThreadPoolExecutor== 是线程池的核心实现，它通过核心线程数、最大线程数、任务队列和拒绝策略来控制线程的创建和执行。

### 线程池参数
![[Pasted image 20260503133657.png]]
重点关注的有核心线程数、最大线程数、等待队列、拒绝策略。
参数之间关系：
任务优先使用==核心线程==执行，满了进入==等待队列==，队列满了启用==非核心线程==备用，线程池达到==最大线程数==量后触发==拒绝策略==，非核心线程的空闲时间超过==存活时间==就被回收。

当提交的任务数超过了 corePoolSize，但是小于 maximumPoolSize 时，线程池会创建新的线程来处理任务。
当提交的任务数超过了 maximumPoolSize 时，线程池会根据拒绝策略来处理任务。

### 为什么队列满了先入队，不直接开新线程？
为了==控制线程数量==、减少线程创建销毁==开销==；
==队列成本==远低于频繁创建线程，优先排队，实在排不下才扩容线程。

### 拒绝策略
AbortPolicy：==默认==的拒绝策略，会抛 RejectedExecutionException ==异常==。
CallerRunsPolicy：让提交任务的线程==自己来执行==这个任务，也就是调用 execute 方法的线程。
DiscardOldestPolicy：等待队列会==丢弃队列中最老的==一个任务，也就是队列中等待最久的任务，然后尝试==重新提交被拒绝的==任务。
DiscardPolicy：==丢弃被拒绝的==任务，不做任何处理也不抛出异常。
![[Pasted image 20260503141436.png]]


### 阻塞队列
有界队列 ArrayBlockingQueue；无界队列 LinkedBlockingQueue；优先级队列 PriorityBlockingQueue；延迟队列 DelayQueue；同步队列 SynchronousQueue。
![[Pasted image 20260503141621.png]]
#### 无界队列的问题
队列永远装得下，永远不会走到「创建临时线程」那一步
最大线程数失效，永远只会用核心线程数
任务无限堆积，内存溢出 OOM

### CPU密集和io密集的配置
1. CPU 密集型
特点：大量计算、循环、逻辑处理，CPU 一直忙，几乎不阻塞。
配置规则：
==核心线程数 = CPU 核心数 + 1==
原因：
线程多了会==频繁上下文切换==，反而变慢；多留 1 个线程应对偶尔突发任务。

2. IO 密集型
特点：数据库查询、接口调用、Redis、网络请求、文件读写，大量时间在阻塞等待。
配置规则：
==核心线程数 = CPU 核心数 × 2==
或直接配置 ==20～50== 都很常用
原因：
线程经常卡在 IO 等待，CPU 空闲，==多开线程能充分利用 CPU==、提高吞吐量。


## 死锁
### 死锁必要条件
第一条件是==互斥==：资源不能被多个线程共享，一次只能由一个线程使用。如果一个线程已经占用了一个资源，其他请求该资源的线程必须等待，直到资源被释放。

第二个条件是==持有并等待==：一个线程已经持有一个资源，并且在等待获取其他线程持有的资源。

第三个条件是==不可抢占==：资源不能被强制从线程中夺走，必须等线程自己释放。

第四个条件是==循环等待==：存在一种线程等待链，线程 A 等待线程 B 持有的资源，线程 B 等待线程 C 持有的资源，直到线程 N 又等待线程 A 持有的资源。


### 两个人互相转账产生的死锁（经典例子）
假设 A 转给 B 钱，同时 B 转给 A 钱，使用账户加锁方式：
```java
public void transfer(Account from, Account to, int amount) {
    synchronized (from) {
        synchronized (to) {
            from.debit(amount);
            to.credit(amount);
        }
    }
}
```
死锁过程：

线程 T1：执行 transfer(accountA, accountB, 100) → 锁住 A，然后尝试锁 B。

线程 T2：同时执行 transfer(accountB, accountA, 200) → 锁住 B，然后尝试锁 A。

此时 T1 持有 A 等 B，T2 持有 B 等 A → 循环等待，死锁。



### 用 jstack 排查死锁的步骤
找到 Java 进程 PID：
`jps -l `或 `ps -ef | grep java

用 jstack 打印线程堆栈：
`jstack <pid>
如果发现死锁，jstack 会在输出末尾直接提示 “Found one Java-level deadlock”，并列出死锁线程、它们持有的锁以及等待的锁。

分析堆栈信息：
查看每个死锁线程的堆栈，找到它们分别在哪个锁上 waiting to lock，以及当前 locked 的资源。

示例输出片段：
```
Found one Java-level deadlock:
"Thread-1":
  waiting to lock monitor 0x... (object 0x..., a Account),
  which is held by "Thread-0"
"Thread-0":
  waiting to lock monitor 0x... (object 0x..., a Account),
  which is held by "Thread-1"
```


### 通过锁排序避免死锁
核心方法：==破坏循环等待==条件 → ==规定所有线程获取锁的顺序一致==。
例如转账场景，约定总是先锁 id 较小的账户，再锁 id 较大的账户：

```java
public void transfer(Account from, Account to, int amount) {
    Account first = from.getId() < to.getId() ? from : to;
    Account second = from.getId() < to.getId() ? to : from;
    synchronized (first) {
        synchronized (second) {
            from.debit(amount);
            to.credit(amount);
        }
    }
}
```
这样无论转账方向如何，线程都会按固定顺序获取锁，永远不会出现循环等待，从而避免死锁。

## 乐观锁悲观锁
悲观锁认为每次访问共享资源时都会发生冲突，所在在==操作前==一定要先加锁，防止其他线程修改数据。

乐观锁认为冲突不会总是发生，所以在操作前不加锁，而是在==更新数据时检查==是否有其他线程修改了数据。如果发现数据被修改了，就会重试。

乐观锁发现有线程过来修改数据，怎么办？
可以重新读取数据，然后再尝试更新，直到成功为止或达到最大重试次数。
```
读取数据 -> 尝试更新 -> 成功（返回成功）
               |
               -> 失败 -> 重试 -> 达到最大次数 -> 返回失败
```

## ==CAS（比较并交换==
CAS 是一种乐观锁，用于比较一个变量的当前值是否等于预期值，如果相等，则更新值，否则重试。
三个核心值：内存地址 V、旧预期值 A、新值 B
流程：
拿当前内存值 V 和 预期旧值 A 对比
相等：说明没被别人修改，直接更新成新值 B
不相等：被改过了，更新失败，自旋重试
本质：无锁乐观并发，==不阻塞、自旋重试==，效率比重量级锁高。

这个比较和替换的操作需要是==原子的==，不可中断的。Java 中的 CAS 是由 Unsafe 类实现的。
保证原子性：CPU 会发出一个 LOCK 指令进行==总线锁定==，阻止其他处理器对内存地址进行操作，直到当前指令执行完成。

### CAS的问题
CAS 存在三个经典问题，ABA 问题、自旋开销大、只能操作一个变量等。

#### ABA
线程 1 读取值为 A，还没修改；
其他线程先把 A 改成 B，又改回 A；
线程 1 再 CAS 对比，发现还是 A，以为没变化，直接更新，==中间变化被忽略==。

可以使用版本号/时间戳的方式来解决 ABA 问题。

比如说，每次变量更新时，不仅更新变量的值，还更新一个版本号。CAS 操作时，不仅比较变量的值，还比较版本号。

#### 自旋
CAS 失败时会不断自旋重试，如果一直不成功，会给 CPU 带来非常大的执行开销。
可以加一个自旋==次数的限制==，超过一定次数，就==切换到 synchronized 悲观锁，让线程挂起，不再占用 CPU。
```java
int MAX_RETRIES = 10;
int retries = 0;
while (!atomicInt.compareAndSet(expect, update)) {
    retries++;
    if (retries > MAX_RETRIES) {
        synchronized (this) { // 超过次数，使用 synchronized 处理
            if (atomicInt.get() == expect) {
                atomicInt.set(update);
            }
        }
        break;
    }
}
```

#### 多个变量更新
可以将多个变量封装为一个对象，使用 AtomicReference 进行 CAS 更新。


```java
class Account {
    static class Balance {
        final int money;
        final int points;

        Balance(int money, int points) {
            this.money = money;
            this.points = points;
        }
    }

    private AtomicReference<Balance> balance = new AtomicReference<>(new Balance(100, 10));

    public void update(int newMoney, int newPoints) {
        Balance oldBalance, newBalance;
        do {
            oldBalance = balance.get();
            newBalance = new Balance(newMoney, newPoints);
        } while (!balance.compareAndSet(oldBalance, newBalance));
    }
}
```

### 哈希
#### HashMap
HashMap 没有加任何锁，并发 put、扩容、遍历会出现：数据覆盖、元素丢失、链表环形死循环、CPU 飙高、空指针。

#### HashTable
`Hashtable` 虽然是线程安全的，但采用**全局锁**机制，所有读/写方法都用 `synchronized` 修饰，相当于给整个 `Map` 加了一把大锁[](https://bbs.huaweicloud.com/blogs/439610)。一个线程访问时，其他线程全部阻塞，效率极低。

#### ==ConcurrentHashMap==
JDK 7：分段锁（Segment Lock）
分成 ==**16 个 Segment== 分段**，每个 ==Segment 继承自 ReentrantLock==，是一个可重入锁，每个段类似一个 Hashtable。
不同的线程可以同时操作不同的段，从而实现并发。

put 流程：
先通过哈希算法==定位到对应的 Segment==，==获取该段锁==；再定位到段内的 HashEntry 数组进行插入或更新，最后释放锁-9。


JDK 8
使用了一种更加==细粒度==的锁——==桶锁==，再配合 ==CAS + synchronized== 代码块控制并发写入，以最大程度减少锁的竞争。
数据结构：采用 Node 数组 + 链表/红黑树的结构。当链表长度 ≥ 8 且数组长度 ≥ 64 时，链表转为红黑树，优化查询性能-17。

==put 流程：==
第一步，计算 key 的 hash，以确定桶在数组中的位置。
	如果==数组为空==，采用 ==CAS 的方式初始化==，以确保只有一个线程在初始化数组。
第二步，如果==桶为空==，直接 ==CAS 插入==节点。如果 CAS 操作失败，会==退化为 synchronized== 代码块来插入节点。
	==不为空==，synchronized 锁住桶的==头节点==
第三步，如果链表长度超过 8，==转换==为红黑树。
第四步，在插入新节点后，会调用 `addCount()` 方法检查是否需要==扩容==。


先定位到 Node 数组的桶索引。
若该桶为空，使用 CAS 无锁操作插入首个节点-。
若桶不为空且 synchronized 锁定该桶的头节点，之后对链表或红黑树进行插入或更新-。
线程安全：读操作是无锁的，利用 volatile 保证可见性-；写操作通过对桶的头节点加锁实现，锁粒度极细。

并发扩容：支持多线程并发扩容。扩容时将旧数组的数据迁移任务分配给多个线程共同完成，大大缩短扩容时间-32。

#### 为什么同时用 CAS 和 synchronized
CAS 只适合单个变量原子更新；==链表 / 红黑树是复杂结构==，CAS 管控不了，且==高竞争会自旋耗 CPU==，降级用 synchronized 阻塞更稳。


#### ConcurrentHashMap 和 Hashtable 区别
==锁粒度==
Hashtable：方法加 synchronized，锁整个对象，并发极差
ConcurrentHashMap：JDK1.8 锁数组桶的头节点，粒度极小，并发高
底层结构
==Hashtable：数组 + 链表==
==ConcurrentHashMap：数组 + 链表 + 红黑树==
并发安全
Hashtable 全局独占锁，同一时刻只能一个线程读写
ConcurrentHashMap 多线程可同时操作不同桶，==并发度高==
扩容
Hashtable 全量扩容，阻塞严重
ConcurrentHashMap 分段扩容、协助扩容，并发迁移数据