# 候鸟邮局（FlyBird）

华中科技大学网络空间安全学院《软件工程与项目管理》课程项目。目标是 Windows 10/11 桌面端、单机离线、Qt 6.9 + C++17 的《候鸟邮局》游戏。

## 当前状态

- 阶段：**M2 主体实现完成**（M1 主链 + 风场、音效、存档、三关选关、帮助、音效与风力 HUD）。当前 13 个 CTest 测试全部通过。
- 已入库：需求/分析/设计基线文档、资源设计对接文档、美术资源与 Qt 资源清单、M1/M2 源代码与测试。
- 已实现：`FlyBirdCore`（领域 + 时钟 + 关卡读取 + 计分 + 存档）、`FlyBirdShell`（Game/GameUi/ResourceManager/AudioManager）、`FlyBird` 可执行目标；三关临时地图。
- 视觉：小鸟显示放大为 **48×36**（碰撞盒仍为 24×18）；增加风场/风源、蓄风发光层、风力槽和音效开关。
- 下一步：补需求 V1.1 后实现 18 个彩蛋（`EasterEggManager` 与 2 秒气泡），替换三关正式坐标并做最终验收。
- 当前由一人推进开发；A/B 开发线暂不区分，后续分工时再拆。
- 实现基线：以 [OOA V1.0](docs/baseline/OOA-v1.0.docx) 和 [OOD V1.0](docs/baseline/OOD-v1.0.docx) 为准；OOD 当前标注为“初稿，待评审”。M1/M2 实现选择与偏差见 [m1-implementation.md](docs/dev/m1-implementation.md) 和 [m2-implementation.md](docs/dev/m2-implementation.md)。
- **待补充**：需求规格说明书 V1.1（含 18 个彩蛋阈值/台词、AT-01～AT-16）、三关精确坐标表。当前 `levels/level1.json`～`level3.json` 都是临时地图。缺口清单见 [open-questions.md](docs/dev/open-questions.md)。

## 仓库结构

```text
.
├─ assets/                  # 正式运行资源（PNG + WAV），直接编译进 Qt 资源
├─ resources.qrc            # Qt 资源清单
├─ resource_manifest.json   # 资源元数据（逻辑尺寸、碰撞框、锚点等）
├─ levels/level{1,2,3}.json # 三关临时配置（待正式坐标替换）
├─ levels.qrc               # 关卡资源清单
├─ art_source/              # 高清切图与概念设定图，仅供查阅，不参与编译
├─ CMakeLists.txt           # Qt 6.9 / C++17 工程（Core / Shell / App + 测试）
├─ src/
│  ├─ main.cpp
│  ├─ domain/               # Bird、Letter、DeliveryTask、Mailbox、Level、Wind* 等
│  ├─ control/              # Game、GameClock、LevelRepository、ScoreCounter、SaveData
│  ├─ presentation/         # GameUi、ResourceManager、AudioManager
│  └─ storage/              # ISaveStorage、JsonFileStorage
├─ tests/                   # 领域单测、资源冒烟、风场/存档/音效测试、UI 与端到端测试
├─ docs/
│  ├─ baseline/             # OOA、OOD、资源对接、资源包说明
│  ├─ reference/            # 旧版需求 V1.0、角色分配表（仅历史参考）
│  └─ dev/                  # 开发约定、构建环境、待确认事项、M1/M2 实现记录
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
| M1 实现记录 | [docs/dev/m1-implementation.md](docs/dev/m1-implementation.md) | 已完成范围、行为约定、OOD 偏差、临时坐标与测试 |
| M2 实现记录 | [docs/dev/m2-implementation.md](docs/dev/m2-implementation.md) | 风场、音效、存档、选关、帮助、测试与待确认项 |
| 本机构建环境 | [docs/dev/local-build-environment.md](docs/dev/local-build-environment.md) | Qt/CMake 路径、ASCII 构建入口和命令 |

## 构建环境

- 操作系统：Windows 10/11（64 位）
- Qt：6.9.2（MinGW 64-bit，含 QtMultimedia）
- 编译器：MinGW 13.1.0
- 构建：CMake 3.30.5 + Ninja 1.12.1，C++17
- 目标名：`FlyBird`、`FlyBirdCore`、`FlyBirdShell` 及 13 个测试目标；窗口标题：`候鸟邮局`
- 存档：`%LOCALAPPDATA%\MigratoryPost\save.json`（M2 已实现）

本机已安装上述工具链。由于本机 CMake 在中文路径下会崩溃，源码通过 ASCII 目录链接 `D:\flybird-dev\src` 构建，工具链位于 `D:\flybird-dev`。完整路径、构建命令和注意事项见 [local-build-environment.md](docs/dev/local-build-environment.md)。当前未安装 Qt Creator，命令行构建已验证可用。

## 协作约定

- `main` 始终保持可构建；开发使用短分支，如 `feat/*`、`fix/*`；当前单人开发时可直接合并，加入其他开发者后再启用 PR review。
- 有用户可见变化的提交/PR 需说明验证方式与影响范围。
- 后续如拆分 A/B 开发线，`Game`、`GameUi` 等共享类必须保证单个文件只有一人修改。
- 需求、设计或公共接口的变更必须同步更新文档；偏离 OOD 的实现决策记录到 `docs/dev/`。
- 构建产物、IDE 缓存、运行期存档以及 Office 临时锁文件不入库。
- 本仓库仅用于课程项目，未经团队确认不对外公开。

## 待确认事项

请见 [docs/dev/open-questions.md](docs/dev/open-questions.md)。
