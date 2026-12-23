# 试玩反馈修订（2026-12-23）

本轮依据两类反馈做界面与引导修订：

1. 组内试玩体验：小鸟相对场景太小看不清；玩法说明不够直观，需要读两三遍才能理解。
2. 测试工作总结报告（`FLYBIRD-测试工作总结报告.docx`，由测试同学用 AI 整理）。其中 BUG-014（结果页按钮文字被截断）与 BUG-015（静音后音效开关不明显）经复现/核对后修复或加固。

## 修改内容

- 小鸟可读性：显示尺寸由 48×36 放大到 **96×72**，碰撞盒仍为 24×18；第一轮只改显示层，振翅初速与关卡布置在第二轮按新反馈调整。运行时替换为 `art_source/assets_hd/bird/` 下的五张高清姿态图，`birdPixmap()` 保持宽高比缩放并加 3px 深色轮廓，避免在浅色背景上看不清。
- HUD：音效按钮增加可读文字“音效 开/关”并加宽；风力图标旁增加“风 0/1（E 放风）”；目标文字改为“目标：A 邮箱（Q 投信）”/“目标：飞回邮局”。
- 玩法说明：
  - 帮助页改为“一句话 + 五步（装信/飞行/投信/拾回/返航）+ 按键 + 小提示”的富文本排版；
  - 装载页顶部增加三步提示框，并新增“查看玩法”按钮（返回后回到装载页，不误触发 EG-05）；
  - 暂停页补充暂停次数与常用键位说明。
- 结算页：按钮与详情更紧凑；失败页只显示送达数与用时；成功页保留送达、有效用时、碰撞次数、剩余有效时间、历史最高分、新纪录与“下一关/重试本关/返回主菜单/退出游戏”。
- 彩蛋气泡：运行中仍在 HUD/信件栏下方；装载/暂停/成功页的页面彩蛋气泡改为插入当前面板顶部的紧凑提示条，不再遮挡标题或按钮。失焦、帮助切换、暂停、装载、结算、重开等场景切换会关闭当前气泡且不重放。
- 小窗口适配：暂停页隐藏 HUD（暂停面板自身已显示送达数与剩余时间），HUD/信件栏/底部提示条设为不可压缩高度，960×540 下页面按钮仍在窗口内。

## 第二轮：振翅高度与地图密度（2026-12-23）

试玩反馈：每次按空格飞的高度太低；场景里的风场和障碍分布不合理，整个地图很空。本轮据此调整了物理参数与三关布置。

- 振翅初速由 SRS V1.1 的 `-300` 提高到 **`-420`**（`BirdFlapBase`），重力 `900 + 120n`、每封载重对振翅的 `+30` 衰减、0.18 秒冷却保持不变。从起跳瞬间重新计算，单次按空格的最高上升约为：0 封 98.0 像素、1 封 74.6 像素、2 封 56.8 像素、3 封 43.2 像素；连续按 3 秒分别可爬升约 999 / 873 / 747 / 621 像素。这是对 SRS V1.1 AT-02 验收参数的主动偏离，已同步记入 [srs-v11-integration.md](srs-v11-integration.md#已知偏差与待确认)。
- 关卡：保持每关邮箱、邮局、出生点、回收台与窄道范围不变，增补并重排硬障碍与安全平台，风源数量仍为 1 / 2 / 2。第一关 17 个障碍、第二关 19 个、第三关 26 个，平台沿出生点、中段和邮箱路线逐层分布，不再集中在少数位置。
- 风场：`L2.wind.2` 的标记点从 `(1750,720)` 移到 `(1190,440)`，固定风场矩形改为 `(1110,320,160,240)`；`L3.wind.2` 的标记点从 `(1500,430)` 移到 `(1680,360)`，固定风场矩形改为 `(1600,240,160,240)`。两处都放在对应上层窄道入口的左侧，避开平台与硬柱，玩家可以从风源借力进入窄道；`L1.wind.1`、`L2.wind.1` 与 `L3.wind.1` 位置不变。
- 数据校验：`_update_maps.py` 检查障碍与邮箱、邮局、出生点、回收台不相交，障碍之间不重叠、全部在 3200×1080 内，并检查风源 marker 为 field 中心；`_preview_maps.py` 生成三关俯视预览后人工检查分布。完整增补清单以 `levels/level1.json`～`level3.json` 为准。
- 测试：`tst_bird` 的振翅初速期望改为 `-420`，并新增 `flapRiseDecreasesWithLoad`（0 封单次上升 > 90 像素，3 封上升更小且 > 35 像素）；`tst_game_ui` 新增 `allLevelsRunningPreview`，依次启动三关并截图确认地图与风场可见。Debug 构建后 Offscreen CTest **14/14 通过**。

## 对测试报告的处理

- BUG-014（结果页按钮文字截断）：将结果面板改为更紧凑的布局，新增 960×540 最小窗口下的 `resultPageFitsMinimumWindow` 与 `pagesFitMinimumWindow` 测试，检查按钮边界。
- BUG-015（音效开关不明显）：HUD 音效按钮现在同时显示图标与“音效 开/关”文字。
- 报告中的部分描述与当前实现不一致，未按报告改动：当前没有 `EasterEggManager::evaluate()` 接口；SRS 当前只对硬障碍接触扣时，不是上下边界；存档字段为 `schema_version` / `unlocked_level` / `best_scores` / `sound_enabled`（不是 camelCase）；交付包体积以实际压缩包和校验文件为准。
- 仍未做的验证：2 小时稳定性、100 次暂停 / 50 次重试压力测试、真实音频硬件故障注入；这些在报告里属于长期或故障注入项，本轮未复测。

## 验证

- 构建目录：`C:/Users/Lenovo/flybird_build_int` 与 `C:/Users/Lenovo/flybird_build_rel`（均为 Release 配置）。
- Offscreen CTest：两个构建目录均 **14/14 通过**（Release 测试需设置 `QT_PLUGIN_PATH=C:/Qt/6.9.2/mingw_64/plugins`）。
- 真实 Windows 平台：`tst_game_ui` **9/9 通过**，`tst_game_flow` **9/9 通过**（新增 `loadoutHelpReturnsToLoadout`、`resultPageFitsMinimumWindow`、`pagesFitMinimumWindow`、`allLevelsRunningPreview`）。
- 重新生成截图到临时目录 `C:\Users\Lenovo\AppData\Local\Temp\flybird_shots_round4_rel`（17 张：01～10 来自 `tst_game_ui`，11～14 来自 `tst_game_flow`，15-level1/2/3-running 来自 `tst_game_ui`）。
- 新测试包：`E:\新桌面\Learning\software programming\dist\FlyBird-SRS-v1.1-win64.zip`（45,686,213 字节，SHA-256 `5910c242927c47950445170c4aa77feb732468f259d0b6b361e4c5b95c425096`），部署目录同名；已解压到临时目录并在仅含 `C:\Windows\System32;C:\Windows` 的 PATH 下验证可独立启动。
- 第一轮不改变 SRS V1.1 的关卡、任务规则、彩蛋触发条件与存档结构；第二轮的振翅初速 `-300 → -420`、障碍增补与 `L2.wind.2`/`L3.wind.2` 重排属于按试玩反馈的主动偏离，已记入 [srs-v11-integration.md](srs-v11-integration.md#已知偏差与待确认)。

## 相关文件

- `src/domain/GameConstants.h`（鸟显示尺寸与振翅初速）
- `src/presentation/GameUi.cpp` / `GameUi.h`（HUD、帮助、页面气泡、暂停页）
- `src/control/Game.cpp`（帮助返回、场景切换关闭气泡）
- `tests/tst_smoke.cpp`、`tests/tst_bird.cpp`、`tests/tst_game_flow.cpp`、`tests/tst_game_ui.cpp`
- `levels/level1.json`、`levels/level2.json`、`levels/level3.json`（第二轮障碍与风场）
- `resource_manifest.json`（鸟逻辑显示尺寸 96×72，碰撞 24×18）
- `assets/bird/*.png`（HD 素材副本）
