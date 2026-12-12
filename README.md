# Miyoo Ports Template · 通用 Ports 启动模板

[中文](README.md) | [English](README.en.md)

给 **Miyoo Flip（RK3566 原厂系统）** 以及 Knulli / ROCKNIX / muOS / ArkOS / AmberELEC
等 Linux 掌机用的最小 Ports 外壳：启动脚本、强制退出、App/Ports 元数据模板。

> 本仓库**不包含任何游戏、ROM、商业引擎运行时或游戏素材**。
> 它只是一个启动器模板；游戏本体请自行购买/下载，并放到自己的设备上。

## 包含什么

| 文件 | 作用 |
|---|---|
| `launch.sh` | KMSDRM + ALSA + SDL + 日志 + 可选前端 + 强制退出守护 |
| `hotkey/hotkey.c` | 直接读 `/dev/input/event*`，Start+Select 按住 0.7 秒 → `SIGKILL` 游戏 |
| `hotkey/hotkey` | 已用 Miyoo Flip SDK（aarch64, glibc）编译好的静态二进制 |
| `exitwatch.py` | Python 版强制退出，按进程名匹配（适合 `ua_host64` / Unity 移植） |
| `config.sample.json` | 原厂系统 `App/<Game>/config.json` 模板 |
| `port.sample.json` | ROCKNIX/muOS 等 Ports 菜单的 `port.json` 模板 |
| `docs/` | 设备路径、环境变量、常见问题 |

## 快速开始（Miyoo Flip 原厂系统）

```text
/mnt/SDCARD/App/YourGame/
├─ launch.sh              # 本模板
├─ config.json            # 由 config.sample.json 改名
├─ icon.png               # 你自己的图标（不要用游戏素材）
├─ bin/
│  ├─ game                # 你的游戏可执行文件
│  └─ hotkey              # 模板编译出的 hotkey
├─ lib/                   # 你自己的 .so
└─ home/                  # 游戏会写配置/存档
```

1. 复制 `launch.sh` 到 `App/YourGame/`，把 `APP=` 改成实际路径。
2. 把游戏可执行文件放到 `bin/`，必要时改 `BIN=./bin/game`。
3. 复制 `config.sample.json` 为 `config.json`，改 `package` / `label` / `launch`。
4. 编译或直接使用 `hotkey/hotkey`：

   ```sh
   CC=aarch64-buildroot-linux-gnu-gcc ./hotkey/build.sh
   ```

5. 在设备上 `chmod +x launch.sh bin/*`，从 App 列表启动。

## 强制退出

`hotkey` 直接读手柄的 evdev 节点，不依赖游戏是否响应：

```sh
./bin/hotkey "MIYOO Player1" "./bin/game"
```

- 默认手柄名 `MIYOO Player1`，默认游戏 argv0 `./bin/elona`。
- 启动后前 1.5 秒忽略按键；Start/Select 必须都松开过一次才生效。
- 按住 **Start+Select** 约 0.7 秒，发送 `SIGKILL`。

Unity / `ua_host64` 这类进程名会变的移植，用 `exitwatch.py`：

```sh
PAD_NAME="MIYOO Player1" GAME_MATCH="ua_host" python3 exitwatch.py
```

## 自备文件（重要）

本仓库**不提供**以下内容，需要你自己准备：

| 需要自备 | 说明 |
|---|---|
| 游戏本体 | 从官方商店/官方发布页购买或下载；不要使用来路不明的整合包 |
| 游戏 APK / 数据 | 仅在你自己的设备上做兼容性移植 |
| `ua_host64` | Unity Android 游戏的 ARM64 Linux host，来自 [wild1walker/portmaster-unity](https://github.com/wild1walker/portmaster-unity)（MIT），**不在本仓库**；构建见 [docs/UA-HOST.md](docs/UA-HOST.md) |
| aarch64 工具链 | Miyoo Flip SDK / Buildroot / 发行版交叉工具链 |
| 图标与截图 | 请使用你自己制作或已获授权的图片 |

## 支持的目标

| 系统 | Ports 目录 | 启动方式 |
|---|---|---|
| Miyoo Flip 原厂 | `/mnt/SDCARD/App/<Game>/` | App 列表 `config.json` |
| Knulli | `/userdata/roms/ports/` | `.sh` + `port.json` |
| ROCKNIX | `/storage/roms/ports/` | `.sh` + `port.json` |
| muOS | `/mnt/mmc/ROMS/Ports/` | `.sh` + `port.json` |
| ArkOS / dArkOS | `/roms/ports/` | `.sh` + `port.json` |
| AmberELEC / JELOS | `/roms/ports/` | `.sh` + `port.json` |

细节见 [`docs/DEVICE-PATHS.md`](docs/DEVICE-PATHS.md)。

## 环境变量

`launch.sh` 默认设置：

```sh
SDL_VIDEODRIVER=kmsdrm
SDL_AUDIODRIVER=alsa
SDL_EVDEV_DEVICES="2:/dev/input/event0"   # Miyoo MENU 键 = KEY_ESC
```

其它常用项见 [`docs/LAUNCH-ENV.md`](docs/LAUNCH-ENV.md)。

## 发布包

Release 里的 zip 只包含本模板（脚本 + hotkey 源码 + 已编译二进制 + 文档），
不包含任何游戏文件。

## 许可证

- 代码：MIT，见 [`LICENSE`](LICENSE)。
- 文档：CC BY-NC 4.0。
- `hotkey` 二进制由本仓库 `hotkey/hotkey.c` 编译，同样按 MIT 提供。

## 免责声明

非官方项目，与 Miyoo、Kairosoft、GameCoaster、Maxim Karpenko 等厂商无关联。
所有游戏名称与商标归各自权利人所有。请支持正版。
