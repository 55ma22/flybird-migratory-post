# 基线文档索引

以下文件来自团队交付的原始文档，只为仓库内引用方便而统一了文件名，内容未修改。

| 文件 | 原始文件 | 版本 / 日期 | 状态 |
| :--- | :--- | :--- | :--- |
| `OOA-v1.0.docx` | 候鸟邮局_面向对象分析文档(2).docx | V1.0 / 2026-12-09 | 分析初稿 |
| `OOD-v1.0.docx` | FLYBIRD_面向对象设计文档(5).docx | V1.0 / 2026-12-16 | 初稿，待评审 |
| `resource-design-and-integration-v1.0.md` | 资源设计与工程对接文档.md | V1.0 / 2026-12-21 | 终稿交付版 |
| `resource-package-readme.md` | README.md（资源总包） | — | 资源包说明 |
| `audio-readme.txt` | assets/audio/AUDIO_README.txt | — | 音效清单/说明 |

## 仍缺的输入

- **需求规格说明书 V1.1**：OOA/OOD 均引用它，包含 FR-01～FR-13、DR-01～DR-04、AT-01～AT-16、18 个彩蛋的阈值和台词。本仓库目前只有旧版 V1.0，放在 `docs/reference/`，不能作为实现基线。
- **三关固定地图的精确坐标表**：邮箱、硬障碍、安全顶面、风源、回收点、窄道等的位置；OOA 7.3 与资源文档 5.3 都将其列为待确认事项。

资源元数据在仓库根目录的 [resource_manifest.json](../../resource_manifest.json)；正式运行资源在根目录 `assets/`，与 `resources.qrc` 一起接入工程。
