# M2 实现记录

记录时间：2026-12-22。对应 M1 之后的视觉、风场、音效、存档、选关与帮助功能。

> 后续状态：M3 已实现 `EasterEggManager`、18 条临时彩蛋规则和 2 秒气泡；当前测试总数为 14。记录见 [m3-implementation.md](m3-implementation.md)；Release 打包见 [m4-release.md](m4-release.md)。

## 完成范围

- 小鸟显示从 32×24 放大到 **48×36**（碰撞盒仍为 24×18），四姿态与蓄风发光层同步放大。
- 风场：`WindSource` / `WindField` 领域对象、关卡 JSON 风源校验、固定与临时上升气流、收集与释放、HUD 风力槽。
- 音效：`AudioManager`，12 个 PCM WAV 通过 Qt Multimedia 预加载；菜单、HUD 和游戏事件触发音效。
- 存档：`ISaveStorage` / `JsonFileStorage` / `SaveData`；最高分、关卡解锁、音效开关、损坏隔离与禁止写回。
- 主菜单：三个关卡入口（显示解锁状态与最高分）、玩法说明、音效开关、退出。
- 关卡：临时补充第二关“青山古镇峡谷”和第三关“暮色灯塔悬崖”；三关各配置 2 个临时风源。
- 帮助页：从主菜单或暂停页进入，返回时回到进入前状态。
- 音效开关：主菜单与 HUD 都可切换；状态写入存档，HUD 使用 `icon_sound_on/off`，风力使用 `icon_wind_stored/empty`。

## 关键实现

### 风场

- 关卡 JSON 新增 `windSources`，每关必须 1～2 个。结构示例：

```json
{
  "id": "L1.wind.1",
  "marker": { "x": 1000, "y": 760 },
  "radius": 36,
  "refreshSeconds": 8,
  "field": { "x": 920, "y": 640, "width": 160, "height": 240 }
}
```

- `marker` 是世界坐标中的风源中心；`field` 是固定风场左上角矩形（宽高缺省 160×240）。
- 小鸟未携带储存风力且中心进入 `radius` 时自动收集；风源进入 8 秒冷却，标记切换为 `wind_source_cooldown.png`。
- 固定风场常驻；按 E 时若鸟身上有 1 次储存风且没有临时风场，在鸟下方 80 处生成 160×240、寿命 4 秒的临时风场；成功创建后才消耗储存。
- 鸟和飞行中的信件在任一风场内时获得一次上升作用：鸟 1800 / 上限 300，信件 1400 / 上限 260（每固定步）。多个场重叠不叠加。
- 风场与风源仅在 Running 状态推进；暂停、补装和帮助页冻结风源冷却与临时场寿命。

### 音效

- 12 个 WAV 使用 `QSoundEffect`，资源路径为 `qrc:/assets/audio/<name>.wav`。
- 已接入：振翅、投信、落地、回收、邮箱送达、碰撞扣时、收集风力、释放风力、按钮/复选、成功、失败、彩蛋提示音槽位。
- 音效关闭时 `play()` 直接忽略并停止当前效果；音频不可用不会影响游戏流程。
- 音效开关从存档读取，切换后立即尝试保存；保存失败只提示，不阻塞游戏。

### 存档

- 默认路径：`QStandardPaths::GenericDataLocation()/MigratoryPost/save.json`，Windows 下即 `%LOCALAPPDATA%\MigratoryPost\save.json`。
- JSON 字段：`schema_version = 1`、`unlocked_level`（1～3）、`best_scores`（三项，0 或 300～480）、`sound_enabled`。
- 读取结果：`Normal` / `Missing` / `Corrupt` / `Incompatible` / `ReadWriteError`。缺失使用默认值；损坏、版本不兼容或读取失败时保留原文件、备份为 `.corrupt-<UTC 时间>`，本次会话禁止写回。
- 写入使用 `QSaveFile`（同目录临时文件后替换）。成功结算时更新最高分、解锁下一关并保存；失败不计分、不解锁；退出时再尝试保存一次。
- `ScoreCounter` 同时保留最高分，启动时从 `SaveData` 同步。
- 为便于测试，`Game` 构造函数额外接受可选 `savePath`（默认空，即使用标准路径）。测试使用临时存档并关闭音效。

### 菜单、选关与帮助

- 主菜单显示三关；未解锁按钮禁用，已解锁按钮显示该关最高分。
- 关卡启动前再次检查 `levelId <= unlockedLevel`，避免通过信号绕过解锁。
- 第二、三关当前使用 `levels/level2.json`、`levels/level3.json` 的临时坐标和风源；前两关/第三关的正式坐标仍待 V1.1 坐标表。
- 进入帮助页时保存进入前状态；主菜单进入帮助返回主菜单，暂停页进入帮助返回暂停页。帮助页使用第一关背景作底板。

## 测试

M2 阶段 CTest 为 13 项；M3/M4 后当前共 14 项（新增 `tst_easter`），全部通过：

- 原有 10 项基础上保留 `tst_smoke`、`tst_bird`、`tst_letter`、`tst_delivery`、`tst_collision`、`tst_level`、`tst_score`、`tst_clock`、`tst_game_ui`、`tst_game_flow`。
- 新增 `tst_wind`：风场包含/边界、风源 8 秒刷新、信件风力上限。
- 新增 `tst_save`：缺失默认值、最高分/解锁/音效往返、损坏备份且禁止写回、版本不兼容、字段校验、读取失败。
- 新增 `tst_audio`：预加载、缺失报告、开关。
- `tst_game_ui` 增加关卡锁定/解锁、帮助从主菜单/暂停进入并返回、三关菜单加载。
- `tst_game_flow` 增加风源收集/释放与成功结算后的关卡解锁检查。
- UI 测试通过 `tests/game_test_harness.h` 创建临时存档并关闭音效，不触碰本机真实存档。

## 待确认 / 尚未完成

- **18 个彩蛋**：M3 已实现彩蛋目录、管理器、事件链路和气泡；V1.1 的正式阈值、台词仍缺失，当前使用临时规则，详见 [m3-implementation.md](m3-implementation.md)。
- **正式三关坐标**：第二、三关为临时地图，第一关风源位置也是临时配置；正式坐标表到位后应统一替换三份 JSON。
- 时间耗尽失败仍由领域测试覆盖，未再做满 180 秒的 UI 端到端测试。
- 音频硬件不可用时的静默降级未做人工故障注入验证。
- A/B 开发线、GitHub collaborator、分支保护、Milestones/Issues、Qt Creator 仍按之前的待办状态。
