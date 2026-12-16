# drivers 层规范

> 模板：`assets/drv_template.h/.c`（静态池 + ops + ctx）；静态对象池模板：`assets/mw_static_pool.h/.c`。

## 1. 职责

`drivers/` 把“某个具体芯片/外设怎么读写”封装成干净的软件接口，让上层不用知道寄存器、时序、datasheet 细节。

驱动负责：

- 初始化/反初始化
- 读、写、命令、采样
- 芯片时序、状态查询、超时、校验/重试
- 错误处理与状态维护

驱动**不负责**：

- 具体引脚/端口配置（由 BSP 的 pin map/config 负责）
- HAL/寄存器直接访问（通过 BSP 接口）
- 产品业务判断（例如“温度超过 30 度开风扇”属于 app）
- 界面、协议栈业务流程

## 2. 与 BSP 的接口

- 驱动通过 BSP 的 **ID/句柄**访问 GPIO、I2C、SPI、UART、DMA、延时。
- 驱动不写 `PA0`、`GPIOA`、`GPIO_PIN_0`；不在驱动内写外设寄存器。
- 如果驱动需要某个 GPIO，使用 `bsp_pin_id_t`/`bsp_gpio_id_t` 或 BSP 提供的 GPIO 对象；具体引脚只在 `bsp/board/bsp_pin_map.h` 定义。
- 驱动不依赖 CubeMX 生成的 `huart1`/`hi2c1` 变量；由 BSP 的 ID 映射屏蔽。
- 必要时由调用方传入 BSP 资源 ID 或配置，便于多实例。

## 3. 接口语义化

示例（DHT11）：

```c
/* drivers/dht11.h */
#ifndef DRIVERS_DHT11_H
#define DRIVERS_DHT11_H

#include <stdint.h>
#include "err.h"
#include "bsp_gpio.h"

typedef struct {
    uint8_t humi_int;   /**< 湿度整数 */
    uint8_t humi_dec;   /**< 湿度小数 */
    uint8_t temp_int;   /**< 温度整数 */
    uint8_t temp_dec;   /**< 温度小数 */
} dht11_data_t;

typedef struct dht11_dev_s dht11_dev_t;

typedef struct {
    bsp_pin_id_t data_pin_id;  /**< BSP 引脚 ID */
} dht11_cfg_t;

err_t dht11_init(dht11_dev_t *p_dev, const dht11_cfg_t *p_cfg);
err_t dht11_read(dht11_dev_t *p_dev, dht11_data_t *p_out);
void  dht11_deinit(dht11_dev_t *p_dev);

#endif /* DRIVERS_DHT11_H */
```

- 对外暴露语义化数据/错误码，不暴露寄存器。
- 结构体类型用 `_t`，tag 用 `_s`（如果不透明，头文件只给 `typedef struct ... dht11_dev_t;`，完整定义放 `.c`）。
- 函数名带模块前缀；单位/量纲写进字段/函数名（如 `_x100`、`_ms`）。
- 读/写接口明确参数方向：`const` 输入、`out` 输出、`io` 输入输出。

## 4. OOP 的使用边界

### 4.1 什么时候用对象

满足至少一条：

- 同一类设备有多个实例（多个 DHT11/SHT30）
- 可能有多种实现/型号
- 需要桩测试/Mock
- 需要跨板复用或替换

单一实现、只有一个实例、逻辑很小时，可直接写模块函数，不强行套 ops/虚表。

### 4.2 多实例对象

```c
/* 头文件：opaque 时调用方只持指针 */
typedef struct dht11_dev_s dht11_dev_t;

err_t dht11_init(dht11_dev_t *p_dev, const dht11_cfg_t *p_cfg);
```

- 实例由调用方静态持有；**禁止 `malloc/free`**。
- 如果使用不透明句柄（调用方看不到结构大小），采用模块内部静态对象池/固定数组；
  - 返回 `NULL` 表示池满或参数错；
  - 归还槽位清零，带 `in_use`/代次防旧句柄复用。
- 对象内部保存实例状态（采样值、状态、引脚 ID、总线 ID、回调上下文），不要用文件级可变全局变量。
- `.c` 中可以放 `static const` 常量表（如命令/时序表），不能放共享的可变实例状态。

### 4.3 回调

- 回调必须带 `void *p_ctx`，并在注册时成对保存函数指针 + ctx。
- 回调注释明确调用上下文：ISR / 任务 / 主循环；是否可以阻塞。
- 销毁对象前先注销回调，避免悬空 ctx。
- 中断中回调只做入队/置标志/通知；不要长业务。
- 不要将函数指针强转成 `void *`（C99 不保证函数指针与数据指针等价）。

### 4.4 ops 表

- 多实现/可替换、确实需要运行期切换时使用 `static const xxx_ops_t` 表。
- 表内成员函数签名一致；公共包装函数检查 `p_dev`、`ops`、所需成员指针。
- 可选操作可为 `NULL`，统一返回 `ERR_NOT_SUPPORT`；不要每个调用点各自裸判。
- 实例里只保存 `const xxx_ops_t *ops`，不要在每个实例里复制函数表。
- 单一固定实现不需要 ops。

## 5. 初始化/反初始化

- `init` 成功后才能用 `read`/`write`；未初始化返回 `ERR_NOT_INIT`。
- `init` 失败按 LIFO 逆序清理；每步失败都返回具体 `err_t`，不要只返回 `ERR_GENERAL`。
- `deinit` 幂等：重复调用不崩溃、不重复释放；先停硬件/中断，再释放借用/拥有的资源。
- 调用方持有的对象先 `= {0}`（或 `memset`），初始化函数内部再清零一次。
- 明确内存生命周期和逻辑生命周期：`init/deinit` 管逻辑资源，对象存储由调用方/静态池管理。
- 禁止返回局部变量地址/栈缓冲指针。

## 6. 错误处理与返回值

- 所有可失败 API 返回 `err_t`。
- 所有 `err_t` 调用必须检查；显式忽略写 `(void)` 并注明理由。
- 错误码在窄边界转换：HAL/Std 错误在 BSP 映射为 `err_t`；驱动不返回 HAL 状态。
- 不吞根因：底层 `ERR_TIMEOUT`/`ERR_I2C_NACK` 不要换成笼统 `ERR_GENERAL`。
- 失败路径释放与成功路径对称；写入/发送失败后清理状态。
- 超时轮询必须有退出条件；禁止 `while (!flag);` 死等。
- 参数检查：NULL、len/cap、枚举范围、地址/命令合法性。

## 7. 线程安全/回调上下文

- 在头文件注明每个接口：线程安全 / 仅单一任务 / 不可在 ISR 调用。
- 多任务共享设备：优先单一所有者任务 + 消息队列，避免对象内锁的复合事务问题。
- 必须加锁时明确锁归属；不要在 ISR 获取 mutex。
- 共享多字节状态用 `volatile` + 临界区/原子操作；临界区尽量短。
- DMA/异步回调必须说明缓冲区所有权与生命周期。

## 8. 自检

- [ ] 驱动不出现 HAL/寄存器/引脚/具体 `GPIO_TypeDef`
- [ ] 使用 BSP ID/句柄访问硬件
- [ ] 多实例状态在对象/句柄中；无共享可变全局
- [ ] 无 malloc/free；无递归
- [ ] 回调带 `p_ctx`；销毁前注销；ISR 只投递
- [ ] ops 表 `static const`；无用的多态不硬套
- [ ] `init` 失败回滚；`deinit` 幂等；对象初始化清零
- [ ] 所有 `err_t` 被检查或显式忽略；错误不被吞
- [ ] 参数/长度/超时/状态检查齐全
- [ ] 注释写清单位、并发/ISR 安全性、所有权
