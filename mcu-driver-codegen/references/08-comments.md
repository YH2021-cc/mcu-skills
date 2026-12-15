# 注释规范

> Doxygen 风格。原则：**说明意图与契约，不复述代码**。

## 1. 文件头

```c
/**
 * @file    can_comm.c
 * @brief   CAN 通信模块实现 —— 报文收发、过滤器配置与错误处理
 *
 * @details 本模块封装 bxCAN 外设，对上提供帧级收发接口，对下屏蔽寄存器细节。
 *          - 支持标准帧(11bit)与扩展帧(29bit)ID
 *          - 采用 FIFO0 接收 + 中断 + 环形缓冲
 *          - 发送使用邮箱轮询，TX 超时返回错误而非阻塞
 *
 * @note    依赖 HAL 库 CAN 驱动；需要在 CubeMX 中开启 CAN RX 与 CAN RX0 中断。
 * @see     接口定义见 can_comm.h
 *
 * @author  [作者]
 * @version 1.0.0
 * @date    2026-12-15
 * @copyright Copyright (c) 2026 [组织]
 */
```

- 文件头讲模块职责、依赖、边界、重要限制，不写“本文件实现了功能”。

## 2. 类型、宏、枚举

```c
/** @defgroup CAN_COMM_Status CAN 模块错误码
 *  @{ */
typedef enum {
    CAN_OK          = 0,    /**< 操作成功 */
    CAN_ERR_TIMEOUT = -1,   /**< 超时 */
    CAN_ERR_PARAM   = -2,   /**< 入参非法 */
} can_err_t;
/** @} */

/**
 * @brief 一帧 CAN 报文的逻辑描述
 * @note  id 的位布局/合法范围；is_ext 与位宽的关系
 */
typedef struct can_frame_s {
    uint32_t id;        /**< 报文 ID */
    uint8_t  dlc;       /**< 数据长度 0~8 */
    uint8_t  data[8];   /**< 数据域 */
} can_frame_t;

/** @brief 发送超时时间，单位 ms */
#define CAN_TX_TIMEOUT_MS 100U
```

- 枚举值/宏/成员写单位、范围、合法值、是否允许 NULL。
- 结构体成员注释行尾；复杂布局在类型上方补充 @note。

## 3. 函数头（实现/声明处）

```c
/**
 * @brief  发送一帧报文（阻塞直至入邮箱或超时）
 *
 * @param[in]  p_frame  待发帧，不可为 NULL；前 dlc 字节有效
 * @param[out] p_sent   可选输出，回写邮箱编号；传 NULL 表示忽略
 *
 * @retval ERR_OK          成功
 * @retval ERR_INVALID_PARAM 入参非法
 * @retval ERR_TIMEOUT     超时
 * @retval ERR_NOT_INIT    未初始化
 *
 * @note    该接口在临界区内关闭 TX 邮箱仲裁；关中断时间上限约 2us。
 * @warning 不可在 ISR 调用；调用前必须完成初始化。
 * @see     can_comm_init()
 */
err_t can_comm_send(const can_frame_t *p_frame, uint8_t *p_sent);
```

- 写清：参数方向、可空性、单位、范围、返回值、前置条件、后置条件。
- 标注线程安全/可重入/ISR 可否调用。
- 说明失败路径是否清理、是否有阻塞/临界区。
- 使用 `@retval` 列出每个错误码；不要只写“失败返回错误”。

## 4. 变量/静态状态

```c
/** @brief 模块已初始化标志。0=未初始化，1=已初始化。 */
static volatile uint8_t s_is_ready;

/** @brief 接收环形缓冲；写指针 ISR 维护，读指针任务维护。 */
static can_frame_t s_rx_ring[CAN_RX_FIFO_SIZE];
static volatile uint8_t s_rx_head; /**< 写索引(ISR) */
static volatile uint8_t s_rx_tail; /**< 读索引(任务) */

/** @brief 最近一次报文时间戳，单位 ms；供调试读取。 */
uint32_t g_can_last_rx_tick;
```

- 全局/静态/局部/成员都要说明作用；静态状态额外写并发/保护方式。
- 缓冲区写容量/长度/满策略。

## 5. 行内注释

- 写“为什么”“时序坑”“边界条件”“并发/临界区原因”，不写“i++”。
- 例：
  ```c
  /* 先读 SR 再读 DR；只读 DR 会清掉错误标志，导致错误状态丢失。 */
  /* 环形缓冲满时丢弃最旧帧：控制场景中新数据比完整历史重要。 */
  ```
- 复杂寄存器/协议字段要引用数据手册章节/文档号。

## 6. TODO/FIXME/注意

```c
/* TODO(v1.3): 增加 CAN FD 支持，当前仅处理经典 CAN */
/* FIXME: 多核场景下环形缓冲读写需要缓存一致性处理 */
/* NOTE: 禁止 malloc；此处使用静态缓冲区，容量上限见 ... */
```

- 带版本、原因、影响范围；主干不留未处理调试代码。
- 不要用 TODO 掩盖未完成的安全/边界检查。

## 7. 自检

- [ ] 文件头有职责/依赖/边界
- [ ] 公共函数有契约注释（参数/返回/线程/ISR/前置）
- [ ] 变量和结构体成员有单位/范围/生命周期/并发说明
- [ ] 行内解释“为什么”，不复述代码
- [ ] 错误码、失败清理、超时行为写清
- [ ] 关键寄存器/协议/时序引用手册/文档
- [ ] 没有过时注释、没有 TODO/FIXME 遗留调试代码
