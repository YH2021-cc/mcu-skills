# Common / 自写通用工具

> `Common/` 放**自己写的、无硬件依赖、无业务逻辑**的基础工具。
> 地位类似 libc：任何层都可以用，但它不能反过来依赖 App/Driver/Port/Middleware。

## 放什么

- 环形缓冲 `ringbuf`
- CRC/校验 `crc16`
- 字符串/数学/位操作工具
- 固定数组的排序/查找
- 简单的状态/错误码辅助（不含业务枚举）

## 不放什么

- 不放 HAL/CMSIS、寄存器、引脚
- 不放协议业务、设备驱动、任务
- 不放外部库（外部库放 `ThirdParty/`）
- 不放需要 `malloc` 的容器

## 目录模板

```
Common/
├── common_ringbuf.c/h
├── common_crc.c/h
└── common_util.c/h
```

## 规则

- 只依赖 `<stdint.h>` / `<stddef.h>` / `<stdbool.h>` 和 `Common` 自身
- 只使用调用方传入的缓冲/长度，不内部 `malloc`
- 所有函数返回明确状态；参数/边界检查写清楚
- 无全局可变状态；需要状态由调用方传对象
- 可单独在 PC 上编译测试（无 HAL 桩）

## 自检

- [ ] `Common/` 无 `HAL_`/`GPIO_`/`GPIO_PIN_`/`huart`
- [ ] 无业务语义（不写“抢答器/风扇/继电器”规则）
- [ ] 无 `malloc/free`
- [ ] 有 host 测试（ring buffer/CRC 至少各一个）
