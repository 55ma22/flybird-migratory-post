# 候鸟邮局（FlyBird）

华中科技大学网络空间安全学院《软件工程与项目管理》课程项目。目标是 Windows 10/11 桌面端、单机离线、Qt 6.9 + C++17 的《候鸟邮局》游戏。

## 当前状态

- 阶段：**M0 仓库初始化**
- 已入库：需求/分析/设计基线文档、资源设计对接文档、美术资源与 Qt 资源清单。
- 尚未开始：C++/CMake 工程骨架、类实现、测试。
- 实现基线：以 [OOA V1.0](docs/baseline/OOA-v1.0.docx) 和 [OOD V1.0](docs/baseline/OOD-v1.0.docx) 为准；OOD 当前标注为“初稿，待评审”。
- **待补充**：需求规格说明书 V1.1（含 18 个彩蛋阈值、AT-01～AT-16）、三关精确坐标表。缺口清单见 [open-questions.md](docs/dev/open-questions.md)。

## 仓库结构

```text
.
├─ assets/                  # 正式运行资源（PNG + WAV），直接编译进 Qt 资源
├─ resources.qrc            # Qt 资源清单
├─ resource_manifest.json   # 资源元数据（逻辑尺寸、碰撞框、锚点等）
├─ art_source/              # 高清切图与概念设定图，仅供查阅，不参与编译
├─ docs/
│  ├─ baseline/             # OOA、OOD、资源对接、资源包说明
│  ├─ reference/            # 旧版需求 V1.0、角色分配表（仅历史参考）
│  └─ dev/                  # 开发约定、待确认事项
├─ .gitignore
├─ .gitattributes
└─ README.md
```

## 文档索引

| 文档 | 位置 | 说明 |
| :--- | :--- | :--- |
| 面向对象分析文档 | [docs/baseline/OOA-v1.0.docx](docs/baseline/OOA-v1.0.docx) | 12 个核心对象、12 个用例、13 个功能需求、7 个非功能需求、18 个彩蛋 |
| 面向对象设计文档 | [docs/baseline/OOD-v1.0.docx](docs/baseline/OOD-v1.0.docx) | 分层架构、类图/序列图、A-01～A-10 算法 |
| 资源设计与工程对接文档 | [docs/baseline/resource-design-and-integration-v1.0.md](docs/baseline/resource-design-and-integration-v1.0.md) | 资源键、逻辑尺寸、接入方式、联调拍板事项 |
| 资源包说明 | [docs/baseline/resource-package-readme.md](docs/baseline/resource-package-readme.md) | `assets/`、`assets_hd/`、`design_reference/` 的用途 |
| 需求规格说明书 V1.0 | [docs/reference/SRS-v1.0.doc](docs/reference/SRS-v1.0.doc) | 旧版，仅作历史参考；当前实现基线为 V1.1（待补） |

## 构建环境（待工程初始化后补充命令）

- 操作系统：Windows 10/11（64 位）
- Qt：6.9.x（MinGW 64-bit）
- 工具链：CMake、Ninja、C++17
- 计划目标名：`FlyBird`；窗口标题：`候鸟邮局`
- 存档：`%LOCALAPPDATA%\MigratoryPost\save.json`（见 OOD）

当前仓库还没有 `CMakeLists.txt`，等团队确认分工和环境后再加入可构建的工程骨架。

## 协作约定

- `main` 始终保持可构建；开发使用短分支，如 `feat/a-*`、`feat/b-*`、`fix/*`。
- 每个 PR 说明变更、验证方式与影响范围；合并前由另一名开发者 review。
- 单个源文件只设置一个 owner；`Game`、`GameUi` 等共享类必须事先定归属，避免两人同时改写。
- 需求、设计或公共接口的变更必须同步更新文档，并在 PR 中说明；偏离 OOD 的实现决策记录到 `docs/dev/`。
- 构建产物、IDE 缓存、运行期存档以及 Office 临时锁文件不入库。
- 本仓库仅用于课程项目，未经团队确认不对外公开。

## 待确认事项

请见 [docs/dev/open-questions.md](docs/dev/open-questions.md)。
