#!/bin/bash
# Runs a program on AmigaOS in Amiberry, from a directory as boot volume. No network, no other disk. MIT licence.
# The Kickstart image is the user's own; nothing of it is part of this repository.
# usage: KICK=ROM_FILE [MODEL=A1200] [M68K="more options"] [EMU=] run-amigaos.sh NEW_RUN_DIR LIMIT_SECONDS BUILT_DIR PROGRAM [ARGS]
set -euo pipefail; run=$1 limit=$2 built=$(realpath "$3"); shift 3; [ ! -e "$run" ] || { echo "$run exists" >&2; exit 2; }
mkdir -p "$run"/{sys/{S,Libs,C},home}; run=$(realpath "$run"); mkdir -m 700 "$run/xdg"
/usr/bin/find "$built" -maxdepth 1 -type f -exec cp {} "$run/sys/" \; ; [ ! -d "$built/Libs" ] || cp "$built"/Libs/* "$run/sys/Libs/"
printf 'FailAt 30\nStack 16384\nSYS:%s >SYS:out.txt\nEcho "rc $RC" >SYS:done.txt\n' "$*" > "$run/sys/S/Startup-Sequence"
sha256sum "$KICK" "$run"/sys/* "$run"/sys/Libs/* 2>/dev/null | sed "s# .*/# #" > "$run/manifest.txt" || true
unshare --user --map-current-user --keep-caps --mount --pid --fork --kill-child --net bash -c '
	run=$1 limit=$2 kick=$3 emu=$4; ip link set lo up
	Xvfb -displayfd 3 3> "$run/display" -screen 0 800x600x24 -nolisten unix -listen tcp -ac > /dev/null 2>&1 &
	for i in {1..100}; do [ -s "$run/display" ] && break; sleep 0.1; done
	export DISPLAY=127.0.0.1:$(cat "$run/display") HOME=$run/home XDG_RUNTIME_DIR=$run/xdg SDL_VIDEODRIVER=x11; unset WAYLAND_DISPLAY
	"$emu/AppRun" --log -G -r "$kick" --model ${MODEL:-A1200} ${M68K:-} -s sound_output=none -s "filesystem2=rw,DH0:System:$run/sys,10" > "$run/emulator.log" 2>&1 &
	for ((i = 0; i < limit * 5; i++)); do [ -s "$run/sys/done.txt" ] && break; sleep 0.2; done; sleep 0.5; echo "seconds=$((i / 5))" >> "$run/manifest.txt"
' bash "$run" "$limit" "$(realpath "$KICK")" "${EMU:-$HOME/emu/amiberry-dl/squashfs-root}" || true
cat "$run/sys/out.txt" 2>/dev/null || echo "NO OUTPUT"; cat "$run/sys/done.txt" 2>/dev/null || echo "DID NOT END"
