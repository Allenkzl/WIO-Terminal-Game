# Wio Terminal Game Console

## 项目简介

Seeed Studio Wio Terminal 掌机项目。固件提供一个游戏控制中心首页，并内置三个游戏：Snake、Blocks、Sky Raid。

## 技术栈

- Arduino CLI
- Seeed Wio Terminal Arduino core (`Seeeduino:samd:seeed_wio_terminal`)
- Wio Terminal 内置 LCD，使用 Seeed core 自带 `TFT_eSPI`
- Wio Terminal 板载 LIS3DHTR 三轴加速度计，用于 Sky Raid 倾斜控制

## 目录结构

- `game_console/`: 掌机首页、三个游戏逻辑与主 sketch
- `lib/Seeed_Arduino_LIS3DHTR/`: 精简后的本地加速度计库
- `tools/bin-to-uf2.mjs`: BIN 转 UF2 上传辅助工具

## 当前状态

### 活跃分支

| 分支 | 任务 |
|------|------|

### 已完成功能

- 游戏掌机首页：上下选择游戏，中键进入。
- Snake：五向键控制方向，`WIO_KEY_C` 按住加速。
- Blocks：左右移动、下落、硬降、`WIO_KEY_C` 旋转。
- Sky Raid：LIS3DHTR 倾斜控制移动，`WIO_KEY_C` 射击；三按钮侧为前，Type-C 口侧为后。
- 顶部中键 `WIO_KEY_B` 从任意游戏返回主页。
- 三个游戏运行时使用局部刷新，避免整屏闪烁。

## 重要约定

- 使用 Arduino CLI 编译和上传。
- 编译时显式指定 Seeed core 自带 LCD 库，避免用户级 `Seeed_GFX` 抢先匹配：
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
| 2026-05-19 | `feature/game-console-home` | 添加游戏掌机首页与 Coming Soon 占位页 |
| 2026-05-19 | `feature/mvp-games` | 添加 Blocks 和 Sky Raid 可玩 MVP |
| 2026-05-20 | `main` | 合并 `feature/mvp-games` 并推送到 GitHub 远程仓库 |
