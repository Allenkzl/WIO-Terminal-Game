# Wio Terminal

## 项目简介

用于 Seeed Studio Wio Terminal 的 Arduino 示例项目。当前目标是先跑通本地编译、上传到设备、屏幕显示的最小流程。

## 技术栈

- Arduino CLI
- Seeed Wio Terminal Arduino core (`Seeeduino:samd:seeed_wio_terminal`)
- Wio Terminal 内置 LCD，使用 Seeed core 自带的 `TFT_eSPI`

## 目录结构

- `hello_world/`: Arduino sketch 目录
- `snake_game/`: Wio Terminal 贪吃蛇 sketch 与游戏逻辑
- `game_console/`: 游戏掌机首页、游戏入口与掌机版固件
- `lib/Seeed_Arduino_LIS3DHTR/`: 项目本地加速度计库，用于 Wio Terminal 板载 LIS3DHTR
- `tests/`: 本机 C++ 逻辑测试
- `docs/sessions/`: 会话日志
- `docs/superpowers/plans/`: Superpowers 实施计划

## 当前状态

### 活跃分支

| 分支 | 任务 |
|------|------|
| `feature/hello-world` | 跑通 Wio Terminal Hello World 编译与上传流程 |
| `feature/snake-game` | 添加五向键控制、左上角按钮加速的贪吃蛇小游戏 |
| `feature/game-console-home` | 添加游戏掌机首页，进入贪吃蛇或 Coming Soon 占位页 |

### 已完成功能

- Wio Terminal LCD Hello World 示例：可编译并通过 UF2 bootloader 上传到设备。
- Wio Terminal 贪吃蛇小游戏：五向键控制方向，`WIO_KEY_A` 按住加速，中心键在 Game Over 后重开。
- 贪吃蛇移动时使用局部格子刷新，避免每次移动 `fillScreen()` 造成整屏闪烁。
- 贪吃蛇顶部 20px 是状态栏，游戏区域从其下方开始，避免食物或蛇被分数栏覆盖。
- 游戏掌机首页采用方案 B 卡片式菜单：上下选择，中键进入，顶部右键 `WIO_KEY_C` 从游戏或 Coming Soon 返回主页。
- 游戏掌机首页上下切换时只局部刷新旧选项和新选项；设备端不绘制浏览器 mockup 的右上角装饰块，避免 TFT 上出现黑色方块。
- 游戏掌机已包含三个可玩 MVP：Snake、Blocks、Sky Raid。顶部中键 `WIO_KEY_B` 返回主页；顶部右键 `WIO_KEY_C` 作为游戏功能键。
- Blocks 使用格子颜色缓存做差分刷新，下落时只重画内容变化的格子，避免整块棋盘或整屏闪烁。
- Sky Raid 使用 Wio Terminal 板载 LIS3DHTR 加速度计做倾斜控制，进入游戏时校准当前握持姿态，`WIO_KEY_C` 射击；三按钮侧定义为前、Type-C 口侧定义为后；渲染同样使用格子颜色缓存做差分刷新，移动按固定节拍逐格执行。

## 重要约定

- 使用 Arduino CLI 编译和上传。
- 编译屏幕示例时显式指定 Seeed core 自带 LCD 库，避免用户级 `Seeed_GFX` 抢先匹配：
  `--library /Users/allen/Library/Arduino15/packages/Seeeduino/hardware/samd/1.8.5/libraries/Seeed_Arduino_LCD`
- 编译 `game_console` 时额外指定项目本地加速度计库：
  `--library /Users/allen/Desktop/resourse/Solution/wioTerminal/lib/Seeed_Arduino_LIS3DHTR`
- Wio Terminal 正常串口在 macOS 上通常类似 `/dev/cu.usbmodem...`。
- 如果串口不出现，先让设备进入 bootloader：快速拨动电源/复位开关两次，蓝色 LED 应呈呼吸灯状态。
- 不主动推送到 GitHub，除非用户明确要求。

## 变更日志

| 日期 | 分支 | 说明 |
|------|------|------|
| 2026-05-19 | `feature/hello-world` | 初始化 Wio Terminal Hello World 示例项目 |
| 2026-05-19 | `feature/snake-game` | 添加 Wio Terminal 贪吃蛇小游戏 |
| 2026-05-19 | `feature/snake-game` | 优化贪吃蛇渲染，移动时改为局部刷新以减少闪屏 |
| 2026-05-19 | `feature/snake-game` | 调整贪吃蛇布局，避免食物被顶部状态栏遮挡 |
| 2026-05-19 | `feature/game-console-home` | 添加游戏掌机首页与 Coming Soon 占位页 |
| 2026-05-19 | `feature/game-console-home` | 优化首页菜单局部刷新并移除右上角装饰块 |
| 2026-05-19 | `feature/mvp-games` | 添加 Blocks 和 Sky Raid 可玩 MVP |
| 2026-05-20 | `main` | 合并 `feature/mvp-games` 并推送到 GitHub 远程仓库 |
