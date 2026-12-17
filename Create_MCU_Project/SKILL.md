---
name: create-mcu-project
description: MCU 项目一条龙（Create_MCU_Project）。当用户要"从想法到代码"完整开发一个单片机项目（STM32/51/Arduino 等），或希望一次跑完"需求分析 → 硬件选型 → 功能拆解 → UI设计 → 硬件搭建 → 代码生成"时使用。本 skill 内嵌 6 个阶段（stages/ 下各有一份完整 SKILL.md 与配套 references/assets），按顺序读取并执行，逐份产出：需求功能清单 → 硬件选型清单 → 功能拆解文档 → UI设计文档（仅GUI） → 硬件搭建文档 → app/common/middleware/drivers/bsp/third_party/ui 代码与工程配置。安装本 skill 即包含全部阶段，无需单独安装六个子 skill；每个阶段仍严格按它自己的 SKILL.md 执行。支持完整链路，也支持只跑其中某一阶段。
disable: false
disable-model-invocation: false
---

# MCU 项目一条龙（Create_MCU_Project）

## 概述

一个入口，六个阶段，串成一条可交付的链（UI 设计仅 GUI 项目）：

```
用户想法
  │
  ▼
① 需求分析 ──── 需求功能清单.md
  │
  ▼
② 硬件选型 ──── 硬件选型清单.md
  │
  ▼
③ 功能拆解 ──── 功能拆解文档.md
  │
  ▼
④ UI 设计 ───── UI设计文档.md + docs/ui/（仅 GUI；无 GUI 跳过）
  │
  ▼
⑤ 硬件搭建 ──── 硬件搭建文档.md
  │
  ▼
⑥ 代码生成 ──── app/common/middleware/drivers/bsp/third_party/ui + 工程配置
```

**为什么只装一个**：六个阶段以资源形式内嵌在 `stages/`，由本 skill 依次读取并执行；不需要在 DSH 里单独安装六个子 skill，版本也天然一致。

> "调用子 skill"的实际做法：**读取该阶段的 `stages/<阶段>/SKILL.md` 全文，并严格按它执行**；不是用 DSH 的 skill 工具另开一次。子 skill 的 `references/`、`assets/` 相对路径都以该阶段目录为基准。

## 目录

```
Create_MCU_Project/
├── SKILL.md                     # 本文件：编排、交接、检查
├── stages/
│   ├── 01-mcu-requirement-analysis/      # 需求分析
│   ├── 02-mcu-hardware-selection/        # 硬件选型
│   ├── 03-mcu-functional-decomposition/  # 功能拆解
│   ├── 04-mcu-lvgl-ui-design/            # UI 设计（仅 GUI）
│   ├── 05-mcu-hardware-building/         # 硬件搭建
│   └── 06-mcu-driver-codegen/            # 代码生成
├── references/
│   ├── stage-contract.md        # 阶段输入/输出契约与交接规则
│   └── sidecar-contracts.md     # 稳定 ID / sidecar / 校验顺序
├── scripts/
│   └── validate_project.py      # 总检：依次运行阶段校验器
└── assets/
    └── project-runbook.md       # 项目进度表模板
```

## 执行模型

### 总规则

1. **一次只执行一个阶段**，完成并落盘后再进入下一阶段
2. **先读全文**：进入阶段 N 前，必须先读 `stages/<阶段>/SKILL.md` 全文，再按其流程执行
3. **子 skill 优先**：阶段内的规则、模板、检查表以该阶段 SKILL.md 为准；本文件只负责顺序、交接、总检
4. **产物落盘**：每个阶段必须生成对应 md 文档与 sidecar，不能只在对话里说
5. **上下文预算**：进入某阶段读该阶段 `SKILL.md` 全文，只按需读它引用的 references/assets；不要一次性预读六个阶段全部资料；用 runbook 和 sidecar 保存状态再恢复
6. **不跳阶段**：上游缺文档/未通过校验就回退生成，不允许"凭感觉"直接进下游
7. **不重复问**：前面阶段已确认的信息（系统名、平台、模块）后面不再问
8. **回退机制**：下游发现上游问题（如引脚不支持、模块缺硬件），退回对应阶段修复，再重跑受影响的下游

### 启动（第 0 步）

确认三件事：

| 项 | 说明 |
| --- | --- |
| 项目根目录 | 默认当前工作目录；所有文档保存到这里 |
| 系统名称 | 用于文件命名，如"智能温控风扇" |
| 一句话想法 | 用户原始描述，交给阶段 ① |

其余问题**留给对应阶段问**，避免重复：

- 平台 / 面包板还是 PCB → 阶段 ② 问
- LVGL 主版本（8.x / 9.x，必须由用户选择）/ UI 来源 / 显示与输入 UI 约束 → 阶段 ④ 问（仅 GUI）；未选版本不进入 UI 设计/UI 代码生成
- 构建方式 / RTOS / HAL → 阶段 ⑥ 问

- 先检查项目根目录是否已有 `docs/project-runbook.md`；存在则读取它恢复当前阶段、产物、待确认项和回退记录，不从头重问已确认信息
- 不存在则在项目根目录创建 `docs/project-runbook.md`（模板见 `assets/project-runbook.md`），记录阶段进度

> **路径统一用小写 `docs/`**；不要写成 `Docs/`，避免在大小写敏感环境产生两个目录。

## 阶段契约

| 阶段 | 读取 | 必需输入 | 产出 | 机器可读 sidecar | 用户确认点 |
| --- | --- | --- | --- | --- | --- |
| ① 需求分析 | `stages/01-mcu-requirement-analysis/SKILL.md` | 用户想法/描述 | `<系统>需求功能清单.md` | `specs/requirements.json` | 需求模糊/详细分支、是否继续扩展、最终范围 |
| ② 硬件选型 | `stages/02-mcu-hardware-selection/SKILL.md` | 需求功能清单 | `<系统>硬件选型清单.md`（含 BOM 核验列与来源） | `specs/bom.json` | 主控平台、面包板/PCB、关键器件核验状态 |
| ③ 功能拆解 | `stages/03-mcu-functional-decomposition/SKILL.md` | 需求清单 + 选型清单 | `<系统>功能拆解文档.md` | `specs/modules.json` | 模块映射表、模块 ID/seq |
| ④ UI 设计 | `stages/04-mcu-lvgl-ui-design/SKILL.md` | 需求清单 + 选型清单 + 拆解文档 | `<系统>UI设计文档.md` + `docs/ui/`（仅 GUI；含组件使用清单） | `docs/ui/ui-spec.json` | 显示/输入约束、屏幕流程、风格方向、屏幕规格、LVGL 版本、组件使用清单 |
| ⑤ 硬件搭建 | `stages/05-mcu-hardware-building/SKILL.md` | 选型清单（必需）+ 拆解文档（推荐）+ UI 接口需求（GUI 项目） | `<系统>硬件搭建文档.md`（含引脚核验记录） | `specs/pinmap.json` | 引脚库存表、引脚表、引脚核验状态、冲突结论 |
| ⑥ 代码生成 | `stages/06-mcu-driver-codegen/SKILL.md` | 拆解文档 + 搭建文档 + 选型清单 + UI设计文档 + sidecar | `ui/`（generated/custom + ui_kit）、`app/`/`common/`/`middleware/`/`drivers/`/`bsp/`/`third_party/`、`Core/`/`Drivers/`/`Project/`、工程配置 | `docs/codegen-plan.json`、`ui/generated/ui_manifest.json`、`docs/library-prune.json`（有第三方库时） | 工程约定书、DEBUG/RELEASE、C 标准、库版本/来源、UI 来源、第三方库裁剪 |

详细字段与交接规则见 `references/stage-contract.md`。

## 工作流

### 第 1 步：需求分析

1. 读 `stages/01-mcu-requirement-analysis/SKILL.md`
2. 按它的流程执行（模糊→扩展；详细→先问是否扩展；用户可随时停）
3. 产出 `<系统>需求功能清单.md`
4. 更新 runbook：阶段①完成、文档路径、关键决策
5. 给用户 3 行摘要，确认后进入②

### 第 2 步：硬件选型

1. 读 `stages/02-mcu-hardware-selection/SKILL.md`
2. 把需求清单路径交给它；按它的流程确认平台与搭建方式
3. 产出 `<系统>硬件选型清单.md`
4. 更新 runbook；确认后进入③

### 第 3 步：功能拆解

1. 读 `stages/03-mcu-functional-decomposition/SKILL.md`
2. 把需求清单 + 选型清单路径交给它
3. 产出 `<系统>功能拆解文档.md`
4. 更新 runbook；确认后进入④

### 第 4 步：UI 设计（仅 GUI 项目）

1. 先判断需求是否需要 GUI；不需要 GUI 时跳过本阶段，更新 runbook 后进入⑤
2. 读 `stages/04-mcu-lvgl-ui-design/SKILL.md`
3. 把需求清单 + 选型清单 + 拆解文档路径交给它；确认显示/输入/内存/LVGL 版本/UI 来源
4. 先确认屏幕清单、导航和关键状态，再确认风格方向；产出 `<系统>UI设计文档.md` 与 `docs/ui/`
5. 更新 runbook；确认后进入⑤

### 第 5 步：硬件搭建

1. 读 `stages/05-mcu-hardware-building/SKILL.md`
2. 把选型清单 + 拆解文档路径交给它；GUI 项目还要提供 UI 的显示/触摸/背光/输入接口需求
3. 产出 `<系统>硬件搭建文档.md`（含引脚库存表、引脚表、接线、检查）
4. 更新 runbook；确认后进入⑥

### 第 6 步：代码生成

1. 读 `stages/06-mcu-driver-codegen/SKILL.md`
2. 把拆解文档 + 搭建文档 + 选型清单 + UI设计文档（GUI 项目，含组件使用清单）及 `specs/`/`docs/ui/ui-spec.json` sidecar 路径交给它
3. 按它的流程先问：裸机/RTOS（LTS 版本）→ HAL/标准库 → 空项目/CubeMX → CMake/ARM-MDK；同时确认 C 标准、Keil 工程策略、switch 策略；GUI/LVGL 主版本（8.x/9.x）和 UI 来源优先复用 UI 设计文档，不重复问；若仍未选择版本，生成前必须让用户选，不能默认
4. 产出 `app/`、`common/`、`middleware/`（含 LVGL/FreeRTOS/LwIP/FatFs 等核心平台库）、`drivers/`、`bsp/`、`third_party/`、`ui/`（generated/custom + ui_kit）、`Core/`、`Drivers/`、`Project/` 与工程配置；第三方库下载后按实际链接/包含依赖裁剪，只保留使用到的源码/头文件和 LICENSE/README/版本标识，删除其余文件，写 `docs/library-prune.json` 并通过 `check_libraries.py`
5. 更新 runbook

### 第 7 步：总检与交付

```
□ 产物齐全（UI 项目含 UI设计文档），文件名带同一系统名
□ 需求 → 选型 → 拆解 → UI设计（如适用） → 搭建 → 代码 可逐条追溯
□ 引脚表与选型清单的接口/数量一致
□ 拆解模块与选型 BOM 一一对应（HW-* / M-*）
□ UI 组件使用清单与 `ui-spec.json`、`ui_manifest.json` 一致，且无未使用组件
□ 代码模块与拆解模块 ID/seq 对应
□ 代码引脚与 pinmap 的 PA-* 逐条一致
□ 第三方库只保留当前固件实际链接/包含的文件；`docs/library-prune.json` 与目录完全一致且校验通过
□ 构建/RTOS/GUI 与约定书一致
□ 所有 sidecar 通过校验脚本，无 ID 断链
```

总检后运行：

```text
python scripts/validate_project.py --project-root .
```

校验失败不得交付；脚本按 `references/sidecar-contracts.md` 依次运行各阶段校验器。

交付清单：

| 产物 | 路径 |
| --- | --- |
| 需求功能清单 | `<系统>需求功能清单.md` |
| 硬件选型清单 | `<系统>硬件选型清单.md` |
| 功能拆解文档 | `<系统>功能拆解文档.md` |
| UI 设计文档（GUI 项目） | `<系统>UI设计文档.md` + `docs/ui/`（含 `ui-spec.json`） |
| 硬件搭建文档 | `<系统>硬件搭建文档.md` |
| 机器可读 sidecar | `specs/requirements.json`、`specs/bom.json`、`specs/modules.json`、`specs/pinmap.json`、`docs/ui/ui-spec.json`、`docs/codegen-plan.json`、`ui/generated/ui_manifest.json`（按项目实际阶段） |
| 项目进度表 | `docs/project-runbook.md` |
| 驱动代码/工程 | `app/`、`common/`、`middleware/`（含 LVGL/FreeRTOS/LwIP/FatFs 等核心平台库）、`drivers/`、`bsp/`、`third_party/`、`ui/`（generated/custom + ui_kit）、`Core/`、`Drivers/`、`Project/` |

最后给用户：各产物路径 + 一句话链路总结 + 下一步建议。

## 只跑某一阶段（可选入口）

用户明确只要某一环时（如"只帮我做硬件搭建"）：

1. 确认该阶段的必需输入是否已有
2. 有 → 直接读该阶段 `SKILL.md` 并执行
3. 没有 → 先补上游阶段，或明确告知缺什么
4. 不要为了"跑完整链路"而强行补不需要的阶段

## 交接规则

- 阶段之间只传**文件路径 + 3 行摘要**，不要把上一份文档全文塞进下一阶段
- 摘要固定三行：`产出文件`、`关键结论`、`待确认项`
- 下游读文档时以文件为准，不凭对话记忆
- 上游文档被修改后，必须重跑受影响的下游阶段

## 执行禁令

- ❌ 不读子 SKILL.md 就凭记忆执行
- ❌ 把六个阶段混在一轮里一口气做完
- ❌ 跳过阶段或凭空补文档
- ❌ 跳过 UI 设计阶段直接开始画 UI/写 LVGL 代码（GUI 项目）
- ❌ 重复问已确认的问题
- ❌ 用子 skill 以外的模板/字段
- ❌ 阶段产物只停在对话、不落盘
- ❌ 下游发现上游错误却在本阶段硬改

## Resources

### stages/
- `01-mcu-requirement-analysis/`：需求分析（含扩展题库、资源预算、案例、模板）
- `02-mcu-hardware-selection/`：硬件选型（含模块库、平台选项、选型矩阵、接口与供电、踩坑、模板）
- `03-mcu-functional-decomposition/`：功能拆解（含模块卡片库、拆分模式、数据契约、测试计划、模板）
- `04-mcu-lvgl-ui-design/`：UI 设计（显示/输入约束、信息架构、视觉系统、屏幕规格、LVGL 交接；仅 GUI）
- `05-mcu-hardware-building/`：硬件搭建（含引脚资源表、引脚安全、分配方法、接线规则、模板）
- `06-mcu-driver-codegen/`：代码生成（前置问答、common、BSP 多实例、驱动、OOP、状态机、错误码、代码审查、防御式编程、RTOS/GUI/C99/Keil 构建、模板/边界检查/主机测试）

### references/
- `stage-contract.md`：阶段输入/输出字段、文件命名、追溯规则、回退规则
- `sidecar-contracts.md`：稳定 ID、机器可读 sidecar 路径、平台规则、校验顺序

### assets/
- `project-runbook.md`：项目进度表模板（每阶段状态/产物/决策）

### scripts/
- `validate_project.py`：按顺序运行已存在阶段的 sidecar 校验器；非 GUI 自动跳过 UI 校验

## 安装说明

把整个 `Create_MCU_Project` 目录复制到 DSH 的 skills 目录即可：

```
<DSH_HOME>/skills/Create_MCU_Project/
```

- 子阶段在 `stages/` 内，**不要**单独复制到 skills 目录
- 本 skill 不依赖外部六个 skill；升级时整体替换 `Create_MCU_Project` 目录

## 反模式

- 只装本 skill 却仍去调用外部六个 skill（应读 `stages/` 内版本）
- 跳过需求直接选型/拆解
- 拆解没做就生成代码
- 引脚表与搭建文档不一致仍继续写代码
- 把阶段产物写在对话里不落盘
- 用户只要一环却强行跑完整链路
