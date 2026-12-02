# GUI 集成指南（LVGL 为主）

## 〇、先确认 UI 来源（生成前必问）

选完 GUI 框架后，必须问用户：**UI 是你提供，还是我按业务功能生成？**

| 来源 | 流程 | 验收 |
| --- | --- | --- |
| **用户提供** | 收集设计稿/截图/已有工程 → 列出"屏幕 → 控件 → 数据来源 → 操作"映射 → 按图实现 | 布局、文案、颜色与设计一致；控件可操作 |
| **AI 按业务生成** | 从功能拆解提炼界面清单（主页/设置/告警/调试）→ 用户确认屏数与每屏内容 → 再生成 | 每屏能显示约定数据、能完成约定操作 |

**AI 生成前的界面清单模板**：

| 屏 | 用途 | 显示数据 | 可操作 | 数据来源 |
| --- | --- | --- | --- | --- |
| 主页 | 实时状态 | 温度/湿度/模式 | 无 | `app_tem_get`/`app_control` |
| 设置 | 阈值设置 | 当前阈值 | 加/减/保存 | `app_config`/`app_control` |
| 告警 | 故障提示 | 故障码/提示 | 静音/返回 | `app_status` |

**用户提供时**：不要臆造布局与文案；缺的图标/字体先问用户要，不能编造。

## 一、LVGL 移植清单

| 文件/项 | 作用 | 生成方式 |
| --- | --- | --- |
| `lv_conf.h` | 配置（色深、显存、字体、tick、日志） | 只给关键项，不整份重写 |
| `lv_port_disp.c/h` | 显示驱动：buffer + flush_cb | 生成模板，按屏接口补 |
| `lv_port_indev.c/h` | 输入驱动：触摸/按键/编码器 | 有输入设备才生成 |
| `lv_tick_inc(1)` | 1ms tick | 放 SysTick 或定时器中断 |
| `lv_timer_handler()` | 刷新与动画 | 主循环或 UI 任务周期调用 |
| `UI/ui_init.c` | 初始化 + 首屏 | 生成 |
| `UI/ui_<screen>.c/h` | 一屏一文件 | 生成 |

## 二、lv_conf.h 关键项

| 宏 | 建议 | 说明 |
| --- | --- | --- |
| `LV_COLOR_DEPTH` | 16（RGB565） | 与屏一致 |
| `LV_MEM_SIZE` | 32KB 起 | 对象多就加大 |
| `LV_DISP_DEF_REFR_PERIOD` | 30ms | 刷新周期 |
| `LV_USE_LOG` | 调试期 1 | 正式版关 |
| `LV_TICK_CUSTOM` | 0（用 lv_tick_inc） | 也可接 SysTick 计数 |
| 字体 | 只开用到的字号 | 大字体吃 Flash |

## 三、显示驱动要点

```c
/* flush_cb：把 LVGL 画好的区域送到屏 */
static void disp_flush(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p)
{
    /* 设置窗口 → 发送像素 → 发送完成回调里 lv_disp_flush_ready(drv) */
    LCD_SetWindow(area->x1, area->y1, area->x2, area->y2);
    LCD_SendPixels((uint8_t *)color_p, lv_area_get_size(area) * 2);
    /* 若用 DMA：在 DMA 完成中断里调用 lv_disp_flush_ready(drv) */
    lv_disp_flush_ready(drv);
}
```

- 缓冲：单缓冲 ≥ 屏 1/10；双缓冲更流畅但吃 RAM（F103C8T6 只有 20KB）
- SPI 屏：DMA + 局部刷新；别在 flush 里死等
- 屏初始化（复位、初始化序列）放 `LCD_Init()`，不要放 flush

## 四、输入驱动要点

- 触摸：`read_cb` 返回按下/坐标；I2C 触摸芯片（如 CST816）
- 按键/编码器：`read_cb` 里读 GPIO，做消抖
- 没有输入就不注册 indev

## 五、任务与线程安全

**裸机**：主循环里 `lv_timer_handler()` + `lv_tick_inc` 由 SysTick 提供。

**RTOS**：

```
TaskUI（低优先级，10ms 周期）:
  lv_tick_inc(10) 或由 SysTick 中断做
  lv_timer_handler()
```

- LVGL 对象**只在 UI 任务**创建/删除/修改
- 其他任务要更新界面：发消息/队列给 UI 任务，由 UI 任务调 `lv_label_set_text`
- 若必须跨任务调用（临时方案），用互斥包住 `lv_*` 调用，并确保 tick 中断安全
- 不要在中断里调 LVGL API

## 六、屏幕文件模板

`UI/ui_home.c`：

```c
/**
 * @file  ui_home.c
 * @brief 主页界面
 */
#include "ui_home.h"
#include "lvgl.h"

static lv_obj_t *s_p_label_temp;   /* 温度标签对象指针 */
static lv_obj_t *s_p_label_humi;   /* 湿度标签对象指针 */

void ui_home_create(void)
{
    lv_obj_t *p_scr = lv_obj_create(NULL);   /* 主页屏幕对象指针 */
    s_p_label_temp = lv_label_create(p_scr);
    lv_label_set_text(s_p_label_temp, "Temp: --.-C");
    lv_obj_align(s_p_label_temp, LV_ALIGN_TOP_LEFT, 8, 8);

    s_p_label_humi = lv_label_create(p_scr);
    lv_label_set_text(s_p_label_humi, "Humi: --.-%");
    lv_obj_align(s_p_label_humi, LV_ALIGN_TOP_LEFT, 8, 32);

    lv_scr_load(p_scr);
}

void ui_home_update(float temp_c, float humi_pct)
{
    char buf[24];   /* 格式化缓存 */
    lv_snprintf(buf, sizeof(buf), "Temp: %.1fC", temp_c);
    lv_label_set_text(s_p_label_temp, buf);
    lv_snprintf(buf, sizeof(buf), "Humi: %.1f%%", humi_pct);
    lv_label_set_text(s_p_label_humi, buf);
}
```

## 七、内存与性能（F103C8T6 注意）

- RAM 20KB：LVGL 对象 + 显存要精打细算，建议单缓冲小尺寸
- Flash 64KB：字体只留必要字号；图片用外置或省略
- 刷新率 20～30fps 足够，别追求高帧率
- 界面简单时优先用 OLED + 自绘，不一定上 LVGL

## 八、其他 GUI

| 库 | 说明 |
| --- | --- |
| emWin | 商业库，只给对接桩（`GUI_Init`、`GUI_DispString`）与目录约定，不复制源码 |
| TouchGFX | 依赖 CubeMX 生成，给"如何接入业务数据"的说明 |
| 自绘 | 用 OLED/点阵，直接按像素写，不需要 GUI 框架 |

## 九、自检

- [ ] `lv_init()` 在显示/输入注册前调用
- [ ] tick 每 1ms 递增
- [ ] flush 里有 `lv_disp_flush_ready`
- [ ] 缓冲大小与 RAM 匹配
- [ ] LVGL 只在 UI 任务/主循环操作
- [ ] 字体/图片资源已加入构建
- [ ] 界面文字无乱码（字体含对应字符）
