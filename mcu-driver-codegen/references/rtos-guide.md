# RTOS 集成指南（FreeRTOS 为主）

## 一、什么时候值得上 RTOS

| 场景 | 建议 |
| --- | --- |
| 单循环 + 几个模块、无严格实时要求 | 裸机足够，别上 RTOS |
| 多任务并行（采集/控制/通信/UI）、有阻塞操作 | RTOS 更清晰 |
| 需要任务间通信、优先级、超时 | RTOS |
| 内存很小（<8KB RAM） | 慎用，或精简配置 |

## 二、FreeRTOS 集成清单

### 1. 工程文件

```
Middleware/FreeRTOS/
├── Source/
│   ├── tasks.c / queue.c / list.c / timers.c / event_groups.c
│   ├── portable/GCC/ARM_CM3/（CMake）或 RVDS/ARM_CM3/（Keil）
│   └── include/
├── portable/MemMang/heap_4.c
└── FreeRTOSConfig.h
```

### 2. FreeRTOSConfig.h 关键项

| 宏 | 建议 | 说明 |
| --- | --- | --- |
| `configCPU_CLOCK_HZ` | 72000000 | F103 主频 |
| `configTICK_RATE_HZ` | 1000 | 1ms tick |
| `configTOTAL_HEAP_SIZE` | 8192～16384 | 含 LVGL 时取大 |
| `configMAX_PRIORITIES` | 7 | |
| `configUSE_PREEMPTION` | 1 | 抢占式 |
| `configUSE_MUTEXES` | 1 | 总线互斥需要 |
| `configUSE_TIMERS` | 1 | 软件定时器 |
| `configCHECK_FOR_STACK_OVERFLOW` | 2 | 调试期打开 |
| `configUSE_IDLE_HOOK` | 0/1 | 喂狗可放这里 |

### 3. 任务划分模板

| 任务 | 优先级 | 栈（word） | 触发 | 职责 |
| --- | --- | --- | --- | --- |
| `vTaskControl` | 4（高） | 256 | 队列 | 控制律、执行器输出 |
| `vTaskSensor` | 3 | 256 | 100ms 周期 | 采集、投递队列 |
| `vTaskComm` | 2 | 512 | 事件/队列 | 通信收发、协议解析 |
| `vTaskUI` | 1（低） | 512～1024 | 10ms | LVGL 刷新 |
| IDLE | 0 | — | 空闲 | 喂狗/低功耗 |

### 4. 通信机制选择

| 需求 | 机制 |
| --- | --- |
| 传感器数据 → 控制任务 | 队列（传结构体值） |
| 中断 → 任务 | 二值信号量 / 任务通知 |
| 共享 I2C/SPI 总线 | 互斥量 |
| 事件组合（多个条件） | 事件组 |
| 周期动作 | 软件定时器或任务内 `vTaskDelayUntil` |

### 5. ISR 规则

- ISR 里只做：读寄存器、清标志、`xQueueSendFromISR` / `xSemaphoreGiveFromISR`、`portYIELD_FROM_ISR`
- 不在 ISR 里 `malloc`、`printf`、`HAL_Delay`、长循环
- 中断优先级数值要 ≥ `configMAX_SYSCALL_INTERRUPT_PRIORITY`（数值越大优先级越低）才能调用 FromISR API

### 6. 延时与阻塞

- 任务里用 `vTaskDelay(pdMS_TO_TICKS(ms))`，不用 `HAL_Delay`
- 器件时序（DHT11 的 18ms/40us）用 `bsp_delay_us()`（DWT/TIM/SysTick 硬件延时），**不能**用 `vTaskDelay`（精度不够），也不能用软件空循环
- 等总线用 `xSemaphoreTake(mutex, timeout)`，不要无限等

### 7. 堆与栈

- 优先 `xTaskCreateStatic` / 静态队列，避免堆碎片；裸机禁止动态内存
- 必须用堆时选 `heap_4.c`（带合并），并把 `configTOTAL_HEAP_SIZE` 写进内存预算
- 栈单位是 word（4 字节），256 word = 1KB
- 开 `configCHECK_FOR_STACK_OVERFLOW` + `vApplicationStackOverflowHook` 打印任务名

## 三、其他 RTOS 差异

| 项 | FreeRTOS | RT-Thread | Zephyr |
| --- | --- | --- | --- |
| 任务 | `xTaskCreate` | `rt_thread_create` | `k_thread_create` |
| 延时 | `vTaskDelay` | `rt_thread_mdelay` | `k_msleep` |
| 队列 | `xQueueSend` | `rt_mq_send` | `k_msgq_put` |
| 互斥 | `xSemaphoreTake` | `rt_mutex_take` | `k_mutex_lock` |
| 配置 | `FreeRTOSConfig.h` | `rtconfig.h` | `prj.conf`/Kconfig |
| 设备模型 | 无统一 | 设备框架 | devicetree |

> 换 OS 只换 API 层与配置，**驱动分层与命名约定不变**；不要在一个工程里混用两套 OS API。

## 四、RTOS 下的驱动约束

- 驱动函数不长时间阻塞；等待硬件给超时
- 共享总线访问加互斥（用 `bsp_i2c_lock/unlock` 包一层，便于裸机/RTOS 切换）
- 驱动不创建任务，任务由 App 层创建
- 驱动不调用 `printf`（可能阻塞），用日志宏或调试串口加锁
- 中断服务函数放 `stm32f1xx_it.c`，业务放任务

## 五、自检

- [ ] `FreeRTOSConfig.h` 堆够用
- [ ] 任务栈按调用深度估算，开了溢出检测
- [ ] ISR 只用 FromISR API
- [ ] 共享资源有互斥
- [ ] 任务里没有 `HAL_Delay`
- [ ] 优先级与业务重要性匹配（控制 > 采集 > 通信 > UI）
