# 事件总线（发布 / 订阅）——按需使用

## 一、什么时候用

| 适合 | 不适合 |
| --- | --- |
| 跨模块、一对多通知 | 模块内部强顺序调用 |
| 发布方不需要知道接收方 | 需要即时返回值 |
| 只通报"发生了什么" | 需要阻塞等待结果 |
| 新增订阅方不想改发布方 | 硬实时最短路径 |

> 简单项目（如 8 路抢答器）模块少、调用链短，App 服务直接调用即可；不要为了"解耦"硬加事件总线。

## 二、事件契约

```c
typedef enum {
    EVT_KEY_CLICK = 0,   /* 按键确认按下 */
    EVT_KEY_LONG,        /* 按键长按 */
    EVT_FAULT            /* 故障 */
} event_id_t;

struct event {
    event_id_t id;       /* 事件类型 */
    uint32_t param;      /* 附带参数，如故障码/键号，不用填 0 */
};
```

规则：

- 一个事件一个清晰语义，不复用成多重含义
- 尽量发布**事实**（`EVT_KEY_PRESSED`），不发布"请执行某内部步骤"
- 事件号、参数含义写进头文件/文档
- 不用事件传大块数据；传 ID/描述符，数据放共享缓冲或队列

## 三、接口

```c
typedef void (*event_handler_t)(const struct event *p_event, void *p_user);

port_status_t event_bus_init(void);
port_status_t event_subscribe(event_id_t id, event_handler_t handler, void *p_user);
port_status_t event_publish(const struct event *p_event);          /* 任务上下文 */
port_status_t event_publish_from_isr(const struct event *p_event); /* 中断上下文 */
port_status_t event_dispatch(void);                                /* 裸机主循环/RTOS 任务 */
```

- 订阅表静态数组，固定最大订阅数，不 malloc
- 通道只负责匹配/投递，不写业务
- 订阅/取消订阅在初始化阶段完成，运行期不频繁增删

## 四、同步 vs 异步

| 方式 | 实现 | 优点 | 风险 |
| --- | --- | --- | --- |
| 同步 | `publish` 里直接调回调 | 简单、延迟低 | 回调占用发布者时间；ISR 里发布会把业务跑进中断 |
| 异步 | `publish` 入队，`dispatch` 分发 | ISR 安全、削峰 | 需要队列深度/丢弃策略；调试变间接 |

**中断里只用异步**：

```c
void USART1_IRQHandler(void)
{
    struct event ev = { .id = EVT_UART_RX, .param = 0U };
    (void)event_publish_from_isr(&ev);   /* 只入队，不解析 */
}
```

## 五、队列与背压

- 队列深度按"最坏事件突发"估，不拍脑袋
- 队列满时明确策略：丢弃最旧/丢弃最新/计数告警/限流
- 关键事件（故障/急停）不能丢；可用独立高优先级队列或直接置标志
- 记录 `drop_count`，便于联调

## 六、常见坑

| 坑 | 处理 |
| --- | --- |
| 事件风暴（A→B→A） | 限制转发层级；事件只通报事实，不互相触发循环 |
| 回调里做重活 | 回调只更新状态/发下一级事件，耗时工作回任务 |
| ISR 同步发布 | 改 `publish_from_isr` + 队列 |
| 事件号乱飞 | 集中定义 `event_id_t`，一个语义一个号 |
| 隐式依赖 | 文档写清"谁发布、谁订阅、何时" |
| 队列满静默丢 | 计数/告警/限流，写进内存预算 |

## 七、裸机 vs RTOS

- **裸机**：`event_publish` 入环形缓冲；主循环 `event_dispatch()` 每圈取一个/一批
- **RTOS**：`event_publish` 发 Queue；`EventTask` 阻塞在队列上，收一个分发一个
- 队列/环形缓冲大小进 `Docs/memory-budget.md`

## 八、自检

- [ ] 只在跨模块/一对多/只通知事实时使用
- [ ] 事件号/参数语义单一，集中定义
- [ ] ISR 只用 `publish_from_isr`，不跑业务
- [ ] 队列深度/满策略/丢弃计数明确
- [ ] 回调轻量，不做长耗时
- [ ] 无事件环路
- [ ] 简单项目没有强行引入
