# Miyoo Ports Template · Generic Ports launcher

[中文](README.md) | [English](README.en.md)

A minimal Ports shell for **Miyoo Flip (RK3566, stock firmware)** and Linux
handhelds running Knulli / ROCKNIX / muOS / ArkOS / AmberELEC: launcher,
force-quit helper, and App/Ports metadata templates.

> This repository contains **no games, ROMs, commercial engine runtimes, or game
> assets**. It is only a launcher template. Buy/download the game yourself and
> place it on your own device.

## What is included

| File | Purpose |
|---|---|
| `launch.sh` | KMSDRM + ALSA + SDL + logging + optional frontend + force-quit daemon |
| `hotkey/hotkey.c` | Reads `/dev/input/event*` directly; holding Start+Select for 0.7 s sends `SIGKILL` |
| `hotkey/hotkey` | Prebuilt static aarch64 binary (Miyoo Flip SDK, glibc) |
| `exitwatch.py` | Python force-quit that matches a process name (for `ua_host64` / Unity ports) |
| `config.sample.json` | Stock firmware `App/<Game>/config.json` template |
| `port.sample.json` | Ports-menu `port.json` template (ROCKNIX/muOS/etc.) |
| `docs/` | Device paths, environment variables, FAQ |

## Quick start (Miyoo Flip stock firmware)

```text
/mnt/SDCARD/App/YourGame/
├─ launch.sh              # this template
├─ config.json            # copy of config.sample.json
├─ icon.png               # your own icon (no game art)
├─ bin/
│  ├─ game                # your game executable
│  └─ hotkey              # built from this template
├─ lib/                   # your own .so files
└─ home/                  # config/saves written by the game
```

1. Copy `launch.sh` to `App/YourGame/` and change `APP=` to the real path.
2. Put the game executable in `bin/`; adjust `BIN=./bin/game` if needed.
3. Copy `config.sample.json` to `config.json` and edit `package` / `label` / `launch`.
4. Build or reuse `hotkey/hotkey`:

   ```sh
   CC=aarch64-buildroot-linux-gnu-gcc ./hotkey/build.sh
   ```

5. On the device: `chmod +x launch.sh bin/*`, then start it from the App list.

## Force quit

`hotkey` reads the pad's evdev node directly, so it works even when the game is
unresponsive:

```sh
./bin/hotkey "MIYOO Player1" "./bin/game"
```

- Default pad name `MIYOO Player1`; default game argv0 `./bin/elona`.
- The first 1.5 s after launch are ignored; both buttons must be released once.
- Hold **Start+Select** for ~0.7 s to send `SIGKILL`.

For Unity / `ua_host64` ports whose process name changes, use `exitwatch.py`:

```sh
PAD_NAME="MIYOO Player1" GAME_MATCH="ua_host" python3 exitwatch.py
```

## You must provide

This repository does **not** provide:

| Item | Notes |
|---|---|
| The game | Buy/download from the official store or release page; avoid unknown "all-in-one" packs |
| Game APK / data | Only for compatibility work on your own device |
| `ua_host64` | ARM64 Linux host for Unity Android games, from [wild1walker/portmaster-unity](https://github.com/wild1walker/portmaster-unity) (MIT); **not** bundled here — see [docs/UA-HOST.en.md](docs/UA-HOST.en.md) |
| aarch64 toolchain | Miyoo Flip SDK / Buildroot / distro cross toolchain |
| Icons and screenshots | Use your own or properly licensed images |

## Supported targets

| System | Ports directory | Launch method |
|---|---|---|
| Miyoo Flip stock | `/mnt/SDCARD/App/<Game>/` | App list via `config.json` |
| Knulli | `/userdata/roms/ports/` | `.sh` + `port.json` |
| ROCKNIX | `/storage/roms/ports/` | `.sh` + `port.json` |
| muOS | `/mnt/mmc/ROMS/Ports/` | `.sh` + `port.json` |
| ArkOS / dArkOS | `/roms/ports/` | `.sh` + `port.json` |
| AmberELEC / JELOS | `/roms/ports/` | `.sh` + `port.json` |

Details: [docs/DEVICE-PATHS.md](docs/DEVICE-PATHS.md).

## Environment variables

`launch.sh` sets the basics:

```sh
SDL_VIDEODRIVER=kmsdrm
SDL_AUDIODRIVER=alsa
SDL_EVDEV_DEVICES="2:/dev/input/event0"   # Miyoo MENU key = KEY_ESC
```

See [docs/LAUNCH-ENV.md](docs/LAUNCH-ENV.md) for the full list.

## Release

The release zip contains only this template (scripts + hotkey source + prebuilt
binary + docs). It contains no game files.

## License

- Code: MIT, see [LICENSE](LICENSE).
- Documentation: CC BY-NC 4.0.
- The `hotkey` binary is built from `hotkey/hotkey.c` and is also MIT.

## Disclaimer

Unofficial project. Not affiliated with Miyoo, Kairosoft, GameCoaster,
Maxim Karpenko, or any other game publisher. All game names and trademarks
belong to their respective owners. Please buy the games.
