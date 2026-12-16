# UI 截图基线

本目录是当前 UI kit 的基线截图，供 `scripts/compare_ui_screenshots.py` 对比。

```text
baselines/
├── host/     # v8/v9 320×240 host 组装截图
└── board/    # 800×480 组件视觉展板
```

基线对应：

- v8/v9 30 个组件的 host 组装截图
- 三种组件展板：基础、数据与输入、控件与反馈（深/浅）

## 对比

```text
python F:\MCUSkill\mcu-lvgl-ui-design\scripts\compare_ui_screenshots.py `
  --baseline F:\MCUSkill\design\lvgl-mcu-kit\test\baselines `
  --current <新截图目录> `
  --report F:\MCUSkill\design\lvgl-mcu-kit\test\reviews\screenshot-diff.md `
  --diff-dir <输出 diff 目录>
```

- 新截图目录应保持相同的相对子目录（`host/`、`board/`）。
- 变化不是自动通过；确认原因后再更新对应基线。
- 目标板截图不要覆盖 host 基线；如需目标板基线，新建 `board-target/` 并在评审报告说明。
