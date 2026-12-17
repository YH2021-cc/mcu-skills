# UI skill scripts

这些脚本只读取项目文件，不会改设计/代码；需要写文件时只写报告或 diff 图片。

## 环境

- Python 3.10+
- `compare_ui_screenshots.py` 的逐像素差异和 diff 图片需要 Pillow
- 没有 Pillow 时，截图脚本仍可做文件缺失/哈希差异检查
- `check_ui_theme.py` 不依赖第三方库

## 检查主题 token

适用于使用 `ui_theme.c/h` 的 LVGL 项目（`UI_COLOR_*` 枚举 + 深/浅色 palette）。

```text
python scripts/check_ui_theme.py \
  --theme-c ui/ui_theme.c \
  --theme-h ui/ui_theme.h \
  --components-dir ui \
  --report docs/ui/reviews/theme-check.md
```

检查：

- `ui_color_id_t` 中的每个颜色在深色/浅色 palette 里都有值
- palette 中是否有不在枚举里的颜色
- 组件代码里是否有硬编码颜色或按主题分支
- 输出 Markdown 颜色表，便于填入 `docs/ui/design-token-sync.md`

退出码：`0` 通过，`1` 发现缺项/硬编码，`2` 文件或源码格式无法解析。

## 检查 ui-spec

```text
python scripts/check_ui_spec.py \
  --project-root . \
  --kit-root ../mcu-driver-codegen/assets/ui_kit
```

检查 `docs/ui/ui-spec.json` 的屏幕/组件/事件/数据绑定结构、依赖闭包、`lvgl_version`/`kit_version` 对应关系，并核对 screen card 是否缺失；给出 `--kit-root` 时核对组件 `ui_comp_*.c/h` 是否存在。

## 对比截图基线

```text
python scripts/compare_ui_screenshots.py \
  --baseline docs/ui/baselines \
  --current test-output/screenshots \
  --report docs/ui/reviews/screenshot-diff.md \
  --diff-dir test-output/ui-diff
```

检查：

- 基线有、当前缺失
- 当前新增、基线没有
- 同名文件字节一致
- 像素差异（有 Pillow 时）：尺寸、bbox、变化像素数、平均差异
- `--diff-dir` 会写“基线 | 当前 | 差异”的并排图

`--fail-on-diff` 可让 CI 在有任何差异/缺失时返回非零。

## 约束

- 截图必须来自实际 LVGL host 或目标板，不能用 HTML 设计稿替代。
- 脚本报告是证据，不是自动批准；变化需要按 `references/07-review-and-governance.md` 判断。
- 设计 token 是设计侧来源；脚本只帮助核对代码侧，不代替设计决定。
- 不同项目的主题/截图命名可以调整；如果主题结构不同，改脚本比复制某个项目的实现更合适。
