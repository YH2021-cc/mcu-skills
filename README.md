# MCU Skills

一套用于单片机（MCU）项目开发的 AI 技能（Skill），把"一句想法"逐步变成可编译的工程。

默认目标平台：**STM32F103C8T6**；文档语言：中文；适配支持 `SKILL.md` 的 Agent（如 DSH）。

## 技能列表

| Skill | 作用 | 主要产出 |
| --- | --- | --- |
| `mcu-requirement-analysis` | 需求分析：模糊需求逐轮扩展、详细需求先问是否扩展，直到用户停止 | `<系统>需求功能清单.md` |
| `mcu-hardware-selection` | 硬件选型：平台/搭建方式、BOM、供电与兼容性校验 | `<系统>硬件选型清单.md` |
| `mcu-functional-decomposition` | 功能拆解：模块卡片、接口契约、依赖与测试计划 | `<系统>功能拆解文档.md` |
| `mcu-hardware-building` | 硬件搭建：引脚库存表、引脚分配（理由+依据）、接线与检查 | `<系统>硬件搭建文档.md` |
| `mcu-driver-codegen` | 驱动生成：先确认构建/RTOS/GUI/UI 来源与工程约定，再生成 BSP/App/UI 代码 | `BSP/`、`App/`、`UI/`、工程配置 |
| `Create_MCU_Project` | 一条龙编排：内嵌上述五个阶段，按顺序执行；**只装它即可跑完整链路** | 上述 5 份产物 |

## 依赖链

```
需求分析 → 硬件选型 → 功能拆解 → 硬件搭建 → 驱动代码生成
```

各 skill 之间是**文档依赖**：上游产出 md，下游读取；不互相 include 文件。

## 安装

把需要的目录复制到 Agent 的 skills 目录：

```
<skills>/
├── mcu-requirement-analysis/
├── mcu-hardware-selection/
├── mcu-functional-decomposition/
├── mcu-hardware-building/
├── mcu-driver-codegen/
└── Create_MCU_Project/        # 可选：内含 stages/ 五个阶段
    ├── SKILL.md
    ├── stages/
    ├── references/
    └── assets/
```

- 想分步使用：安装前五个
- 想一条龙：**只安装 `Create_MCU_Project`**（它自带五个阶段，无需重复安装）

> `Create_MCU_Project` 的 DSH 技能 id 为 `create-mcu-project`（DSH 要求小写+连字符），显示标题仍为 `Create_MCU_Project`。

## 使用示例

```
用 create-mcu-project 帮我做一个"智能温控风扇"，从需求一路做到代码
```

或单独使用某一环：

```
用 mcu-hardware-building 根据这份选型清单分配引脚并输出接线文档
```

## 关键约定

- 需求分析：模糊走选择题扩展，详细先问是否扩展，用户可随时停止
- 硬件选型：先确认主控平台与面包板/PCB；四类校验（供电/接口/资源/供货）；**关键器件查原厂手册/官网/商城并标注核验状态**
- 功能拆解：模块编号 = 编程递加顺序；接口契约与测试计划必写
- 硬件搭建：引脚必须来自"本封装 + 本板"可用集；每条写理由与依据，并标注核验状态（已核验/未核验/冲突）
- 驱动生成：`app_main → App 业务 → Components → BSP → HAL`；器件驱动放 `Components/<器件>/`，Middleware 只放第三方；引脚只在 BSP；命名 snake_case + 作用域前缀；结构体用 `struct xxx` 不 typedef
- 硬性规则：延时必须用 DWT/TIM/SysTick 硬件延时；写代码前估 Flash/RAM；内存足够用 C 面向对象（dev/ops/cfg/state）；裸机禁止动态内存
- CubeMX 工程：`main` 只留 `HAL_Init`/`SystemClock_Config`/`app_main`，`MX_*` 收进 `bsp_board`

## 目录说明

每个 skill 都是自包含的：

```
<skill>/
├── SKILL.md          # 触发条件与流程
├── references/       # 题库、模块库、模板说明、案例
└── assets/           # 输出文档/代码模板
```

`Create_MCU_Project/stages/` 是五个 skill 的完整副本，用于一条龙执行；升级时整体替换即可。

## 免责声明

这些 skill 生成的是**参考方案**，引脚、选型、接线与代码需结合芯片数据手册、开发板原理图和实际测试复核。
