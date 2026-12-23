# SRS V1.1 整合记录（scheme A）

记录时间：2026-12-23。本记录描述把正式需求规格说明书 V1.1 与协作者 PR 中的正式内容整合进当前 `main` 主干（层级架构、14 项 CTest、M4 发布流程）的结果。没有直接合并旧 PR `feat/desktop-client`。整合后根据试玩反馈把小鸟显示从 48×36 放大为 96×72（碰撞盒仍为 24×18），修订明细见 [playtest-feedback.md](playtest-feedback.md)。

## 输入与基线

- 基线：`origin/main` 的 M4 提交 `09e3add`（`feat: 完成 M3 彩蛋系统并收口 M4 测试与发布`）。
- 整合分支：`feat/srs-v11`。
- 正式需求：[SRS-v1.1.docx](../baseline/SRS-v1.1.docx)（来自协作者仓库与课程目录，185,719 字节）。
- 正式关卡数据：由协作者 PR 的 `config/levels.json` 转换为 `levels/level1.json`～`level3.json`。
- 保留内容：`FlyBirdCore` / `FlyBirdShell` / `FlyBird` / 14 个测试目标、四层代码结构、`Game`（`QGraphicsView`）与 `GameUi`（QWidget 覆盖层）实现方式、M4 的 `windeployqt` 发布流程；小鸟显示在整合时为 48×36，试玩反馈修订后为 96×72，碰撞盒始终为 24×18。

## 正式关卡与配置

三关替换为正式名称、坐标与收件地址提示，统一为世界 3200×1080、地面 `groundY=1040`、邮局 `(60,840,180,200)`、出生点 `(140,980)`、限时 180 秒：

| 关卡 | 名称 / 副标题 | 邮箱 A/B/C | 风源 | 回收台 |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 林间初投 / 晨曦林间 | A(760,1004) B(1466,364) C(2866,744) | 1 个，标记 (1000,600) | r1(300,1040)、r2(2300,1040) |
| 2 | 峡谷借风 / 青山古镇峡谷 | A(1320,1004) B(2520,364) C(2900,1004) | 2 个，(900,700)、(1750,720) | r1(320,1040)、r2(2150,1040) |
| 3 | 山顶急件 / 暮色灯塔悬崖 | A(950,1004) B(1460,304) C(2750,664) | 2 个，(800,760)、(1500,430) | r1(330,1040)、r2(1550,1040)、r3(2700,1040) |

- 每关的障碍、安全顶面、窄道、风场矩形与 `recoveryPointId` 与协作者配置一致；邮箱 `hint` 写入 JSON，供装载页与提示使用。
- 关卡 JSON 仍是唯一数据源（`levels/level1.json`～`level3.json`，通过 `levels.qrc` 编入可执行文件）。
- `Level` 增补 `subtitle()`、`description()`、`groundY()`；`Mailbox` 增补 `hint()`；`LevelRepository` 支持这些可选字段并保持旧测试关卡兼容（无 `groundY` 时默认为世界高度）。

## 18 个官方彩蛋

- `EasterEggCatalog.cpp` 已替换为 SRS V1.1 的 18 条官方台词（EG-01～EG-18），不再保留临时规则。
- `EasterEggManager` 改为展示管理器：`startRound(levelId, isRetry)` 只清本挑战局标记，EG-15/EG-16 的会话计数与展示标记按关卡跨重试保留；`request(eggId)` 检查是否已展示和真实时间 8 秒冷却，成功才记录；`noteManualPause()` / `noteRetry()` 统计会话内主动暂停和重试次数；`selectCandidate()` 保留 EG-10/11 同现时取 EG-11 的规则。
- 气泡 2 秒、8 秒展示冷却使用真实时间（`QDateTime::currentMSecsSinceEpoch()` 与 `GameUi` 的 `QTimer`），不随暂停冻结；游戏暂停/装载时仍可自然到期。
- 触发判定在 `Game` 中维护运行秒、滑窗和边沿状态：
  - EG-01 空手按 Q 三次（5 运行秒窗）；EG-02 无储风按 E 三次（5 运行秒窗）；EG-03 有储风且临时风场仍在时按 E；
  - EG-04 已储风时 20 运行秒内三次从可用风团 36 像素外跨入；EG-05 装载页勾选数由 ≥1 变 0；
  - EG-06 A/D 同时按住 2 运行秒；EG-07 空格持续按住 2 运行秒；EG-08 安全地面/安全台站稳 15 运行秒且无操作；
  - EG-09 持续朝左右边界输入或位于顶部边界 3 运行秒；EG-10 未送达信首次进入错误邮箱；EG-11 同一封信第三次进入同一错误邮箱（离开再进）；
  - EG-12 同一封信同局第三次投出未送达、落稳、再拾回；EG-13 携带 3 封在窄道内 10 运行秒内三次独立硬障碍接触；
  - EG-14 送达数为 0 时累计第三次离开邮局 ≥1 秒后再进入；EG-15 本会话同关累计第 5 次主动暂停（暂停页茶杯文字）；EG-16 本会话同关累计第 5 次重试（重试后的装载页）；
  - EG-17 第三封送达后 15 运行秒仍未返航；EG-18 三封送达且剩余时间 >0 回到邮局成功结算（成功页）。
- 展示冲突：彩蛋气泡与底部提示条分区显示，彩蛋不压住关键提示；运行中气泡显示在 HUD/信件栏下方。装载/暂停/成功页的页面彩蛋气泡改为插入当前面板顶部的紧凑提示条（`pageBubble` 属性），不再使用全屏悬浮气泡遮挡面板标题。失焦或页面切换会关闭当前气泡且不重放；被拦截的彩蛋不排队、不标记。
- 未强制实现的可选视觉：EG-06 左右张望、EG-08 收翅待机、EG-17 返航箭头上的小房子/月亮装饰；这些不影响判定、任务或成绩。

## 操作、HUD 与页面

- 键盘：A/D 移动，空格按一次振翅一次（最小间隔 0.18 秒），Q 投当前信（最小间隔 0.25 秒），E 释放风力，P/Esc 暂停/继续，R 在暂停或结算页重试；运行中 R 不处理。额外保留 1/2/3 快速选信作为辅助键位。
- 鼠标：顶部信件栏按 A/B/C 显示五态（待取/携带/飞行/落地/送达）并突出当前选中，点击携带信可切换；邮局区有待取信且携带 <3 时显示“取信”按钮，点击进入补装装载页；补装可取消回运行，不重置剩余时间。
- HUD：得分、剩余时间、携带数、送达数、当前目标、风力储存图标、信件栏、取信按钮；方向箭头指向当前选中信的目标邮箱，全部送达后指向邮局。
- 初始装载页：列出信件、收件提示（来自邮箱 `hint`）、待取状态与勾选；未勾选时“出发”禁用。
- 暂停页：继续游戏、查看玩法、重试本关、返回主菜单、退出游戏，并显示常用键位；第 5 次主动暂停时出现茶杯提示。
- 成功页：送达 3/3、有效用时、碰撞次数、剩余有效时间、最终得分、历史最高分、新纪录、下一关/重试/返回主菜单/退出；第 3 关显示“全部完成”且不显示下一关。
- 失败页：时间用尽、已送达数量、用时、重试/返回主菜单/退出，不显示分数奖励。
- 帮助页：解释带得越多越吃力、信件可受风托起、投偏后可拾回、送完后返回邮局；列出实际按键与鼠标操作。
- 30 秒提醒：首次剩余 ≤30 秒时显示文字并播放提醒音。

## 核心行为修正

- 固定步长 1/60 秒；每步先推进任务时间，剩余时间耗尽立即失败，不再确认同一步的送达/返航；碰撞扣时后再检查一次耗尽，确保“剩余 2 秒碰撞”和“最后送达与耗尽同更新”都判失败。
- 只有硬障碍的新接触扣 5 秒；安全顶面、地面可站立不扣时；世界左右与顶部边界只限位不扣时；同一连续接触只扣一次，同一步多个新硬障碍只扣一次。
- 信件：先判匹配邮箱接触/重叠（InFlight 与 Landed 均可送达），再判错误邮箱与实体表面；错误邮箱不确认送达并提示“不匹配，请投到对应邮箱”；出界或不可达表面移至指定/最近回收台，落点按回收台表面减去信件半高（7），并显示“信件已移至回收台”；落地 0.5 秒后、鸟中心距信中心 ≤48 且携带 <3 自动拾回。
- 信件最大下落速度 360；小鸟增加 `grounded()` 状态（站立/地面/安全顶为 true，振翅与未支撑下坠为 false）；`DeliveryTask::recoverLetter` 拒绝携带已达 3 封时拾回。
- 存档：目录仍为 `%LOCALAPPDATA%\MigratoryPost\save.json`，字段 `schema_version` / `unlocked_level` / `best_scores` / `sound_enabled`。字段缺失或类型/范围异常时按该字段默认值处理并忽略未知字段；仅 JSON 无法解析或版本不支持时保留原文件并提示“记录无法读取，本次使用默认进度”，本次会话不写回；读取后按最高分校正解锁（最高已完成关之后一关纳入解锁，上限 3）；写入失败提示“记录暂时无法保存”，保留内存进度，后续可重试。
- 窗口关闭时尝试保存（写入阻止状态下不覆盖原文件）；失焦自动暂停且不自动恢复，不触发按键。

## 验证

- Debug（`C:/Users/Lenovo/flybird_build_int`）与 Release（`C:/Users/Lenovo/flybird_build_rel`）均构建成功。
- Offscreen CTest：**14/14 通过**（Debug 与 Release）。Release 构建目录内存在旧部署的 `platforms/qwindows.dll`，运行 offscreen 测试时需设置 `QT_PLUGIN_PATH=C:/Qt/6.9.2/mingw_64/plugins`（测试进程会优先在应用目录找平台插件）；Debug 构建目录无该问题。
- 真实 Windows 平台：`tst_game_ui` **8/8 通过**、`tst_game_flow` **9/9 通过**（1920×1080、150% DPI，另含 960×540 最小窗口下的装载/帮助/结果/暂停页面适配验证），并重新生成界面截图（菜单、装载、运行、暂停、重试、帮助、三关装载、彩蛋气泡、结果页与最小窗口页面）。
- `tst_easter` 已按新管理器重写并保留 5 个测试槽；`tst_game_flow` 的补装流程改为点击“取信”按钮，并新增 `loadoutHelpReturnsToLoadout`、`resultPageFitsMinimumWindow`、`pagesFitMinimumWindow`；`tst_game_ui` 的彩蛋用例改为装载页取消全部勾选触发 EG-05；`tst_level` 改为正式关卡名/回收点/风源数量；`tst_save` 改为宽松字段回退与解锁校正；`tst_letter` 新增最大下落速度 360 的用例；`tst_smoke` 新增 `birdDisplayIsReadable`（96×72 显示、24×18 碰撞）。`DeliveryTask::recoverLetter` 增加了携带 <3 的守卫（由于一局只有 3 封信且只有落地信可拾回，该守卫在正常流程下是防御性的，未单独构造不可达用例）。

## 本机构建与测试

```powershell
$env:PATH = 'C:\Qt\6.9.2\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;' + $env:PATH
cmake -S . -B C:/Users/Lenovo/flybird_build_rel -G Ninja `
  -DCMAKE_PREFIX_PATH=C:/Qt/6.9.2/mingw_64 `
  -DCMAKE_MAKE_PROGRAM=C:/Qt/Tools/Ninja/ninja.exe `
  -DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe `
  -DCMAKE_BUILD_TYPE=Release -DFLYBIRD_BUILD_TESTS=ON
cmake --build C:/Users/Lenovo/flybird_build_rel
$env:QT_PLUGIN_PATH = 'C:/Qt/6.9.2/mingw_64/plugins'
ctest --test-dir C:/Users/Lenovo/flybird_build_rel --output-on-failure
```

- CMake 在本机中文工程路径下会崩溃；构建目录必须是 ASCII 路径，且需显式指定 Ninja 与 `g++`。
- 源码目录本身保持课程目录路径，不依赖 `D:\flybird-dev\src` 链接。

## 发布包

- 部署目录：`E:\新桌面\Learning\software programming\dist\FlyBird-SRS-v1.1-win64`
- 压缩包：`E:\新桌面\Learning\software programming\dist\FlyBird-SRS-v1.1-win64.zip`（45,683,388 字节，含 2026-12-23 试玩反馈修订）
- SHA-256：`e014a5b6def35a3c158e479134cbd1d41720ae7b3aa91d3930644c914cf3e1a7`
- 部署命令：`windeployqt --release --compiler-runtime --no-translations --dir <部署目录> <部署目录>\FlyBird.exe`
- 已在仅含 `C:\Windows\System32;C:\Windows` 的 PATH 下验证独立启动，进程存活；未做代码签名。

## 已知偏差与待确认

- 窗口与逻辑视口：SRS V1.1 写默认窗口 960×720、逻辑视口 960×540 等比留边；当前保留主干的 1280×720 视图与“视口高度适配 + 横向跟随”镜头，未改为 960×540 逻辑视口留边。核心世界坐标、碰撞、速度和交互区域不随窗口改变，但屏幕像素与逻辑像素的映射与 SRS 描述不同；如验收严格要求 960×540 逻辑视口，需要单独调整相机与 UI 布局。
- 保留 1/2/3 选信作为辅助键；SRS 主要要求鼠标点击信件栏。
- 运行中的彩蛋气泡显示在 HUD/信件栏下方，与资源文档标注的“底部居中”不同；页面彩蛋气泡改为面板内提示条以避免遮挡标题。本轮按试玩反馈把小屏/最小窗口下的暂停页 HUD 隐藏（暂停面板自身显示送达数与剩余时间）。
- 未做长时间（2 小时）稳定性、100 次暂停/50 次重试压力测试与真实音频硬件故障注入；未创建 GitHub Release。
- 仓库为公开仓库（课程项目无需保密）；协作者旧 PR #1 仍保留不合并，本整合以 `feat/srs-v11` 分支提交。
