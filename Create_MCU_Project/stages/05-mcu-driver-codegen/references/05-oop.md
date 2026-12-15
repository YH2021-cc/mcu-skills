# C 面向对象（OOP）规则

> 依据 `代码生成.md` 指定的两份 OOP 文档与微信文章《嵌入式架构师必修：用 struct 和 void* 构建可扩展的对象系统》（含付费部分）整理：`E:\51\1\嵌入式C面向对象_视频总结.md`、`F:\MCU项目架构\兆鸣嵌入式-C语言面向对象编程·嵌入式实战-内容总结.md`。

## 1. 先决定“要不要抽象”

使用 OOP 前先问：

1. 有没有 ≥2 个同类实例需要共存？
2. 有没有可替换的多实现（换板/换芯片/仿真/测试替身）？
3. 有没有明确的变化点，需要隔离？
4. 会不会需要 PC 测试/Mock？
5. 是否需要清晰生命周期/所有权？
6. 这层抽象是否隐藏了真正的硬件差异（例如 Flash 擦除约束）？
7. 多出的 Flash/RAM 和热路径开销能否接受？
8. 纯函数、普通结构体、switch 是否已经够清楚？

**不需要 OOP 的情况**：单实例、单一实现、硬件物理唯一、逻辑极简、硬实时最短路径。直接调用或普通函数即可，**不要为了模式而模式**。

### 1.1 C 中 OOP 的三支柱与依赖倒置

OOP 是一种设计思想，不是 C++ 的语法专利；C 用 `struct` + 函数指针同样可以实现。

| 支柱 | C 中实现 | 说明 |
| --- | --- | --- |
| 封装 | `struct` + `.h/.c` + `static` / 不透明句柄 | 数据与行为绑定；内部细节隐藏 |
| 继承 | 基类结构体作为派生结构体首成员 | 首成员偏移 0；只有必要时用一层 base |
| 多态 | 函数指针 / `ops` 表 + `ctx` | 上层调用同一接口，运行时/链接期绑定具体实现 |

**依赖倒置**：

- 业务层依赖“显示/读写/存储”的能力接口，不依赖具体 `LCD`/`OLED`/`EINK` 驱动。
- 换屏幕/换传感器/换芯片只换实现/绑定处，业务层不跟着改。
- 错误示范：业务代码写 `if (screen_type == LCD) LCD_DrawPoint(...); else if (OLED) ...`；正确做法是 `display_ops_t`/`stream_ops_t` 或统一 `display_draw_point()`，具体屏幕差异封装在驱动/ops。
- 接口也可以统一不同传输：`IStream` 的 `read/write/ioctl` 可让 UART、TCP、文件等以同一种方式被调用；本 skill 中对应 `stream_ops_t`/`ops_t` 抽象。
- 但不要把所有硬件都强压成同一接口：如果差异会影响数据正确性（如 Flash 擦除/页边界），要暴露几何/能力或分多层，不要把差异藏起来。

## 2. 封装与多实例

- 多实例：把随设备走的状态打包进结构体，每个函数第一参数是对象指针（`self`/`dev`/`p_dev`）。
- C 没有隐藏的 `this`；显式 `struct xxx *p_self` 就是 `this`。
- 同类实例共享同一份代码，只有数据各自一份；不要把函数代码按实例复制。
- 文件级 `static` 只控制链接属性，不是结构体成员的 private。
- 需要隐藏内部布局时用不透明句柄：头文件只留前向声明/typedef，完整定义放 `.c`。
- 不透明对象在禁止 malloc 时的分配方式：
  1. 模块内部静态对象池，返回池中指针；
  2. 枚举 ID 句柄（模块内部查表）；
  3. 调用方提供对齐的静态存储槽；
  4. 编译期静态定义宏/对象。
- 静态池要检查耗尽、重复释放、陈旧句柄；释放/复用前清零；可用 32 位代次（index + generation）防 ABA。

## 3. 生命周期（没有自动构造/析构）

- 区分 **Create/Destroy**（内存存储期）和 **Init/Deinit**（逻辑资源配对）。
- `init` 失败按 **LIFO 逆序**回滚：最后申请的先释放/关闭，先停止中断/DMA 再释放缓冲。
- `deinit` 必须幂等；重复调用安全；先停硬件/中断/DMA，再回收缓冲。
- 调用方对象先 `= {0}`；`init` 内部再 `memset` 清零，防止随机状态被当成已初始化。
- 对象要有明确状态（未初始化/就绪/关闭）；未初始化调用返回 `ERR_NOT_INIT`。
- 简单常驻外设若不需要 deinit，要在接口注释明确“单次常驻，不可反复初始化”。

## 4. 函数指针、回调与上下文

- 回调签名必须带 `void *p_ctx`（或 `void *user_data`），让同一函数服务多实例。
- 注册时把“函数指针 + ctx”成对保存；调用前判空；销毁前先注销。
- 明确回调上下文：ISR、任务、主循环；ISR 中禁止阻塞/长循环/加锁。
- 不要将函数指针强转为 `void *`；C99 不保证两者宽度/调用约定一致。
- 函数指针类型先用 `typedef` 起名字，避免参数列表过长。

## 5. ops 操作表

- 多实现/运行期切换时，抽 `typedef struct xxx_ops_s { ... } xxx_ops_t;`。
- 实现表为 `static const xxx_ops_t g_xxx_ops = { ... };`，放只读段；各实例共享。
- 实例中只存 `const xxx_ops_t *ops`，不每个实例复制函数表。
- 公共包装函数做三连检查：设备非空？ops 非空？所需成员非空？失败返回 `ERR_NOT_INIT`/`ERR_NOT_SUPPORT`。
- 可选操作可以填 `NULL` 或默认桩；团队内统一。
- 不要直接裸调 `p_dev->ops->write()`；通过统一包装函数。
- 单一实现不需要 ops；避免“点一个 LED 走四五层函数指针”。
- 抽象前先确认没有掩盖硬件差异（如 SD 卡与 NOR Flash 的擦除/页边界差异）。

## 6. 继承、组合与 container_of

- 优先组合/委托，不要搭深继承树；常见一层公共 base。文章演示的 `Shape -> Rectangle -> Square` 三层首成员继承说明 C 可以做到，但只在类型层次真实稳定、复用收益明确时使用，并逐层验证首成员和内存布局。
- 模拟继承：base 必须是派生结构第一个成员；ISO C 保证首成员偏移 0；多层继承时每层都遵守同一规则。
- 向上转型用 `&obj.base`，不要依赖强制转换。
- 向下转型必须校验哨兵：`if (base->ops != &g_xxx_ops) return NULL;`。
- `container_of` 必须用 `offsetof`，不能用 `sizeof` 手工累加；检查空指针、生命周期、GNU 扩展。
- 回调上下文优先用 `void *ctx` 传外层对象；小项目不强行套侵入式链表 + container_of。
- 生命周期：初始化先外部依赖→内部组件→控制器；销毁严格逆序；严禁循环拥有。
- 纯计算/无持久状态的逻辑写成纯函数，不必对象化。

## 7. 所有权

跨模块传指针必须明确三选一，并写进接口注释：

1. **borrowed**：仅本次同步调用期间借用，返回前用完；不保存、不释放。
2. **deep copy**：接口内部立即复制，调用后原缓冲可释放。
3. **transferred**：所有权移交，通常用二级指针并在成功后把调用方指针置 NULL。

- 异步/DMA 接口不能借用栈缓冲；缓冲区必须活到传输完成。
- 缓冲区指针配长度/容量；容量不足返回 `ERR_NO_MEM`/`ERR_OUT_OF_RANGE`，不要越界写。
- 引用计数在 MCU 少用；优先“单所有权 + 静态池”。

## 8. 并发与 ISR

- **封装 ≠ 线程安全**；可重入（不同实例互不影响）也不等于线程安全（同一实例并发）。
- 不要假设“在方法内加一把锁”就解决复合事务；跨调用的事务需要由所有者串行化。
- 多任务共享慢速/复杂外设：**单一所有者任务 + 消息队列**，其它任务按值投递命令。
- ISR 中只做硬读写 + `FromISR` 投递/通知；不阻塞、不 printf、不拿 mutex。
- 共享多字节量用 `volatile` + 临界区/原子；临界区尽可能短。
- 对象销毁三步：停外设/中断/DMA → 确认最后一次 ISR 退出 → 所有者任务里 deinit。
- 头文件标注线程安全/ISR 安全/仅某任务调用。

## 9. 测试替身

- 不在业务源码里塞 `#ifdef TEST` 或假数据分支。
- 通过接口/ops 注入或链接期替换驱动；业务源码在 PC 与目标上保持一致。
- Stub：固定返回；Fake：按剧本返回状态；Mock：记录并断言调用次数/参数。
- PC 单测能覆盖状态机/协议/边界，但测不出电气时序；上板仍需示波器/日志验证。

## 10. 设计模式

- Strategy：编译期固定就直接函数；运行期切换才函数指针。
- State：2～3 个简单态用 enum+switch；状态多/动作复杂才状态 ops 表。
- Observer：固定容量静态订阅槽；回调里注销自己只置 `active=false`，不要移动数组。
- Command：把请求按值入静态队列，由单一所有者执行。
- 禁止 Singleton 全局；板载真唯一硬件用静态模块封装即可。
- 常用 GoF 模式不够清爽时，先退回到普通函数/switch/结构体。

## 11. 文章实战补充：对象系统、接口与避坑

### 11.1 最小对象骨架

```c
typedef struct shape_s shape_t;
typedef struct shape_ops_s shape_ops_t;

struct shape_ops_s {
    void (*draw)(shape_t *p_self);
    int  (*get_area)(shape_t *p_self);
    void (*destroy)(shape_t *p_self);
};

struct shape_s {
    int x;
    int y;
    int color;
    const shape_ops_t *ops;   /* 指向只读 vtable */
};

typedef struct rectangle_s {
    shape_t parent;           /* 基类必须在首位 */
    int width;
    int height;
} rectangle_t;
```

- 构造时绑定 `ops`：`self->parent.ops = &rectangle_ops;`
- 每个实现导出 `static const shape_ops_t rectangle_ops = { ... };`
- 业务层只调 `shape_draw(p_shape)`，不写 `if (type == ...)`。
- 上面的 `shape_ops_t` 是“接口/虚函数表”的最小实现；接口只含方法、不含数据。
- 文章进一步演示 `Square -> Rectangle -> Shape` 的三层首成员继承；本 skill 允许这种写法，但要求每层先满足首成员布局，且确认复用收益，默认仍优先组合。

### 11.2 接口/依赖倒置（ILogger 示例）

```c
typedef struct ilogger_s ilogger_t;
struct ilogger_s {
    void (*write)(ilogger_t *p_self, const char *p_msg);
    void (*flush)(ilogger_t *p_self);
};
```

具体实现把接口放首位：

```c
typedef struct {
    ilogger_t interface;   /* 必须首位 */
    int baud_rate;
} uart_logger_t;
```

业务函数 `system_log(ilogger_t *p_logger, const char *p_msg)` 只依赖接口；UART/Flash/Network 实现可替换。接口中的函数指针必须在构造/初始化时绑定；调用前检查 `p_logger`/`write`/`flush`。

### 11.3 类型安全与向下转型

- 强制转换不做运行时检查；错误向下转型可能读错内存。
- Debug 模式加类型枚举/魔数，提供 `shape_to_rectangle()` 等安全转换函数；失败返回 `NULL`。
- `ops` 指针也可作为哨兵：`if (base->ops != &rectangle_ops) return NULL;`。
- 魔数用于检测内存被踩坏；发布版可保留，成本是每个对象 4 字节。
- `void *ctx`/`container_of` 同样需要空指针、类型、生命周期检查。

### 11.4 内存对齐/布局

```c
struct bad_shape {        /* 可能因对齐产生 3 字节填充 */
    char flag;
    int x;
    char type;
    int y;
};

struct good_shape {
    int x;
    int y;
    char flag;
    char type;
    char padding[2];      /* 显式说明，不依赖编译器 */
};
```

- 大成员（指针/int）在前，小成员（char/bool）在后；用 `sizeof()` 验证。
- 结构体首成员/base 与对齐要同时考虑；DMA/外设寄存器结构体按 ABI/硬件要求显式对齐。
- 不要为了省几个字节用 `#pragma pack` 破坏成员对齐/访问；确需打包时检查总线/异常。
- 容器组件（链表节点等）可放结构体内任意位置，配合 `container_of`；仍需检查空指针/生命周期。

### 11.5 性能与使用边界

- 虚函数调用通常比直接调用多 1～2 次内存读取；IO 密集场景可忽略，微秒级中断/百万次数学回环要测量。
- 不要以“虚函数一定慢”拒掉 OOP；用 LTO/内联/直接函数表可优化；热路径按数据决定。
- **适合 OOP**：多硬件变体、协议栈、状态机、插件/可替换实现、需要 Mock 的业务。
- **不适合 OOP**：简单工具函数、性能关键 DSP/中断路径、资源极度受限 MCU、只有一个固定实现。
- 渐进式重构：先用接口解耦业务/驱动，再在驱动内部复用继承/组合，最后用多态消除 `if-else`；不要一次性重写整个工程。

### 11.6 文章代码审查清单

- [ ] 子类父对象是否在首位？
- [ ] vtable/ops 是否 `const`？是否在构造/初始化时绑定？
- [ ] 接口函数与 ops 成员是否判空？是否有安全默认实现？
- [ ] 向下转型是否有类型/魔术检查？是否有 Debug 断言？
- [ ] 结构体布局/对齐/`sizeof` 是否检查？
- [ ] 业务是否只依赖接口，不依赖具体实现？
- [ ] 是否对热路径做了测量，而不是凭感觉拒绝抽象？

## 12. 自检

- [ ] 多实例状态在对象里，没有共享可变全局
- [ ] 无 malloc/free；静态池有耗尽/清零/重复释放/代次检查
- [ ] `init` 失败 LIFO 回滚；`deinit` 幂等
- [ ] 回调带 ctx；先判空；销毁前注销
- [ ] ops 表 static const；包装函数判空；单一实现不强套
- [ ] 首成员继承只用于必要场景；向下转型校验 ops；多层继承逐层验证布局且未过度使用
- [ ] 指针所有权/缓冲生命周期明确
- [ ] 并发契约写清；ISR 不阻塞
- [ ] 没有为了 OOP 把简单逻辑拆成多层
