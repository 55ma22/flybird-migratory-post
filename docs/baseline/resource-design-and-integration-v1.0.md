# 候鸟邮局（FlyBird）资源设计与工程对接文档

**版本**：V1.0 终稿交付版  
**日期**：2026-12-21  
**适用平台**：Windows 10/11 · Qt 6.9 · C++17（64 位）· 单机离线  
**对应基线**：《候鸟邮局面向对象分析文档 V1.0》《候鸟邮局面向对象设计文档 V1.0》《6人桌面版 Flybird 游戏项目角色分配表》

---

## 1. 交付包结构说明

本压缩包已完成资源设计师全部美术设计与工程对接准备，开箱即可直接放入 Qt 6.9 工程根目录使用：

```text
候鸟邮局_美术资源与工程对接总包/
├── 资源设计与工程对接文档.md     # 本文档（面向两名桌面端开发工程师）
├── resources.qrc                  # Qt 资源集合文件，索引 assets/ 下全部 PNG
├── resource_manifest.json         # 资源元数据清单（key / qrc路径 / 逻辑尺寸 / 碰撞框 / 锚点）
├── assets/                        # 【直接接入工程】按 OOP 模块与 OOD 逻辑尺寸裁切的 PNG 资源
│   ├── bird/                      # Bird 小鸟 4 姿态 + 蓄风发光叠加层（32×24）
│   ├── letter/                    # Letter 三封信 A/B/C 火漆信封（20×14）
│   ├── mailbox/                   # Mailbox 三组邮筒 未收/升旗已收（48×36）
│   ├── wind/                      # WindSource（72×72，半径36）与 WindField（160×240）
│   ├── level/                     # 三关横版背景（3200×1080）、邮局小屋、硬障碍石块、安全木顶面、回收点灯笼
│   ├── ui/                        # 音效开/关、风力储存/空槽圆标、彩蛋羊皮纸气泡底板
│   ├── common/                    # missing_placeholder.png（ResourceManager 缺失兜底图）
│   └── audio/                     # 已打包 12 项 WAV 音效文件（44.1kHz, 16-bit PCM）与 AUDIO_README.txt
├── assets_hd/                     # 【高分屏/二次裁切备份】同套手绘透明底高清原尺寸切图
└── design_reference/              # 【美术参考】3 张原始完整手绘水彩概念设定图
```

> **美术风格**：温暖手绘水彩 / 厚涂绘本风（低对比度柔和背景 + 清晰轮廓前景），确保 `Bird`、`Letter`、`Mailbox`、`StaticObstacle` 在飞行与快速投递中一眼可辨。

---

## 2. 按 OOP 模块拆分的资源清单与尺寸对照

所有逻辑尺寸严格对齐 OOD 第 4 章类图与参数表（单位：逻辑像素）。**图片内视觉主体居中对齐，碰撞判定以 OOD 数值为准**。

### 2.1 配送核心模块（`Bird` / `Letter` / `Mailbox`）

| 资源键名（`key`） | QRC 路径 | 逻辑尺寸 | 碰撞/交互框 | 所属类 | 说明 |
| :--- | :--- | :---: | :---: | :--- | :--- |
| `bird/idle` | `:/assets/bird/bird_idle.png` | 32×24 | 24×18 居中 | `Bird` | 待机姿态（朝右；向左飞由代码水平镜像） |
| `bird/flap_up` | `:/assets/bird/bird_flap_up.png` | 32×24 | 24×18 居中 | `Bird` | 振翅向上 |
| `bird/flap_down` | `:/assets/bird/bird_flap_down.png` | 32×24 | 24×18 居中 | `Bird` | 振翅向下 |
| `bird/glide` | `:/assets/bird/bird_glide.png` | 32×24 | 24×18 居中 | `Bird` | 滑翔姿态 |
| `bird/wind_glow` | `:/assets/bird/bird_wind_glow.png` | 32×24 | 无碰撞 | `Bird` | 储存风力 `0/1` 时的青色发光指示层 |
| `letter/a_pending` | `:/assets/letter/letter_a.png` | 20×14 | 20×14 | `Letter` | A 信（红色火漆）通用/待取/飞行/落地 |
| `letter/b_pending` | `:/assets/letter/letter_b.png` | 20×14 | 20×14 | `Letter` | B 信（蓝色火漆）通用/待取/飞行/落地 |
| `letter/c_pending` | `:/assets/letter/letter_c.png` | 20×14 | 20×14 | `Letter` | C 信（绿色火漆）通用/待取/飞行/落地 |
| `mailbox/a_empty` | `:/assets/mailbox/mailbox_a_empty.png` | 48×36 | 48×36 | `Mailbox` | 红邮筒 A（关门未收件） |
| `mailbox/a_received` | `:/assets/mailbox/mailbox_a_received.png` | 48×36 | 已锁定 | `Mailbox` | 红邮筒 A（开门升旗已收件） |
| `mailbox/b_empty` | `:/assets/mailbox/mailbox_b_empty.png` | 48×36 | 48×36 | `Mailbox` | 蓝邮筒 B（关门未收件） |
| `mailbox/b_received` | `:/assets/mailbox/mailbox_b_received.png` | 48×36 | 已锁定 | `Mailbox` | 蓝邮筒 B（开门升旗已收件） |
| `mailbox/c_empty` | `:/assets/mailbox/mailbox_c_empty.png` | 48×36 | 48×36 | `Mailbox` | 绿邮筒 C（关门未收件） |
| `mailbox/c_received` | `:/assets/mailbox/mailbox_c_received.png` | 48×36 | 已锁定 | `Mailbox` | 绿邮筒 C（开门升旗已收件） |

> 提示：为了避免重复切图占用包体，`letter_a/b/c.png` 可由 `Letter` 在 `PendingPickup` / `Carried` / `InFlight` / `Landed` 四态共用，配合代码中轻度透明/旋转/缩放反馈区分状态（`Delivered` 后退出场景显示）。

### 2.2 场景与风场模块（`Level` / `StaticObstacle` / `WindSource` / `WindField`）

| 资源键名（`key`） | QRC 路径 | 逻辑尺寸 | 锚点 | 所属类 | 说明 |
| :--- | :--- | :---: | :---: | :--- | :--- |
| `level/bg_1` | `:/assets/level/bg_level_1.png` | 3200×1080 | 左上角 | `Level` | 第 1 关：晨曦海滨 |
| `level/bg_2` | `:/assets/level/bg_level_2.png` | 3200×1080 | 左上角 | `Level` | 第 2 关：青山古镇峡谷 |
| `level/bg_3` | `:/assets/level/bg_level_3.png` | 3200×1080 | 左上角 | `Level` | 第 3 关：暮色灯塔悬崖 |
| `level/post_office` | `:/assets/level/post_office_zone.png` | 180×200 | 左上角 | `Level` | 邮局区域 `x=60~240, y=840~1040` |
| `level/obstacle_hard` | `:/assets/level/obstacle_hard_tile.png` | 64×64 | 左上角 | `StaticObstacle` | 硬障碍石块（可平铺），触碰扣 5 秒 |
| `level/obstacle_safe_top` | `:/assets/level/obstacle_safe_top.png` | 64×16 | 左上角 | `StaticObstacle` | 苔藓安全木顶面覆层（可站立） |
| `level/recovery_point` | `:/assets/level/recovery_point.png` | 48×64 | 底部居中 | `StaticObstacle` | 金色灯笼回收点标记 |
| `wind/source_available` | `:/assets/wind/wind_source_available.png` | 72×72 | 中心 | `WindSource` | 风团可用（收集半径 36） |
| `wind/source_cooldown` | `:/assets/wind/wind_source_cooldown.png` | 72×72 | 中心 | `WindSource` | 收集后 8 秒冷却虚线环 |
| `wind/field_fixed` | `:/assets/wind/wind_field_fixed.png` | 160×240 | 中心 | `WindField` | 固定上升气流场 |
| `wind/field_temp` | `:/assets/wind/wind_field_temp.png` | 160×240 | 中心 | `WindField` | 临时上升气流场（寿命 4 秒） |

### 2.3 UI、彩蛋与兜底模块（`GameUi` / `EasterEggManager` / `ResourceManager`）

| 资源键名（`key`） | QRC 路径 | 尺寸 | 锚点 | 所属类 | 说明 |
| :--- | :--- | :---: | :---: | :--- | :--- |
| `ui/sound_on` | `:/assets/ui/icon_sound_on.png` | 32×32 | 中心 | `GameUi` | 音效开启圆标 |
| `ui/sound_off` | `:/assets/ui/icon_sound_off.png` | 32×32 | 中心 | `GameUi` | 音效关闭圆标 |
| `ui/wind_stored` | `:/assets/ui/icon_wind_stored.png` | 32×32 | 中心 | `GameUi` | HUD 已储存风力 `1` |
| `ui/wind_empty` | `:/assets/ui/icon_wind_empty.png` | 32×32 | 中心 | `GameUi` | HUD 未储存风力 `0` |
| `ui/bubble_bg` | `:/assets/ui/bubble_bg.png` | 240×64 | 底部居中 | `EasterEggManager` | 彩蛋羊皮纸气泡底板（2 秒展示，不进入碰撞） |
| `common/missing` | `:/assets/common/missing_placeholder.png` | 32×32 | 中心 | `ResourceManager` | 图片缺失兜底棋盘图 |

---

## 3. Qt 6.9 工程集成方式

1. 将本包内的 `assets/` 与 `resources.qrc` 复制到 Qt 工程根目录。
2. **CMake 构建**（推荐）：
   ```cmake
   set(CMAKE_AUTORCC ON)
   target_sources(FlyBird PRIVATE resources.qrc)
   ```
   **qmake 构建**（如沿用 `.pro`）：
   ```qmake
   RESOURCES += resources.qrc
   ```
3. 代码中统一通过 `QPixmap(":/assets/...")` 或读取 `resource_manifest.json` 预加载至 `ResourceManager` 缓存。**禁止使用本地绝对路径**。
4. 如需在高分屏（125% / 150% / 200% DPI）下获得更锐利的图标或精灵显示，可直接从 `assets_hd/` 中取对应文件替换 `assets/` 中的同名文件（`QGraphicsPixmapItem::setScale()` 或 `QPainter` 目标矩形仍按逻辑尺寸绘制）。
5. **命名与替换规则**：所有文件均为小写英文、数字、下划线，后续微调直接**同名覆盖**并重新编译即可。

---

## 4. 窗口分辨率适配与层级顺序

- **逻辑世界恒定 `3200×1080`**：窗口缩放只通过 `QGraphicsView` 变换适配视口，不改变任何实体世界坐标和碰撞数值。
- **HUD 固定在视口层**：主菜单、装载页、计时器、携带数量、风力槽、音效开关和 2 秒彩蛋气泡不随世界缩放变形，兼容 `1280×720` 与 `1920×1080` 常见桌面分辨率。
- **渲染 Z-order（从底到顶）**：
  1. 固定关卡背景（`bg_level_*.png`）
  2. 固定/临时上升气流（`wind_field_*.png`）
  3. 邮局小屋（`post_office_zone.png`）、硬障碍石块（`obstacle_hard_tile.png`）、安全木顶面（`obstacle_safe_top.png`）
  4. 回收点灯笼（`recovery_point.png`）、邮箱（`mailbox_*.png`）
  5. 风源（`wind_source_*.png`）
  6. 信件（`letter_*.png`）
  7. 小鸟（`bird_*.png` + 蓄风发光 `bird_wind_glow.png`）
  8. 视口 HUD、提示文字与彩蛋气泡（`bubble_bg.png`）

---

## 5. 与两名桌面端开发工程师的对接清单

### 5.1 开发工程师 A（角色与输入线：`Bird` / `Letter` / `DeliveryTask`）
- 接入 `bird/*` 五张 PNG，验证 `32×24` 显示图与 `24×18` 居中碰撞框对齐，朝左飞行时用 `QTransform().scale(-1, 1)` 水平镜像。
- 接入 `letter/{a,b,c}.png`（对应红/蓝/绿火漆信封），在装载页和 HUD 中同步显示字母 `A / B / C` 与颜色双编码。
- 在 `Bird` 储存风力为 `1` 时叠加 `bird_wind_glow.png`，并在 HUD 切换 `icon_wind_stored.png` / `icon_wind_empty.png`。

### 5.2 开发工程师 B（场景与系统线：`Level` / `StaticObstacle` / `Mailbox` / `Wind*` / `SaveData` / `EasterEggManager`）
- 接入三关背景 `bg_level_{1,2,3}.png`（`3200×1080`）与 `post_office_zone.png`（放置在 `x=60~240, y=840~1040`）。
- 障碍物硬碰撞面使用 `obstacle_hard_tile.png`，顶部可站立安全面叠加 `obstacle_safe_top.png`，不可达表面关联回收点处放置 `recovery_point.png`。
- 邮箱未收件用 `mailbox_{a,b,c}_empty.png`，收到匹配信件后切换为 `mailbox_{a,b,c}_received.png`。
- 风源可用/8秒冷却切换 `wind_source_available.png` / `wind_source_cooldown.png`；固定场与临时场分别渲染 `wind_field_fixed.png` / `wind_field_temp.png`（均不随风源收集销毁固定场）。
- `ResourceManager` 在任意图片缺失时回退到 `missing_placeholder.png` 并记录缺失 key。

### 5.3 首次联调拍板事项
1. `QGraphicsView` 视口最终采用“横向滚动跟随小鸟”还是“整张 `3200×1080` 等比缩放一屏展示”。
2. 三关障碍物、邮箱、风源与回收点的精确坐标表（确认后无需改美术，直接按坐标摆放构件）。
3. `ResourceManager` 是否直接解析 `resource_manifest.json` 自动预加载。
4. 12 项 `.wav` 音效文件（振翅、投信、落地、回收、收件、碰撞、收集/释放风力、按钮、成功、失败、彩蛋提示音）已全部生成并放入 `assets/audio/`，同时写入 `resources.qrc` 与 `resource_manifest.json`（详情见 `assets/audio/AUDIO_README.txt`）。
5. 18 个情境彩蛋的具体台词与触发场景需由项目经理从《需求规格说明书 V1.1》同步，本包已预留通用 `bubble_bg.png` 气泡底板与 `sfx/easter_egg_chime.wav` 键名。
