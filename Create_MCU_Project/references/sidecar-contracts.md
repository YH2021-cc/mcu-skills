# 项目 sidecar 契约与稳定 ID

人读文档在项目根目录；机器可读 sidecar 是跨阶段校验的入口。每份 sidecar 的 `schema_version` 固定为 1。

| 阶段 | 人读文档 | 机器可读 sidecar | 校验脚本 |
| --- | --- | --- | --- |
| ① 需求 | `<系统>需求功能清单.md` | `specs/requirements.json` | `stages/01-mcu-requirement-analysis/scripts/check_requirements.py` |
| ② 选型 | `<系统>硬件选型清单.md` | `specs/bom.json` | `stages/02-mcu-hardware-selection/scripts/check_bom.py` |
| ③ 拆解 | `<系统>功能拆解文档.md` | `specs/modules.json` | `stages/03-mcu-functional-decomposition/scripts/check_modules.py` |
| ④ UI 设计 | `<系统>UI设计文档.md`、`docs/ui/` | `docs/ui/ui-spec.json` | `stages/04-mcu-lvgl-ui-design/scripts/check_ui_spec.py` |
| ⑤ 搭建 | `<系统>硬件搭建文档.md` | `specs/pinmap.json` | `stages/05-mcu-hardware-building/scripts/check_pinmap.py` |
| ⑥ 代码 | 工程源码、`api`/构建配置 | `docs/codegen-plan.json`、`ui/generated/ui_manifest.json` | `stages/06-mcu-driver-codegen/scripts/check_codegen.py` |
| ⑥ 第三方库裁剪 | 库保留/移除说明 | `docs/library-prune.json` | `stages/06-mcu-driver-codegen/scripts/check_libraries.py` |

## 稳定 ID

| 对象 | 前缀 | 最少字段 |
| --- | --- | --- |
| 需求 | `R-001` | `title/category/priority/source/status/requirement_text/acceptance_criteria` |
| 假设/约束/未决 | `A-001` / `C-001` / `Q-001` | `text` 等 |
| BOM | `HW-001` | `name/model/role/qty/interface/power/requirement_ids/verification` |
| 模块 | `M-001` | `seq/hardware_id/requirement_ids/responsibility/depends_on/interfaces/verification/risks` |
| 接口 | `SIG-001` | `name/producer/consumers/type/unit/range/default/invalid/update/owner/concurrency` |
| 测试 | `T-001` | `module_id/kind/criterion` |
| 应用逻辑 | `APP-001` | `name/owner/requirement_ids/acceptance` |
| 引脚分配 | `PA-001` | `module_id/hardware_id/signal/pin/af/direction/level/fivev_tolerant/source/verification/alternatives/reason` |
| UI 事件 | `evt_*` | `screen_id/source/type/payload/consumer` |
| UI 绑定 | `BIND-001` | `screen_id/control/source/mode` |

## 平台规则

- 主控平台必须由用户选择或指定；`specs/bom.json.platform` 必须 `selection_source: "user"`、`confirmed: true`。
- 硬件搭建和代码生成只使用 BOM 中已确认的平台，禁止回填“默认 F103C8T6”。
- 平台/封装/开发板变更必须从选型阶段回退并重跑受影响的下游。

## 校验顺序

```text
check_requirements.py
  → check_bom.py
  → check_modules.py
  → check_ui_spec.py        （仅 GUI）
  → check_pinmap.py
  → check_codegen.py        （生成计划后校验计划；生成代码后加 --check-files）
  → check_libraries.py      （存在第三方库时校验裁剪清单与目录完全一致）
```

总编排可运行 `scripts/validate_project.py --project-root .` 一次执行全部存在阶段。
