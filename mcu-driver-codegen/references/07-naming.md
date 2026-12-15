# 命名规范

> 依据 `代码生成.md` 的“命名”章节整理。核心原则：**见名知意 + 全局一致 + 作用域前缀**。新生成代码按本规范；已有项目如风格不同，先问是否迁移。

## 1. 总体风格

| 元素 | 风格 | 示例 |
| --- | --- | --- |
| 文件、函数、变量 | 小写 + 下划线（snake_case） | `can_comm_send()`、`rx_head` |
| 类型（结构体/枚举/typedef） | snake_case + `_t` | `can_frame_t`、`sensor_ops_t` |
| 宏/常量/枚举值 | 全大写 + 下划线 | `CAN_TX_TIMEOUT_MS`、`CAN_MODE_NORMAL` |
| 模块前缀 | 每模块统一短前缀 | `can_comm_`、`sht30_`、`bsp_uart_` |

模块前缀贯穿所有对外符号，避免多厂商驱动/多模块符号冲突。

## 2. 文件

- 一个 `.c` 对应一个同名 `.h`。
- 文件命名 `snake_case`；特殊启动/中断文件沿用工具生成名（`stm32f1xx_it.c`）。
- 头文件保护宏：`路径_文件名大写`，如 `DRIVERS_CAN_COMM_H`；结尾注释回显宏名。
- 不使用 `__XXX_H__` 这类保留标识符作为新头文件保护宏。

## 3. 函数

```c
err_t can_comm_init(const can_config_t *p_cfg);
err_t can_comm_send(const can_frame_t *p_frame, uint8_t *p_sent);
err_t can_comm_recv(can_frame_t *p_frame, uint32_t timeout_ms);
void  can_comm_deinit(void);

bool  can_comm_is_ready(void);
uint32_t sht30_get_temperature_x100(void);
void  sht30_set_oversample(uint8_t os);
void  CAN1_RX0_IRQHandler(void);  /* 必须与启动文件向量表一致 */
```

- 动词/动词短语；返回状态统一 `err_t`（`ERR_OK=0`，负数错误）。
- `is_/has_/can_` 返回 `bool`。
- 读单个量 `get_`；设置 `set_`；单位/量纲进名字：`_ms`、`_us`、`_x100`、`_cnt`。
- 无参数写 `(void)`，不写 `()`。
- ISR 名称必须严格匹配向量表，不能自创。
- 内部 `static` 函数可不带模块前缀，但同一文件内保持一致。

## 4. 变量

```c
/* 全局：g_ 前缀 */
uint32_t g_can_last_rx_tick;       /* 单位 ms */

/* 文件级 static：s_ 前缀 */
static volatile uint8_t s_is_ready;
static can_frame_t      s_rx_ring[CAN_RX_FIFO_SIZE];
static volatile uint8_t s_rx_head; /* ISR 维护 */
static volatile uint8_t s_rx_tail; /* 任务维护 */

/* 局部：不加作用域前缀；循环用 i/j/k */
uint16_t crc;
uint8_t  next;

/* const：含义靠类型表达；常量表可用 k_ 或全大写，团队统一 */
static const sensor_ops_t k_ops[] = { ... };
```

- 全局 `g_`、文件级 `s_`、局部短名；不要用类型匈牙利（`u32Tick`）。
- bool 用 `is/has/can/need` 等谓词。
- 全局/静态变量必须注释作用、单位、生命周期、并发保护。
- 禁止无意义命名（`tmp2`、`data1`）、拼音、未统一缩写；缩写词表（`cfg`/`buf`/`len`/`cnt`/`idx`/`msg`/`tick`）统一。

## 5. 类型

```c
typedef struct can_frame_s {
    uint32_t id;
    uint8_t  dlc;
    uint8_t  data[8];
} can_frame_t;

typedef struct can_handle_s can_handle_t;  /* 不透明句柄 */

typedef enum {
    CAN_MODE_LOOPBACK = 0,
    CAN_MODE_SILENT,
    CAN_MODE_NORMAL
} can_mode_t;

typedef struct sensor_ops_s {
    err_t (*read)(struct sensor_s *p_dev, uint8_t *p_buf, uint16_t len);
    err_t (*write)(struct sensor_s *p_dev, const uint8_t *p_buf, uint16_t len);
} sensor_ops_t;
```

- 结构体 tag 用 `_s`，typedef 用 `_t`；两者同名前缀便于前向声明。
- 枚举类型 `_t`；枚举值全大写 + 模块前缀，避免污染全局命名空间。
- 不透明句柄只暴露 `typedef struct xxx_s xxx_t;`。
- `_t` 是 POSIX 保留后缀；项目内统一，不要混用 `_t`/`_e`/`_TypeDef` 多套风格。

## 6. 指针与所有权

- 普通指针 `p_`：`can_frame_t *p_frame`、`const char *p_name`。
- 出参：`out_`/`p_out`；输入输出：`io_`；只读借用：`const *` + 语义名。
- 成员指针区分所有权：
  - `own_`：本对象拥有，负责释放/归还；
  - 无 `own_`（`user_data`/`parent`/`io` 等）：借用，注释说明生命周期；
  - 缓冲指针旁必须有 `len`/`cap`。
- 回调成员 `_cb`/`_handler`/`on_xxx`；操作表成员用动词。
- 返回 owning 对象的函数用 `create`/`alloc`（需 destroy/free）；返回借用对象用 `get`。
- 二级指针 `pp_` 或 `p_p_` 统一一种。
- 解引用前检查 NULL；函数指针调用前判空。

## 7. 宏与常量

```c
#define CAN_FRAME_STD_MAX_ID 0x7FFU
#define CAN_BTR_SJW_POS      24U
#define CAN_BTR_SJW_MSK      (3U << CAN_BTR_SJW_POS)
#define ARRAY_SIZE(a)        (sizeof(a) / sizeof((a)[0]))
```

- 宏全大写，带参数宏参数加括号，内部括号完整。
- 整数常量加 `U`/`UL`；移位/掩码用 `_POS`/`_MSK`。
- 编译开关用 `APP_USE_`、`BSP_USE_`、`USE_`、`CFG_` 前缀。
- 禁止魔法数字：超时、寄存器位、量程系数、引脚号都要具名/配置化。
- 避免与标准库/编译器保留标识符冲突（`_`/`__` 开头、`is*`/`to*` 标准库函数名）。

## 8. 命名一致性

- 同一概念只用一种词（`recv`/`rx`/`receive` 选一个）。
- 模块前缀、`_s`/`_t`、`g_`/`s_`、`p_`/`own_` 策略写入 `docs/coding_standard.md`。
- 生成代码后全文搜索核对；禁止一处 `err_t`、一处 `ERR_t` 混用。
- 生成代码优先沿用已有项目的命名习惯；若要迁移，先说明影响范围并征得确认。
