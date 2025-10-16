# 类型

|类型|长度(Byte)
|-|-
|enum|8
|int|8
|signed long|8
|unsigned long|8
|unsigned int|8
|short|2
|指针|8

# 普通系统调用接口

## SYS_cache_op

### 功能描述

刷新指定范围缓存

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_cache_op
|起始地址|unsigned long|>=0
|偏移长度|unsigned long|>=0

## SYS_get_cptr

### 功能描述

获取当前线程权能信息

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_get_cptr

## SYS_get_core_id

### 功能描述

获取当前线程运行CPU标识

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_get_core_id

## SYS_reg_get_ep

### 功能描述

获取当前进程信息

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_reg_get_ep
|索引（cptr的类型）|int|>=0
|endpoint（存放到表里|unsigned long|>=0
|endpoint（从表中取出）|unsigned long|>=0

## SYS_thread_id

### 功能描述

获取当前线程ID

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_boottime

## SYS_boottime

### 功能描述

获取时间

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_boottime

## SYS_current

### 功能描述

获取当前线程信息

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_current
|cptr（获取当前cptr）|signed long|>=0
|a1（char数组，用于返回name）|signed long|>=0
|a2（获取elf的cptr）|signed long|>=0

## SYS_remap_region

### 功能描述

设置内存映射

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_remap_region
|目标的虚拟地址|signed long|>=0
|源虚拟地址|signed long|>=0
|长度|signed long|>=0
|内存属性|signed long|>=0
|map的属性|signed long|>=0

## SYS_unmap_region

### 功能描述

取消内存映射

### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|SYS_remap_region
|地址|signed long|>=0
|长度|signed long|>=0

# 基于权能的系统调用接口

## CAP_IRQ_CONTROL

### 功能描述

中断管理接口

### CAP_IRQ_OP_GET

#### 功能描述

注册中断操作信息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_CONTROL
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_GET
|cnode空间|形参无符号长整型（实参enum）|新申请的空白的cnode空间
|中断处理|形参无符号长整型（实参无符号整型）|根据实际情况传入

### CAP_IRQ_OP_PUT

#### 功能描述

清空中断操作信息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_CONTROL
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_PUT
|cnode空间|形参无符号长整型（实参enum）|新申请的空白的cnode空间
|中断处理|形参无符号长整型（实参无符号整型）|根据实际情况传入

## CAP_IRQ_HANDLER

### 功能描述

中断处理接口

### CAP_IRQ_OP_WAIT

#### 功能描述

中断等待

将接受者加入消息队列，并设置状态为等待通知

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_HANDLER
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_WAIT

### CAP_IRQ_OP_ACK

#### 功能描述

中断应答

确认中断关闭，如果有资源，启用中断通知

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_HANDLER
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_ACK

### CAP_IRQ_OP_ACK_WAIT

#### 功能描述

中断应答等待

确认中断关闭，如果有资源，启用中断通知，并设置状态为等待通知

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_HANDLER
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_ACK_WAIT

### CAP_IRQ_OP_PUT

#### 功能描述

中断清空

取消中断注册，将权能清空

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_IRQ_HANDLER
|标签|形参无符号长整型（实参enum）|CAP_IRQ_OP_PUT

## 线程间通信接口 CAP_EP

### 功能描述

事件通知接口

### CAP_EP_OP_SEND

#### 功能描述

同步发送消息

执行阻塞型的消息发送操作，需要等待得到接收方的确认响应之后，再返回调用者线程。在等待期间调用者线程不能处理其他业务。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_OP_SEND
|消息0|signed long|>=0
|消息1|signed long|>=0
|消息2|signed long|>=0
|消息3|signed long|>=0
|消息4|signed long|>=0
|消息5|signed long|>=0

### CAP_EP_OP_RECV

#### 功能描述

同步接收消息

执行阻塞型的消息接收操作，需要等待直到收到相应消息之后，再返回调用者线程。在等待期间调用者线程不能处理其他业务。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_OP_RECV
|接收方|结构体指针|>=0

### CAP_EP_OP_CALL

#### 功能描述

带回调同步发送消息

将当前TCB标注为TASK_FBIT_CALL，等待调用或被调，后执行同步发送消息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_OP_CALL
|消息0|signed long|>=0
|消息1|signed long|>=0
|消息2|signed long|>=0
|消息3|signed long|>=0
|消息4|signed long|>=0
|消息5|signed long|>=0

### CAP_EP_OP_REPLY

#### 功能描述

消息回复

消息发送操作，发送完成后返回调用者线程。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_OP_REPLY
|消息0|signed long|>=0
|消息1|signed long|>=0
|消息2|signed long|>=0
|消息3|signed long|>=0
|消息4|signed long|>=0
|消息5|signed long|>=0

### CAP_EP_OP_REPLY_WAIT

#### 功能描述

消息回复并等待消息

先执行消息回复操作，执行完成后进行同步接收消息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_OP_REPLY
|消息0|signed long|>=0
|消息1|signed long|>=0
|消息2|signed long|>=0
|消息3|signed long|>=0
|消息4|signed long|>=0
|消息5|signed long|>=0

### CAP_EP_OP_CANCEL

#### 功能描述

取消EndPoint

将EP状态设置为取消

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_BIND

### CAP_EP_BIND

#### 功能描述

绑定线程和EndPoint

将线程与EndPoint进行绑定

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_BIND

### CAP_EP_UNBIND

#### 功能描述

与EP解除绑定

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_EP
|标签|enum|CAP_EP_UNBIND

## CAP_NTFN

### 功能描述

事件通知接口

### CAP_NTFN_OP_WAIT

#### 功能描述

等待事件

分为阻塞和非阻塞模式：阻塞模式下，没有已发送的消息时会阻塞等待特定的事件通知， 如果该事件被触发则返回调用者线程。非阻塞模式下会检查有没有已发送的消息，如果有，就计数减一，如果没有，返回错误值。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_NTFN
|标签|enum|CAP_NTFN_OP_WAIT

### CAP_NTFN_OP_SIGNAL

#### 功能描述

发送事件

不需要其他参数。阻塞模式下，等待队列为空时会阻塞等待接收。非阻塞模式下会检查等待队列，如果不为空，则从等待队列里取出一个线程，恢复调度，发送事件；如果为空，则返回错误。

给所有等待事件的线程发送事件，恢复调度，计数器不计数。如果没有线程等待事件，则什么也不发生。

触发特定的事件对象，从该事件对象的等待队列中选择一个线程激活并调度。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_NTFN
|标签|enum|CAP_NTFN_OP_SIGNAL

### CAP_NTFN_OP_CANCEL

#### 功能描述

删除事件

删除特定的事件对象。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_NTFN
|标签|enum|CAP_NTFN_OP_CANCEL

## CAP_RAM

### 功能描述

内存管理接口

### CAP_RAM_MKCAP

#### 功能描述

创建内存权能

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_RAM
|标签|enum|CAP_RAM_MKCAP
|申请内存的地址|unsigned long|>=0
|要申请内存的权能类型|enum|CAP_THREAD,CAP_EP,CAP_NTFN

### CAP_RAM_FREE

#### 功能描述

释放内存

#### 接口参数

|名称|类型|长度(Byte))|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_RAM
|标签|enum|CAP_RAM_FREE
|待释放内存起始地址|unsigned long|>=0
|待释放内存大小|enum|>=0

### CAP_RAM_MAP

#### 功能描述

内存映射

#### 接口参数

|名称|类型|长度(Byte))|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_RAM
|标签|enum|CAP_RAM_MAP
|物理地址|unsigned long|>=0
|大小|unsigned long|>=0
|虚拟起始地址|unsigned long|>=0
|属性|unsigned long|>=0

## CAP_THREAD

### 功能描述

线程管理接口

### CAP_THREAD_CONFIG

#### 功能描述

设置线程属性

支持设置线程的入口、缓存、栈、优先级、时间片、名称等参数，这个系统调用结束后会直接调度这个新的线程。

#### 接口参数

|名称|类型|长度|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_CONFIG
|线程入口|unsigned long|>=0
|缓存地址|unsigned long|>=0
|栈地址|unsigned long|>=0
|栈大小|unsigned long|>=0
|优先级|unsigned long|>=0
|时间片|unsigned int|>=0
|名称|字符串指针|>=0
|CPU配置|unsigned int|>=0
|用户id|int|>=0
|调度域|unsigned int|>=0

### CAP_THREAD_CLONE

####功能描述

克隆/复制线程

实现线程的复制并实现对TCB的复制。被复制句柄如果为空，则会基于执行该系统调用接口的线程信息来克隆新线程。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_CLONE
|权能指针|unsigned long|>=0
|线程id|unsigned long|>=0

### CAP_THREAD_JOIN

#### 功能描述

等待线程退出

阻塞当前线程，等待指定线程运行完成后继续

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_JOIN
|线程id|unsigned long|>=0

### CAP_THREAD_DETACH

#### 功能描述

线程分离

通过权能获取当前的tcb并将其标识为分离状态

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_DETACH

### CAP_THREAD_OPTION

#### 功能描述

获取或设置线程参数

#### 接口参数

|名称|类型|长|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参无符号长整型（实参enum）|CAP_THREAD_OPTION
|类型|形参无符号长整型（实参enum）|CANCEL_STATE=0, CANCEL_TYPE, CANCEL_CANCELED, CANCEL_WOKEN, COND_AVAIL, SPECIFIC, CLEANUP
|设置|形参有符号长整型（实参enum）|-1，0，1
|参数|形参无符号长整型（实参enum）|实际参数

### CAP_THREAD_CORE_STATE

#### 功能描述

打印各核任务数量

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参符号长整型（实参enum）|无|CAP_THREAD_CORE_STATE

### CAP_THREAD_INFO_MEMORY

#### 功能描述

获取存储信息

检测地址所在页表的信息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参无符号长整型（实参enum）|CAP_THREAD_INFO_MEMORY
|地址|形参void*（实参无符号长整型）|自然取值范围(unsigned long)

### CAP_THREAD_MM_HEAP_ADDRESS

#### 功能描述

获取堆地址

获取映射堆地址是否被使用

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参无符号长整型（实参enum）|CAP_THREAD_MM_HEAP_ADDRESS
|地址|形参void*（实参无符号长整型）|自然取值范围(unsigned long)
|长度|unsigned long|自然取值范围(unsigned long)

### CAP_THREAD_SBRK

#### 功能描述

#### 接口参数

增加断点

增加Program break地址

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参无符号长整型（实参enum）|CAP_THREAD_SBRK
|地址|形参void*（实参无符号长整型）|increment 增加的长度，超过brk地址则视为非法访问

### CAP_THREAD_BRK

#### 功能描述

设置断点

设置addr brk的目标地址

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|形参无符号长整型（实参enum）|CAP_THREAD
|标签|形参无符号长整型（实参enum）|CAP_THREAD_BRK
|地址|形参void*（实参无符号长整型）|addr brk的目标地址，该地址不应该低于数据段的结束地址

### CAP_THREAD_EXIT

#### 功能描述

线程退出

通过系统调用告知内核该线程运行结束，自己结束生命周期。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_EXIT
|线程退出号|unsigned long|>=0

### CAP_THREAD_YIELD

#### 功能描述

线程释放时间片

通过系统调用可以将当前线程的时间片释放，将cpu资源释放出来。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_YIELD

### CAP_THREAD_SOFT_BLOCK

#### 功能描述

线程软阻塞

通过系统调用标记线程为阻塞状态，并继续执行，在合适的时候主动放弃CPU

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_SOFT_BLOCK

### CAP_THREAD_USLEEP

#### 功能描述

线程休眠(微秒)

通过系统调用可以让该线程休眠相应的时间（单位微秒）

#### 接口参数

|名称|类型|长|度 可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_USLEEP
|线程睡眠(单位微秒)|unsigned long|>=0

### CAP_THREAD_NANOSLEEP

#### 功能描述

线程休眠(纳秒)

通过系统调用可以让该线程休眠相应的时间（单位纳秒）。

#### 接口参数

|名称|类型|长|度 可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_NANOSLEEP
|线程睡眠(单位纳秒)|unsigned long|>=0

### CAP_THREAD_CPU_USAGE

#### 功能描述

获取就绪态线程的资源占用情况

通过系统调用获取所有就绪态线程占用资源的情况，主要用于top指令。

#### 接口参数

|名称|类型|长|度 可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_CPU_USAGE
|线程信息数组|结构体数组起始地址|>=0
|线程个数|unsigned long|>=0

### CAP_THREAD_SETUID

#### 功能描述

设置真实用户id

请求内核将本进程的[真实uid],[有效uid]和[被保存的uid]都设置成函数指定的uid

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_SETUID
|真实用户id|short|>=0

### CAP_THREAD_SETEUID

#### 功能描述

设置有效用户id

请求内核将本进程的[有效uid]设置成函数指定的uid

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_SETEUID
|有效用户id|short|>=0

### CAP_THREAD_SETGID

#### 功能描述

设置真实组id

请求内核将本进程的[真实gid]设置成函数指定的gid

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_SETGID
|真实组id|short|>=0

### CAP_THREAD_SETEGID

#### 功能描述

设置有效组id

请求内核将本进程的[有效gid]设置成函数指定的gid

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_SETEGID
|真实组id|short|>=0

### CAP_THREAD_GETUID

#### 功能描述

获取进程真实用户id

返回当前进程的真实用户ID

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_GETUID

### CAP_THREAD_GETEUID

#### 功能描述

获取进程有效用户id

返回当前进程的有效用户ID

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_GETEUID

### CAP_THREAD_GETGID

#### 功能描述

获取进程真实组id

返回当前进程的真实组ID

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_GETGID

### CAP_THREAD_GETEGID

#### 功能描述

获取进程有效组id

返回当前进程的有效组ID

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_GETEGID

### CAP_THREAD_MIGRATE

#### 功能描述

任务迁移

将一个任务迁移到新的调度器

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_MIGRATE

### CAP_SET_ELF_HEAP

#### 功能描述

设置elf堆

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_SET_ELF_HEAP

### CAP_THREAD_leave

#### 功能描述

#### 接口参数

线程退出

退出线程，删除线程

|名称|类型|可能范围或enum
|-|-|-
|系统调用号|enum|CAP_THREAD
|标签|enum|CAP_THREAD_CONFIG
|cptr|unsigned long|>=0

## CAP_MUTEX

### 功能描述

互斥锁接口

### CAP_MUTEX_OP_LOCK

#### 功能描述

获取指定锁

空则获取指定锁，否则阻塞。

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_MUTEX
|标签|enum|CAP_MUTEX_OP_LOCK

### CAP_MUTEX_OP_UNLOCK

#### 功能描述

释放指定锁

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_MUTEX
|标签|enum|CAP_MUTEX_OP_UNLOCK

### CAP_MUTEX_OP_TRYLOCK

#### 功能描述

尝试获取指定锁

空则获取指定锁，否则不再获得指定锁

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_MUTEX
|标签|enum|CAP_MUTEX_OP_TRYLOCK

### CAP_MUTEX_OP_OWNER

#### 功能描述

获取锁持有者信息

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_MUTEX
|标签|enum|CAP_MUTEX_OP_OWNER
|权能指针|unsigned long|>=0

### CAP_MUTEX_OP_DESTROY

#### 功能描述

删除锁

清理锁私有权能空间

#### 接口参数

|名称|类型|可能范围或enum
|-|-|-
|系统服务号|enum|CAP_MUTEX
|标签|enum|CAP_MUTEX_OP_DESTROY
|权能指针|unsigned long|>=0
