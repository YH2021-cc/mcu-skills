# ThirdParty / 外部库接入规则

> `ThirdParty/` 放**别人写的、整体升级的库**：MultiButton、FreeRTOS、LVGL、FatFS、协议栈等。
> 自己写的可复用组件放 `Middleware/`；自己写的无硬件工具放 `Common/`。

## 判断标准

| 代码来源 | 放哪 |
| --- | --- |
| ST HAL/CMSIS | `Drivers/` |
| 自己写的板级代码 | `Port/` |
| 自己写的板外芯片驱动 | `Driver/` |
| 自己写的通用组件 | `Middleware/` |
| 自己写的无硬件工具 | `Common/` |
| 别人写的、会整体升级 | `ThirdParty/<库名>/` |

## 五条规则

1. **不改上游源码**：调参用库自带宏/配置；要改行为就写适配层。
2. **锁定版本**：记录 tag/commit/版本号（如 MultiButton v1.1.1）；升级整包替换。
3. **不扩散 include**：只有适配层可以 include 库头；其它模块只用适配层公开头。
4. **硬件依赖注入**：库需要读引脚/写总线时，由适配层包成函数指针/ops 传入；库本身保持零硬件依赖。
5. **明确调用上下文**：库的 tick/回调在哪个上下文跑必须写清；回调里做 Flash/阻塞时不能放 SysTick/中断。

## 示例：MultiButton

```
ThirdParty/multi_button/       # 上游源码 + LICENSE + 版本说明
App/app_key.c                  # 适配层：唯一 include multi_button.h 的地方
```

```c
static uint8_t key_pin_level(uint8_t id)
{
    (void)id;
    return port_key_read() ? 1U : 0U;   /* 硬件依赖由 Port 注入 */
}

button_init(&s_btn, key_pin_level, 1U, 0U);
button_attach(&s_btn, BTN_SINGLE_CLICK, on_click, 0);
button_start(&s_btn);
```

- `button_ticks()` 放 5ms 主循环/任务，**不能**放 SysTick（回调可能写 Flash）
- 事件回调只做轻量状态更新；重活回任务/主循环

## FreeRTOS / LVGL 的目录

- 推荐 `ThirdParty/FreeRTOS/`、`ThirdParty/lvgl/`
- 如果 CubeMX/Keil 固定生成 `Middleware/FreeRTOS`、`Middleware/lvgl`，可在约定书写明映射，仍遵守本规则（不改上游、锁版本、适配层 include 收敛）

## 自检

- [ ] 有 LICENSE/版本记录
- [ ] 上游源码未被修改
- [ ] 只有适配层 include 库头
- [ ] 硬件依赖通过 Port/函数指针注入
- [ ] tick/回调上下文明确，未在 SysTick/中断里做重活
- [ ] `ThirdParty/` 本身无 `HAL_`/`GPIO_PIN_`（适配层除外）
