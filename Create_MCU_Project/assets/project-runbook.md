# <系统名> 项目进度表

> 由 `Create_MCU_Project` 维护；每完成一个阶段更新一次。

## 基本信息

| 项 | 值 |
| --- | --- |
| 系统名 | [系统名] |
| 项目根目录 | [路径] |
| 平台 | [用户选择/指定的型号、封装、开发板；未选择前不得继续选型] |
| 搭建方式 | [面包板 / PCB] |
| 构建方式 | [CMake / Keil] |
| 运行方式 | [裸机 / RTOS] |
| GUI | [无 / LVGL / 其他] |
| LVGL 版本 | [8.x / 9.x / 无；必须由用户选择，无则填“无”] |
| 当前阶段 | [①～⑥ / 总检] |
| 下一步 | [下一阶段 + 待确认点] |
| 阻塞原因 | [无 / 缺输入 / 待用户确认 / 校验失败] |
| 开始日期 | [YYYY-MM-DD] |

## 阶段进度

| 阶段 | 状态 | 产出文件 | 完成日期 | 备注 |
| --- | --- | --- | --- | --- |
| ① 需求分析 | ⏳ 未开始 / ✅ 完成 | [路径] | | |
| ② 硬件选型 | ⏳ / ✅ | [路径] | | |
| ③ 功能拆解 | ⏳ / ✅ | [路径] | | |
| ④ UI 设计（仅 GUI） | ⏳ / ✅ / 跳过 | [路径] | | |
| ⑤ 硬件搭建 | ⏳ / ✅ | [路径] | | |
| ⑥ 代码生成 | ⏳ / ✅ | [app/common/middleware/drivers/bsp/third_party/ui/Project] | | |
| 总检 | ⏳ / ✅ | | | |

## sidecar 与校验

| 阶段 | sidecar | 路径 | 校验结果 | 最后更新 |
| --- | --- | --- | --- | --- |
| ① | requirements | `specs/requirements.json` | [未运行/通过/失败] | |
| ② | bom | `specs/bom.json` | | |
| ③ | modules | `specs/modules.json` | | |
| ④（GUI） | ui-spec | `docs/ui/ui-spec.json` | | |
| ⑤ | pinmap | `specs/pinmap.json` | | |
| ⑥ | codegen-plan/ui_manifest | `docs/codegen-plan.json`、`ui/generated/ui_manifest.json` | | |
| ⑥ | library-prune（有第三方库时） | `docs/library-prune.json` | | |

## 关键决策记录

| 日期 | 阶段 | 决策 | 原因 |
| --- | --- | --- | --- |
| | | | |

## 未决项

| 未决项 | 当前处理 | 何时确定 |
| --- | --- | --- |
| | | |

## 回退记录

| 日期 | 从 | 回退到 | 原因 | 重跑结果 |
| --- | --- | --- | --- | --- |
| | | | | |

## 总检清单

- [ ] 产物齐全（UI 项目含 UI设计文档与 ui-spec）、命名一致
- [ ] 需求 → 选型 → 拆解 → UI设计（如适用） → 搭建 → 代码 可追溯
- [ ] 主控平台由用户明确选择/指定，未使用 F103 默认回填
- [ ] 需求 R-*、BOM HW-*、模块 M-*/seq、接口 SIG-*、测试 T-*、引脚 PA-* 映射完整
- [ ] UI 组件使用清单与 ui-spec/ui_manifest 一致，无未使用组件
- [ ] 引脚表与选型接口/数量一致
- [ ] 拆解模块与 BOM 对应
- [ ] 代码模块与拆解模块 ID/seq 对应
- [ ] 代码引脚与 pinmap 的 PA-* 一致
- [ ] 第三方库只保留实际链接/包含文件，`docs/library-prune.json` 校验通过
- [ ] 构建/RTOS/GUI 与约定书一致
- [ ] 所有 sidecar 通过校验器，`python scripts/validate_project.py --project-root .` 通过
