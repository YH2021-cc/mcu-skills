# 统一错误码

> 依据 `E:\信盈达\MCU学习\学习笔记\统一错误码.md`，按新工程的 `err_t` 命名、公共头不依赖 HAL、补充外设错误区间整理。模板见 `assets/err.h`、`assets/err.c`；生成后放 `common/err.h`、`common/err.c`。`common` 是不依赖任何层的公共基础。

## 1. 约定

- 类型统一为 `err_t`；`ERR_OK == 0`，错误为负数。
- 所有可失败函数返回 `err_t`；禁止裸 `int/-1`/`bool` 混用。
- 默认 ASCII 字符串与错误码一一对应，`err_to_str()` 用于日志（可裁剪大小）。
- **`common/err.h` 不 include HAL/StdPeriph**；厂商状态在 BSP 内部映射为 `err_t`。所有层 include `common/err.h`，包括 BSP 公共头；`common` 不得反向 include 任何上层。
- 错误码按模块分段，新增错误码要选未使用区间并更新 `err_to_str()`。

## 2. 错误区间

| 区间 | 模块 |
| --- | --- |
| `0` | 成功 |
| `-1 ~ -99` | 通用错误 |
| `-100 ~ -129` | UART/RS485 |
| `-130 ~ -149` | I2C |
| `-150 ~ -169` | SPI |
| `-170 ~ -189` | CAN |
| `-200 ~ -249` | Flash/EEPROM |
| `-250 ~ -299` | 协议/Modbus |
| `-300 ~ -349` | GPIO/ADC/PWM/定时器/DMA/EXTI |

## 3. 通用错误（示例）

```c
typedef enum {
    ERR_OK = 0,
    ERR_GENERAL = -1,
    ERR_TIMEOUT = -2,
    ERR_BUSY = -3,
    ERR_NO_MEM = -4,
    ERR_NO_RESOURCE = -5,
    ERR_NOT_INIT = -6,
    ERR_INVALID_STATE = -7,
    ERR_NOT_SUPPORT = -8,
    ERR_NOT_IMPLEMENT = -9,
    ERR_INVALID_PARAM = -10,
    ERR_NULL_PTR = -11,
    ERR_INVALID_DATA = -12,
    ERR_OUT_OF_RANGE = -13,
    ERR_FORBIDDEN = -14,
    ERR_ABORTED = -15,
    ERR_OVERFLOW = -16,
    ERR_UNDERFLOW = -17,
    ERR_CRC = -18,
    ERR_NOT_READY = -19,
    ERR_ALREADY_INIT = -20,
    ERR_IO = -21,
    ERR_QUEUE_FULL = -22,
    ERR_QUEUE_EMPTY = -23,
    ERR_LOCKED = -24,
} err_t;
```

- 调用方判断 `if (err != ERR_OK)`；不要 `if (err)`。
- 可失败函数每个错误码都要有语义；不要所有失败都返回 `ERR_GENERAL`。
- 错误必须传播/记录；不得吞根因；跨层不要泄漏 HAL 状态码。

## 4. BSP 映射厂商状态

BSP 实现内部可以这样映射（公共头不出现 HAL 类型）：

```c
static err_t bsp_hal_status_to_err(int hal_status)
{
    switch (hal_status) {
        case 0:  return ERR_OK;   /* 具体值按 HAL/Std 枚举定义适配 */
        case 1:  return ERR_BUSY;
        case 2:  return ERR_TIMEOUT;
        default: return ERR_GENERAL;
    }
}
```

- STM32 HAL 工程使用 `HAL_StatusTypeDef` 内部映射；
- 标准库/寄存器工程按自身返回值映射；
- 公共 API 一律 `err_t`。

## 5. 使用规则

1. 每个返回 `err_t` 的调用必须检查；显式忽略写 `(void)func()` 并注释原因。
2. 失败路径释放与成功路径对称：解锁、复位外设、释放借用缓冲、恢复中断。
3. 参数校验先于业务/硬件访问；非法参数返回 `ERR_INVALID_PARAM`/`ERR_NULL_PTR`。
4. 未初始化调用返回 `ERR_NOT_INIT`；重复初始化按接口约定返回 `ERR_ALREADY_INIT` 或幂等成功（注释写清）。
5. 队列满、缓冲区溢出、越界、CRC、超时等要有专门错误码。
6. 错误码不能当控制流滥用；可恢复状态用状态机/返回值，不要用错误码代替状态。

## 6. 自检

- [ ] `common/err.h` 不 include HAL/寄存器/上层；`common` 无反向依赖
- [ ] 公共 API 只返回 `err_t`
- [ ] 所有可失败调用都被检查/显式忽略
- [ ] 错误码名称/区间不冲突；`err_to_str()` 覆盖
- [ ] 失败路径清理与成功路径对称
- [ ] 没有 `if (err)` 误用、没有 `ERR_OK` 与非零语义混用
- [ ] BSP 内部映射了 HAL/Std 状态，不向上泄漏
