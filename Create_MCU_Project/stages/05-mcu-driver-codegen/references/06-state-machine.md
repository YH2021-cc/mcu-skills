# 状态机设计规则

> 综合 `代码生成.md` 指定的三篇状态机资料与本地 `E:\信盈达\MCU学习\学习笔记\状态机.md` 整理。

## 1. 写代码前先画状态图

必须列出：

- 所有状态（State）
- 所有事件（Event）
- 状态转换（Transition）
- 每个状态的进入/退出/运行动作
- 初始状态、超时/错误/非法输入的失败路径
- 哪些是状态，哪些只是布尔标志

> 画图确认状态后再写代码；不要先写 switch 再补状态。

## 2. 选择实现方式

| 场景 | 推荐实现 |
| --- | --- |
| 2～3 个简单状态、事件少、动作简单 | `enum + switch` |
| 状态/事件较多、跳转规则密集、需要可配置 | 转移表（线性表或二维表） |
| 每个状态动作复杂、需要独立状态数据 | 状态 ops 表/状态对象 |
| 存在父子状态、公共异常/超时/复位逻辑 | 分层状态机 HSM |
| 高频硬实时、简单位判断 | 直接条件/switch，不硬套状态模式 |

**不是所有变化都要变成状态**：静音、使能等正交标志用 `bool`，不要把所有东西塞进状态枚举导致状态爆炸。

## 3. enum + switch（简单场景）

```c
typedef enum {
    APP_STATE_IDLE = 0,
    APP_STATE_RUN,
    APP_STATE_FAULT,
    APP_STATE_COUNT
} app_state_t;

typedef enum {
    APP_EVT_START = 0,
    APP_EVT_STOP,
    APP_EVT_TIMEOUT,
    APP_EVT_FAULT,
    APP_EVT_COUNT
} app_event_t;
```

- 所有 `switch` 必须有 `default`，进入安全态/返回错误。
- 每个 `case` 明确 `break`/`return`；需要 fallthrough 时写注释。
- 事件越界、状态越界、非法转换要拒绝并记录。

## 4. 表驱动状态机（复杂规则）

```c
typedef struct {
    app_state_t  current;
    app_event_t  event;
    app_state_t  next;
    void (*p_action)(app_fsm_t *p_fsm);
} app_transition_t;

static const app_transition_t g_transition_table[] = {
    { APP_STATE_IDLE, APP_EVT_START,   APP_STATE_RUN,   NULL },
    { APP_STATE_RUN,  APP_EVT_TIMEOUT, APP_STATE_FAULT, on_timeout },
    /* ... */
};
```

- 查表逻辑集中在一个引擎里；业务只维护表。
- 表是 `static const`；动作函数可以是 `NULL`。
- 每个表项/二维表必须配 `default`/越界检查；状态/事件枚举数量与表维度用 `_Static_assert` 或编译期检查。
- 二维表适合 O(1) 查表；动作表可选。
- 表中无匹配时是“忽略/错误/进安全态”，必须明确策略。

## 5. 函数指针状态机（每状态动作复杂）

每个状态有入口/运行/退出；状态机有两个字段：当前状态、下一个待切换状态。

- **分离 current 和 next**，避免在 OnEntry/OnExit 内递归切换导致栈溢出。
- **禁止在 OnEntry/OnExit 里立即切换**：只调用请求切换，由主循环下一轮执行。
- 所有函数指针判空。
- 状态机运行入口每轮先处理 pending transition，再处理当前状态事件/运行逻辑。
- 状态切换日志记录 `from -> to (event)`；资源受限时可写环形缓冲。

```c
typedef struct app_fsm app_fsm_t;
typedef struct app_state app_state_t;

struct app_state {
    const char *name;
    void (*on_entry)(app_fsm_t *p_fsm);
    void (*on_run)(app_fsm_t *p_fsm, app_event_t event);
    void (*on_exit)(app_fsm_t *p_fsm);
};
```

## 6. HSM（分层状态机）

- 父状态保存公共处理：超时、错误、复位、电源管理；子状态处理差异。
- 事件从当前最深子状态向上冒泡到父状态。
- 进入/退出时按层级逐层执行。
- 适合协议解析、AT 指令、电机启停/故障、UI 菜单、BMS 等复杂层级。
- 简单逻辑不要上 HSM；层级深会增加调试难度。

## 7. 事件队列（强制）

不要用一个全局事件变量承接异步事件（中断可能覆盖）。使用固定容量事件队列：

- 中断/回调 → `queue_push` 入队（满：丢弃策略明确/计数）。
- 主循环/任务 → 逐个 `queue_pop` 并派发。
- 队列容量、满策略、丢弃计数写进配置/注释。
- 单生产者单消费者时，head/tail 各自 `volatile`，索引用掩码/取模；容量 2 的幂优先。
- 多消费者时需临界区或使用 RTOS 队列。

## 8. 状态爆炸与调试

- 状态太多：拆分状态机（一个模块一个状态机）；用子状态机；区分状态与布尔标志。
- 调试：记录最近 N 次状态转换；资源受限用环形缓冲；日志开关可裁剪。
- 状态转换必须有可观察性：至少能回答“为什么进入这个状态”。

## 9. 自检

- [ ] 写代码前有状态图/状态/事件/转换清单
- [ ] 选择的实现方式与复杂度匹配（不硬套/不爆炸）
- [ ] `switch` 有 `default` 且失败安全
- [ ] 入口/退出里没有立即切换
- [ ] 事件走队列，不用单个全局变量接异步事件
- [ ] 中断只入队/置标志；主循环串行处理
- [ ] 状态/事件/转换越界有保护
- [ ] 超时/故障/非法输入有明确下一状态
- [ ] 状态日志可裁剪、可调试
