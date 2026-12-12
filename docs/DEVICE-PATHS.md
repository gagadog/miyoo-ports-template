# 设备路径与启动约定

## 路径总表

| 系统 | App / Ports 目录 | 启动脚本 | 菜单元数据 |
|---|---|---|---|
| Miyoo Flip 原厂 | `/mnt/SDCARD/App/<Game>/` | `launch.sh` | `config.json` |
| Knulli | `/userdata/roms/ports/` | `<Game>.sh` | `port.json` |
| ROCKNIX | `/storage/roms/ports/` | `<Game>.sh` | `port.json` |
| muOS | `/mnt/mmc/ROMS/Ports/` | `<Game>.sh` | `port.json` |
| ArkOS / dArkOS | `/roms/ports/`（或 `/roms2/ports/`） | `<Game>.sh` | `port.json` |
| AmberELEC / JELOS | `/roms/ports/` | `<Game>.sh` | `port.json` |

不同版本的目录可能变化，以系统实际挂载点为准。原厂 Flip 的 SD 卡同时可见为
`/mnt/SDCARD` 和 `/mnt/sdcard`，脚本里统一用小写更稳。

## 原厂 Miyoo Flip（App 列表）

```text
App/<Game>/
├─ config.json      # 必须
├─ launch.sh        # 必须，config.json 的 "launch" 指向它
├─ icon.png         # 列表图标，96x96 或 2 的幂
├─ bin/             # 可执行文件
├─ lib/             # 依赖 .so
└─ home/            # HOME，游戏写配置
```

`config.json` 最少要这些字段：

```json
{
  "package": "com.example.game.port",
  "label": "Game",
  "icon": "icon.png",
  "launch": "launch.sh",
  "description": "short text"
}
```

## ROCKNIX / Knulli / muOS / ArkOS（Ports 菜单）

```text
ports/
├─ YourGame.sh
└─ yourgame/
   ├─ launch.sh
   ├─ port.json
   ├─ bin/
   └─ lib/
```

`YourGame.sh` 只做一件事：

```sh
#!/bin/sh
exec "$(dirname "$0")/yourgame/launch.sh"
```

`port.json` 的 `name`/`items` 要跟 zip 内的文件名一致；`availability` 填 `paid`
或 `free`。具体字段以 PortMaster 的 schema 为准。

## 文件系统注意

- SD 卡通常是 exFAT：**不保留 Unix 权限**。首次启动前需要：
  ```sh
  chmod +x launch.sh bin/* 2>/dev/null
  ```
  或者用 `sh launch.sh` 启动。
- 脚本用 **LF** 换行。CRLF 会导致 `#!/bin/sh\r` 找不到解释器。
- 路径含中文/空格时记得加引号。
- 日志写到 `run.log`，出问题先看它。

## 原厂系统的显示/输入

- 原厂 UI 通过 framebuffer/KMS 持有 `/dev/dri/card0`。启动前等它释放，
  否则黑屏。
- 内置手柄名通常是 `MIYOO Player1`，MENU 键是 `KEY_ESC`（`event0`）。
- 退出游戏后原厂 `MainUI` 应该自己回来；如果没回来，在 `launch.sh`
  退出分支里重启前端，或用系统的 handoff 脚本。
