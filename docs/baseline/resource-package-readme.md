# 《候鸟邮局》(FlyBird) 资源总包 — 接入说明（给开发与 AI 助手）

本压缩包已包含《候鸟邮局》（Windows 10/11 · Qt 6.9 · C++17）所需的全部美术切图、12 项 `.wav` 音效、Qt 资源配置与对接文档。整体为**马卡龙粉彩手绘水彩风（含粉色细节）**。

## 1. 压缩包里都有什么

| 文件 / 目录 | 是否放进 Qt 工程编译 | 说明 |
| :--- | :---: | :--- |
| `assets/` | **是** | 全部正式运行资源：按 OOP 模块与 OOD 逻辑尺寸切好的透明 PNG（`bird/`、`letter/`、`mailbox/`、`wind/`、`level/`、`ui/`、`common/missing_placeholder.png`）及 `audio/` 下 12 个 `.wav` 音效（44.1kHz、16-bit PCM 单声道） |
| `resources.qrc` | **是** | Qt 6.9 资源集合文件，已完整索引 `assets/` 下全部 43 个文件（31 个 PNG + 12 个 WAV） |
| `resource_manifest.json` | 可选（推荐保留作参考/自动加载） | 所有图片与音频的 `key`、qrc 路径（`:/assets/...`）、逻辑尺寸、碰撞框、锚点与时长元数据 |
| `资源设计与工程对接文档.md` | 否 | 详细 OOP 模块映射、Z-order 渲染层级、分辨率适配及联调检查清单 |
| `assets_hd/` | **否** | 同套手绘透明底高清备份切图（高分屏替换或二次裁切用） |
| `design_reference/` | **否** | 3 张完整原始马卡龙粉彩概念设定图（美术风格参考） |

## 2. 放哪里 & 怎么接入 Qt 6.9 工程

1. **目录位置**：解压后，只把 `assets/` 文件夹和 `resources.qrc` 文件复制到 **Qt 工程根目录（与 `CMakeLists.txt` 或 `.pro` 文件同一级目录）**：
   ```text
   <Qt工程根目录>/
   ├── CMakeLists.txt  (或 FlyBird.pro)
   ├── resources.qrc
   └── assets/
       ├── bird/
       ├── letter/
       ├── mailbox/
       ├── wind/
       ├── level/
       ├── ui/
       ├── common/
       └── audio/
   ```
   > 注意：不要修改 `assets/` 下任何目录层级或文件名；不要把 `assets_hd/`、`design_reference/` 放进 `resources.qrc` 编译。

2. **构建配置**：
   - **CMakeLists.txt**：
     ```cmake
     set(CMAKE_AUTORCC ON)
     target_sources(<你的目标名> PRIVATE resources.qrc)
     ```
   - **qmake (.pro)**：
     ```qmake
     RESOURCES += resources.qrc
     ```

3. **代码调用规范**：
   - 图片统一使用 `QPixmap(":/assets/...")`，音效统一使用 `:/assets/audio/<name>.wav`（Qt Multimedia），**禁止写死本地磁盘绝对路径**。
   - 每个资源对应的类名、逻辑尺寸、碰撞框、锚点和音频键名，请直接读取同目录下的 **`resource_manifest.json`** 与 **`资源设计与工程对接文档.md`**。
   - 若图片缺失，`ResourceManager` 回退到 `:/assets/common/missing_placeholder.png`；若音频不可用或 `soundEnabled == false`，静音降级运行。
   - 后续美术/音效微调将直接提供同名文件覆盖 `assets/` 内对应文件，不需要修改 C++ 路径代码。
