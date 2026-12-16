# 设计 token ↔ C 主题同步表

> 通用模板。`docs/ui/design-tokens.md` 是设计侧语义来源；代码侧的 `ui_theme.c/h` 或项目自己的主题模块是运行来源。两边必须可核对，不能让同名 token 悄悄漂移。

## 1. 基本信息

| 项 | 值 |
| --- | --- |
| 项目/系统 | [项目名] |
| 设计 token 文件 | `docs/ui/design-tokens.md` |
| 代码主题文件 | [例如 `ui/ui_theme.c` / `ui/ui_theme.h`] |
| LVGL 主版本 | [8.x/9.x] |
| 主题模式 | [深色/浅色/双主题] |
| 检查日期/负责人 | [日期/人] |

## 2. 颜色 token 映射

| 设计语义 token | 设计值（深色） | 设计值（浅色） | C 枚举/变量 | 代码值（深色） | 代码值（浅色） | 状态 |
| --- | --- | --- | --- | --- | --- | --- |
| background | [#...] | [#...] | `UI_COLOR_BG` | [#...] | [#...] | [ ] |
| surface | [#...] | [#...] | `UI_COLOR_SURFACE` | [#...] | [#...] | [ ] |
| surface-2 | [#...] | [#...] | `UI_COLOR_SURFACE_2` | [#...] | [#...] | [ ] |
| text | [#...] | [#...] | `UI_COLOR_TEXT` | [#...] | [#...] | [ ] |
| muted | [#...] | [#...] | `UI_COLOR_MUTED` | [#...] | [#...] | [ ] |
| line | [#...] | [#...] | `UI_COLOR_LINE` | [#...] | [#...] | [ ] |
| primary | [#...] | [#...] | `UI_COLOR_PRIMARY` | [#...] | [#...] | [ ] |
| primary-pressed | [#...] | [#...] | `UI_COLOR_PRIMARY_PRESSED` | [#...] | [#...] | [ ] |
| primary-ink | [#...] | [#...] | `UI_COLOR_PRIMARY_INK` | [#...] | [#...] | [ ] |
| accent | [#...] | [#...] | `UI_COLOR_ACCENT` | [#...] | [#...] | [ ] |
| success | [#...] | [#...] | `UI_COLOR_SUCCESS` | [#...] | [#...] | [ ] |
| warning | [#...] | [#...] | `UI_COLOR_WARNING` | [#...] | [#...] | [ ] |
| danger | [#...] | [#...] | `UI_COLOR_DANGER` | [#...] | [#...] | [ ] |
| disabled | [#...] | [#...] | `UI_COLOR_DISABLED` | [#...] | [#...] | [ ] |
| disabled-surface | [#...] | [#...] | `UI_COLOR_DISABLED_SURFACE` | [#...] | [#...] | [ ] |
| focus | [#...] | [#...] | `UI_COLOR_FOCUS` | [#...] | [#...] | [ ] |
| overlay | [#...] | [#...] | `UI_COLOR_OVERLAY` | [#...] | [#...] | [ ] |

> 如果项目不使用 `UI_COLOR_*` 命名，填项目自己的标识，不要求改成这个模板名。

## 3. 字体/间距/圆角/状态

| 设计 token | 设计值 | 代码映射 | 代码值 | 状态 |
| --- | --- | --- | --- | --- |
| small font size | [12] | `ui_theme_fonts_t.p_small` | [font] | [ ] |
| body font size | [16] | `ui_theme_fonts_t.p_body` | [font] | [ ] |
| title font size | [24] | `ui_theme_fonts_t.p_title` | [font] | [ ] |
| large font size | [40] | `ui_theme_fonts_t.p_large` | [font] | [ ] |
| spacing | [...] | [style/spacing] | [...] | [ ] |
| radius | [...] | [style] | [...] | [ ] |
| focus style | [...] | `UI_STYLE_*`/focus state | [...] | [ ] |
| disabled style | [...] | `UI_STYLE_*`/disabled state | [...] | [ ] |

## 4. 样式与组件引用

| 设计组件 | 使用的语义 | 代码样式 ID/控件 | 是否使用共享样式 | 是否存在硬编码颜色 |
| --- | --- | --- | --- | --- |
| [按钮] | primary/danger | `UI_STYLE_BUTTON_*` | 是 | 否 |
| [状态徽标] | warning/danger | `UI_STYLE_BADGE_*` | 是 | 否 |
| [卡片] | surface/line | `UI_STYLE_CARD` | 是 | 否 |

## 5. 同步检查

- [ ] 设计 token 与 C 主题枚举一一对应（或已记录差异）
- [ ] 深色/浅色两套值都存在，不是只改一套
- [ ] 组件使用 `ui_theme_style()` / token，不写死颜色
- [ ] 组件没有按主题分支写两套逻辑
- [ ] 修改了设计 token 后同步修改 C 主题
- [ ] 修改了 C 主题后同步更新设计 token
- [ ] 已做运行期主题切换并截图检查
- [ ] 组件中存在硬编码颜色时已列出并决定是否保留

建议单独检查组件代码中的硬编码颜色，例如搜索：

```text
lv_color_hex(
LV_COLOR_MAKE(
0x[0-9A-Fa-f]{6}
```

发现后记录下来：如果是资源/颜色选择特殊控件，说明例外；否则改为 token。

## 6. 变更记录

| 日期 | token/样式 | 设计变更 | 代码变更 | 截图/验证 | 负责人 |
| --- | --- | --- | --- | --- | --- |
| [日期] | [token] | [...] | [...] | [...] | [...] |

## 7. 约束

- 不新增第二套 `DESIGN.md`；以项目现有设计文档 + token 文件为设计侧来源，以代码主题模块为运行来源。
- 主题切换不能放在 ISR 中；不要销毁/重建屏幕来切换主题。
- 发现冲突时按 `references/07-review-and-governance.md` 的优先级处理。

可运行 `scripts/check_ui_theme.py` 输出代码侧颜色表和缺项/硬编码检查，再填入本表：

```text
python scripts/check_ui_theme.py \
  --theme-c ui/ui_theme.c --theme-h ui/ui_theme.h \
  --components-dir ui --report docs/ui/reviews/theme-check.md
```
