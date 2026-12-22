# 本机 Windows 构建环境

记录时间：2026-12-22。适用于当前这台开发机。其他机器按同样的版本安装 Qt，并自行调整路径。

## 为什么使用 `D:\flybird-dev`

本机实测：**CMake 3.30.5 + MinGW 13.1 在包含中文的工程路径/工具链路径下会崩溃或无法写临时文件**。改用纯 ASCII 路径后配置、构建、测试均正常。因此当前开发机用 `D:\flybird-dev` 作为工具链和构建入口，工程真身仍在课程目录中。

| 用途 | 路径 |
| :--- | :--- |
| 工程真身（Git 仓库） | `D:\软件工程与项目管理课程\flybird-migratory-post` |
| 进入构建的 ASCII 源码入口（目录联结） | `D:\flybird-dev\src` |
| Qt 6.9.2（MinGW 64-bit，含 QtMultimedia） | `D:\flybird-dev\qt\6.9.2\mingw_64` |
| MinGW 13.1.0 | `D:\flybird-dev\mingw1310_64` |
| CMake 3.30.5 | `D:\flybird-dev\CMake_64` |
| Ninja 1.12.1 | `D:\flybird-dev\Ninja` |
| 构建目录（Debug） | `D:\flybird-dev\build` |
| 构建目录（Release） | `D:\flybird-dev\build-release` |
| 发行包目录 | `D:\flybird-dev\dist\FlyBird` |
| 构建临时目录 | `D:\flybird-dev\tmp` |

`D:\flybird-dev\src` 是指向工程真身的目录联结（junction）。如果课程目录移动或删除了这个链接，用下面命令重建：

```powershell
cmd /c mklink /J D:\flybird-dev\src "D:\软件工程与项目管理课程\flybird-migratory-post"
```

## 构建、测试、运行

在 Windows 终端（PowerShell）中执行：

```powershell
$dev = 'D:\flybird-dev'
$env:PATH = "$dev\mingw1310_64\bin;$dev\qt\6.9.2\mingw_64\bin;$dev\Ninja;$env:PATH"

& "$dev\CMake_64\bin\cmake.exe" -S "$dev\src" -B "$dev\build" -G Ninja `
    -DCMAKE_BUILD_TYPE=Debug `
    -DCMAKE_PREFIX_PATH="$dev\qt\6.9.2\mingw_64" `
    -DCMAKE_CXX_COMPILER="$dev\mingw1310_64\bin\g++.exe" `
    -DCMAKE_MAKE_PROGRAM="$dev\Ninja\ninja.exe"

& "$dev\CMake_64\bin\cmake.exe" --build "$dev\build"
& "$dev\CMake_64\bin\ctest.exe" --test-dir "$dev\build" --output-on-failure
& "$dev\build\FlyBird.exe"
```

- 如果当前终端的 `TEMP/TMP` 不可写，可先把它们设为 `D:\flybird-dev\tmp`。
- 不要用 `D:\软件工程与项目管理课程\...` 直接运行 CMake；在本机上应使用 `D:\flybird-dev\src` 这个 ASCII 入口。
- 生成的可执行文件是 `D:\flybird-dev\build\FlyBird.exe`。
- Release 可执行文件是 `D:\flybird-dev\build-release\FlyBird.exe`；发行目录与 zip 由 `windeployqt` 生成，见 [m4-release.md](m4-release.md)。

## 当前工具链版本

- Qt：6.9.2，MinGW 64-bit，额外安装了 `qtmultimedia`（安装器自动带上了 qtdeclarative、qtsvg、qttools、qttranslations 等依赖）
- 编译器：MinGW 13.1.0
- CMake：3.30.5
- Ninja：1.12.1

## 验证记录

- 2026-12-22：M0 阶段 `FlyBird` 空窗口与资源冒烟测试构建成功。
- 2026-12-22：M1 主链构建成功，目标为 `FlyBirdCore`、`FlyBirdShell`、`FlyBird`。
- 2026-12-22：M2 风场、音效、存档、三关选关和帮助页构建成功。
- 2026-12-22：M3 彩蛋引擎/18 条临时规则/2 秒气泡构建成功。
- 2026-12-22：M4 Release 构建、测试和 `windeployqt` 打包成功。
- Debug `ctest`：14/14 通过；Release `ctest`：14/14 通过。包括 `tst_smoke`、`tst_bird`、`tst_letter`、`tst_delivery`、`tst_collision`、`tst_level`、`tst_score`、`tst_clock`、`tst_wind`、`tst_save`、`tst_easter`、`tst_audio`、`tst_game_ui`、`tst_game_flow`。
- UI 测试由 CTest 设置 `QT_QPA_PLATFORM=offscreen` 运行；Release 的 8 项 UI 测试也在真实 Windows 平台通过，检查了中文渲染、菜单、帮助页、装载页、风场、HUD、暂停页和彩蛋气泡。
- 冒烟测试验证 `:/assets/bird/bird_idle.png`、`:/assets/level/bg_level_1.png`、`:/assets/audio/flap.wav` 可从 Qt 资源中读取。

## 说明

- 当前没有安装 Qt Creator；以上通过命令行构建。后续若安装 Qt Creator，应选择：
  - Qt 版本：`D:\flybird-dev\qt\6.9.2\mingw_64`
  - 编译器：`D:\flybird-dev\mingw1310_64\bin\g++.exe`
  - CMake：`D:\flybird-dev\CMake_64\bin\cmake.exe`
  - Ninja：`D:\flybird-dev\Ninja\ninja.exe`
  - 构建目录：`D:\flybird-dev\build`
  - 打开工程时使用 `D:\flybird-dev\src\CMakeLists.txt`
