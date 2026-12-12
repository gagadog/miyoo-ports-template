#!/bin/sh
# Generic Miyoo Flip launch.sh template.
# Replace APP / binary names / env as needed.
APP=/mnt/SDCARD/App/YourGame
cd "$APP" || exit 1

export HOME="$APP/home"
export LD_LIBRARY_PATH="$APP/lib"
export SDL_VIDEODRIVER=kmsdrm
export SDL_AUDIODRIVER=alsa
# Miyoo MENU key is KEY_ESC on event0; expose it to SDL's evdev keyboard.
export SDL_EVDEV_DEVICES="2:/dev/input/event0"

mkdir -p "$HOME"
: > "$APP/run.log"
echo "=== launch $(date) ===" >> "$APP/run.log"

# Optional front-end launcher. Exit code 0 = start game.
if [ -x ./bin/launcher ]; then
    ./bin/launcher >> "$APP/run.log" 2>&1
    [ $? -ne 0 ] && exit 1
    sleep 1
fi

# Optional resolution mode (your SDL build can read this).
MODE=640
[ -f "$APP/game.cfg" ] && MODE=$(sed -n 's/^resolution=//p' "$APP/game.cfg" | head -1)
if [ "$MODE" = "800" ]; then
    export GAME_MODE=800
else
    export GAME_MODE=640
fi

# gptokeyb-style force quit: Start+Select kills the game even if it hangs.
if [ -x ./bin/hotkey ]; then
    ./bin/hotkey "./bin/game" >/dev/null 2>&1 &
    HOTKEY_PID=$!
fi

./bin/game >> "$APP/run.log" 2>&1
RC=$?

[ -n "$HOTKEY_PID" ] && kill "$HOTKEY_PID" 2>/dev/null
echo "=== exit rc=$RC $(date) ===" >> "$APP/run.log"
sync
exit $RC
