# 启动环境变量

`launch.sh` 里已经设置好最基本的几项。这里列出常用变量，按需覆盖。

## SDL

| 变量 | 值 | 说明 |
|---|---|---|
| `SDL_VIDEODRIVER` | `kmsdrm` / `wayland` / `x11` | 原厂与 ArkOS 类系统用 `kmsdrm`；ROCKNIX/Sway 用 `wayland` |
| `SDL_AUDIODRIVER` | `alsa` | 原厂只有 ALSA |
| `SDL_GAMECONTROLLERCONFIG` | 映射字符串 | 手柄映射；也可用 `SDL_GAMECONTROLLERCONFIG_FILE` |
| `SDL_EVDEV_DEVICES` | `2:/dev/input/event0` | 把 MENU 键（KEY_ESC）暴露给 SDL 键盘 |
| `SDL_VIDEO_KMSDRM_REFRESH_RATE` | `60` | 固定刷新率，减少帧率抖动 |
| `SDL_RENDER_DRIVER` | `opengles2` | Mali-G52 走 GLES |

## ua_host（Unity Android 移植）

这些是 portmaster-unity `ua_host` 的约定，不是本模板实现的：

| 变量 | 示例 | 说明 |
|---|---|---|
| `UA_SCRIPTING` | `il2cpp` / `mono` | 游戏脚本后端 |
| `UA_POINTER` | `1` / `touch` | 启用指针/触摸模拟 |
| `UA_POINTER_MOVE` | `lstick` | 摇杆移动光标 |
| `UA_POINTER_SPEED` | `2` | 光标速度（约 960 px/s） |
| `UA_POINTER_BUTTONS` | `a:left,b:right` | 手柄键映射到鼠标键 |
| `UA_KEYMAP` | `b:back,guide:back` | 手柄键映射到 Android 键 |
| `UA_ROTATE` | `0/90/180/270` | 画面旋转 |
| `UA_ASPECT` | `16:9` | 宽高比 |
| `UA_DISPLAY` | `fbdev` / `kmsdrm` | 显示后端 |

## 本模板的变量

| 变量 | 默认 | 说明 |
|---|---|---|
| `PAD_NAME` | `MIYOO Player1` | `exitwatch.py` 匹配的手柄名 |
| `PAD_EVENT` | 自动 | 强制指定 `/dev/input/eventN` |
| `GAME_MATCH` | `ua_host` | 按 `/proc/<pid>/comm` 前缀杀进程 |
| `HOLD_MS` | `700` | Start+Select 长按时间 |
| `GAME_MODE` | `640` / `800` | 由 `game.cfg` 的 `resolution=` 决定 |

## 调试

```sh
# 看 SDL 选了哪个驱动
SDL_VIDEODRIVER=kmsdrm ./bin/game 2>&1 | head -30

# 看手柄节点
cat /proc/bus/input/devices

# 看谁占着显示/音频
for f in /proc/[0-9]*/fd/*; do readlink "$f"; done | grep -E 'dri|pcm'
```
