# third_party 其他外部库规则

> 目标：第三方库是“上游源码 + 清晰版本记录”，不是本地可随意改写的代码。
> 目录规则：核心平台库统一放 `middleware/<name>/`，其他独立外部库放 `third_party/`；适配/封装放 `middleware/`，业务调 `app/`。

## 1. 范围

`third_party/` 放：

- TinyUSB、mbedTLS、外部协议栈等其他独立上游库
- 其他有独立版本/License 的外部源码

**核心平台库不放在 `third_party/`**：

- LVGL、FreeRTOS、Zephyr、RT-Thread、LwIP、FatFs 等统一放 `middleware/<name>/`
  - `middleware/lvgl/`
  - `middleware/freertos/`
  - `middleware/lwip/`
  - `middleware/fatfs/`
- 下面的版本、License、不修改、构建和校验规则同样适用；它们各自保留 `VERSION`/`LICENSE`/`SOURCE.md`。

不放：

- 自己写的 `err`/CRC/事件总线等（`common/` 或 `middleware/`）
- 本项目的板级适配代码（`bsp/`）与设备驱动（`drivers/`）
- 从本 skill 模板复制后又被大量修改的“自己的代码”（应放 middleware/drivers）

## 2. 版本、来源与 License 记录

每个第三方库至少记录：

| 字段 | 示例 |
| --- | --- |
| 名称 | TinyUSB |
| 版本/tag/commit | 官方版本或明确 tag/commit |
| 来源 | 官方 URL / 发布包 / 本机路径 |
| License | MIT/BSD/Apache/GPL 等；保留完整 LICENSE 文件 |
| 获取日期 | YYYY-MM-DD |
| 是否修改 | 否 / 有 patch（写明 patch 文件） |
| 放置路径 | `third_party/<name>/`；核心平台库放 `middleware/<name>/` |
| 配置/适配 | `middleware/<name>/` 或 `middleware/rtos/` |

- 版本以官方发布页/本地安装为准，不编造版本号、不伪造下载。
- 不在源码里删除/改写原作者版权和 License 声明。
- 许可证不兼容时停止并让用户确认，不擅自换许可证。

## 3. 目录与“不修改”规则

- 上游源码保持原目录结构，目录名带库名；可在根目录额外放 `VERSION`、`LICENSE`、`SOURCE.md`，但不要改上游文件。
- **源码不得直接修改**；适配代码放 `middleware/`（RTOS/LVGL）或 `bsp/`（板级硬件适配）。
- 必须改上游时：
  1. 先和用户确认原因；
  2. 保留原始包/commit 记录；
  3. patch 放对应库的 `patches/<version>/<patch-name>.patch`（例如 `third_party/patches/...`；核心平台库放 `middleware/<name>/patches/...`），或在独立 fork 目录维护；
  4. 升级时重新应用 patch，并把 patch 应用到哪个版本写清。
- 不要在本项目里复制一份上游库再“当自己的代码”改；也不要把 `third_party` 文件混进 `middleware`（核心平台库自带的上游源码除外）。

## 4. 构建与目录裁剪

### 4.1 只保留使用到的文件

**下载/解压后立即裁剪，不得只靠构建脚本排除。** 上游库目录里只保留当前固件实际编译/链接所需的源文件和头文件，以及完整 `LICENSE`、版权/README 和版本/来源记录。

保留：

- 链接 map 中实际出现的 `.c`/`.s` 对象对应的源文件
- 这些编译单元实际 include 的头文件（按编译器依赖闭包）
- 当前配置必需的上游头文件和生成的配置头
- 完整 `LICENSE`、`COPYRIGHTS`、`README` 等许可/来源文件

删除：

- `examples/`、`demos/`、`tests/`、`docs/`、文档站点/截图、CI/IDE/打包脚本
- 当前工程未启用的平台/架构/RTOS/显示后端/绘图后端/编解码器/插件/外设源文件
- 当前构建不会包含的示例配置、未使用组件、字体/资源包
- 未使用的 HAL/驱动/头文件（厂商库同理）

要求：

1. 先按当前配置构建一次，用链接器 map 中实际贡献的对象文件和 `ninja -t deps`/编译器依赖确定保留集合，再删除其余文件；构建脚本只能作为辅助，不能保留整库。
2. 删除后在干净 build 目录重新执行 Debug/Release 构建，确认无缺失头文件/源文件；把“裁剪后构建通过”作为验收条件。
3. 生成 `docs/library-prune.json`，列出每个库的 `path`、`files_kept`、保留/移除数量；代码生成计划 `libraries[]` 必须引用 `prune_manifest`。
4. 运行 `scripts/check_libraries.py --project-root .`：实际目录文件集合必须与 manifest 完全一致，不允许有未声明文件，也不允许缺少保留文件。
5. 如需回退/升级，重新下载官方完整包，不在工程里保留完整副本“以防万一”。
6. 保留许可证/版权信息；不得把许可/版本记录当作“未使用文件”删掉。

LVGL/核心平台库（`middleware/<name>/`）和 `third_party/<name>/` 同样执行本规则；`ui/ui_kit/` 的组件子集规则见 `13-gui.md`。

### 4.2 构建

- 只编入裁剪后的源文件/配置，不要把所有示例/测试/多平台源文件加入固件。
- include 路径明确；不要用全局 `include_directories` 污染所有模块，优先 target include。
- 注意冲突：同名文件、编译宏、堆配置、printf/assert/malloc 重定向。
- 核心平台库（RTOS/LwIP/FatFs 等）配置放 `middleware/`；LVGL 配置放 `ui/lv_conf.h`；不要把配置写进上游源码。
- 第三方库内的 `printf`/断言/内存分配必须评估 release 开销。

## 5. 完整性校验

生成后建议生成 `third_party/MANIFEST.sha256`（格式：`<sha256> <相对 third_party 的路径>`），供 `assets/check_layers.ps1` 检查是否有本地改动。模板见 `assets/third_party_manifest_template.txt`，生成脚本见 `assets/make_third_party_manifest.ps1` / `.cmd`。

- 生成 manifest 的时机：库首次放置/升级后，用户确认后再作为基准。
- manifest 只是辅助：它指出“源码有没有变”，不能替代 License/安全审计。
- 没有 manifest 时，检查脚本会警告“无法自动证明未修改”，但不误报失败。
- LVGL、FreeRTOS、LwIP、FatFs 等核心平台库不在 `third_party/MANIFEST.sha256` 范围内；`middleware/<name>/` 需单独保留版本/来源/License 和上游未修改的记录。

## 6. 引入前检查

- [ ] 真的需要这个库？还是 50 行 middleware 自己写更合适？
- [ ] 许可证可用于当前产品/分发方式？
- [ ] 版本固定，有来源记录？
- [ ] 需要的 API 和 RAM/Flash 预算可接受？
- [ ] 已按当前链接/包含依赖裁剪，examples/demos/tests/docs/未用平台/未用源文件都已删除？
- [ ] `docs/library-prune.json` 与目录完全一致，`check_libraries.py` 通过？
- [ ] 有安全更新/停止维护风险？
- [ ] 能通过 `middleware` 适配层隔离，业务不直接依赖上游细节？
