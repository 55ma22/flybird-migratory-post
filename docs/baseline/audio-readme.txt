《候鸟邮局》12 项游戏音效清单（已全部打包，WAV PCM 16-bit, 44.1kHz, 单声道）
========================================================================
- flap.wav                170 ms   sfx/flap               小鸟振翅
- letter_launch.wav       220 ms   sfx/letter_launch      按 Q 投信
- letter_land.wav         140 ms   sfx/letter_land        信件落地
- letter_recover.wav      280 ms   sfx/letter_recover     拾回/回收信件
- mailbox_deliver.wav     460 ms   sfx/mailbox_deliver    邮箱成功收件
- collision_penalty.wav   320 ms   sfx/collision_penalty  硬障碍/边界碰撞扣 5 秒
- wind_collect.wav        400 ms   sfx/wind_collect       收集风源
- wind_release.wav        680 ms   sfx/wind_release       按 E 释放临时风场
- ui_click.wav             70 ms   sfx/ui_click           按钮/装载页交互
- level_success.wav       950 ms   sfx/level_success      关卡成功返航
- level_fail.wav          780 ms   sfx/level_fail         超时失败
- easter_egg_chime.wav    480 ms   sfx/easter_egg_chime   彩蛋提示音（服从总音效开关）

调用说明：Qt Multimedia 通过 :/assets/audio/<name>.wav 加载，全部服从 soundEnabled 开关。
