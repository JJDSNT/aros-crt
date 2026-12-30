#!/bin/bash
# Runs commands in one disposable guest, each with its output in out/<n>.txt.
# usage: [TARGET=up|smp|m68k] run.sh NEW_RUN_DIR LIMIT_S PROGRAM_DIR[:DIR...] COMMAND...
#   PROGRAM_DIR  has C/ and Libs/, or only programs
#   smp needs SMP_LAYER, a guest layer of a hosted SMP build
#   m68k runs in Amiberry, EMU=its AppDir, M68K=options for the machine (default: 68030)
#   GUEST=another read-only hosted image, in place of the pair's
# The guest is an overlay on the pair's read-only image. The run ends when the
# commands do, 5 s after a trap, or at the limit. Prints the results.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); target=${TARGET:-up}
case $target in m68k) pair=amiga-m68k ;; *) pair=hosted-x86_64 ;; esac
image=$(realpath -e "${GUEST:-${PAIR:-$HOME/aros-sdk/$pair/current}/guest}")
run=$1 limit=$2 dirs=$3; shift 3
[ ! -e "$run" ] || { echo "$run exists" >&2; exit 2; }
space=$(realpath "$here/../../space.sh"); "$space" check		# refuses if a disk is below its floor
mkdir -p "$run"/{inputs/C,inputs/Libs,inputs/S,inputs/out,upper/Libs,ovl-work,merged,home}; run=$(cd "$run" && pwd); mkdir -m 700 "$run/xdg"
trap '"$space" clean "$run" || true; "$space" used "$run" || true' EXIT; trap 'exit 130' INT TERM HUP	# KEEP=1 keeps the copies
IFS=: read -ra list <<< "$dirs"
for d in "${list[@]}"; do
	if [ -d "$d/Devs" ]; then mkdir -p "$run/upper/Devs"; cp "$d"/Devs/* "$run/upper/Devs/"; fi
	if [ -d "$d/boot" ]; then mkdir -p "$run/upper/boot"; cp -r "$d"/boot/* "$run/upper/boot/"; fi	# a kernel of its own
	if [ -d "$d/C" ]; then cp "$d"/C/* "$run/inputs/C/"; cp "$d"/Libs/* "$run/upper/Libs/"; else cp "$d"/* "$run/inputs/C/"; fi
done
{
	printf 'FailAt 30\nStack 262144\n'; n=0
	for c in "$@"; do n=$((n + 1)); p=${c%% *}; a=; [ "$p" = "$c" ] || a=${c#* }
		printf '%s >SYS:out/%d.txt %s\nEcho "rc $RC" >SYS:out/%d.rc\n' "$p" $n "$a" $n; done
	printf 'Echo done >SYS:out/done.log\n'; [ $target = m68k ] || echo Shutdown
} > "$run/inputs/S/run"
printf 'Run >NIL: Execute S:run\n' > "$run/inputs/S/User-Startup"
{ date -u +utc=%FT%TZ; echo "target=$target image=$image layer=${SMP_LAYER:-}"; uptime
  (cd "$run" && find inputs upper -type f -exec sha256sum {} +); } > "$run/manifest.txt"
lower=$run/inputs; [ $target != smp ] || lower=$lower:$(realpath -e "${SMP_LAYER:?}")
unshare --user --map-current-user --keep-caps --mount --pid --fork --kill-child --net bash -c '
	run=$1 lower=$2 image=$3 limit=$4 target=$5 emu=$6
	mount -t overlay overlay -o "lowerdir=$lower:$image,upperdir=$run/upper,workdir=$run/ovl-work" "$run/merged"
	ip link set lo up
	Xvfb -displayfd 3 3> "$run/display" -screen 0 800x600x24 -nolisten unix -listen tcp -ac > /dev/null 2>&1 &
	for i in {1..400}; do [ -s "$run/display" ] && break; sleep 0.1; done
	[ -s "$run/display" ] || { echo "NOT STARTED: no X display" >&2; exit 3; }
	export DISPLAY=127.0.0.1:$(cat "$run/display") HOME=$run/home XDG_RUNTIME_DIR=$run/xdg; unset WAYLAND_DISPLAY
	cd "$run/merged"
	if [ $target = m68k ]; then
		SDL_VIDEODRIVER=x11 "$emu/AppRun" --log -G -r "$image/boot/amiga/aros-rom.bin" -K "$image/boot/amiga/aros-ext.bin" ${M68K:---model A3000 -s cpu_type=68030 -s cpu_model=68030 -s fpu_model=0 -s cpu_speed=max -s cpu_compatible=false -s chipmem_size=4 -s z3mem_size=64} \
			-s sound_output=none -s serial_port=TCP://127.0.0.1:17400 -s "filesystem2=rw,DH0:System:$run/merged,10" > "$run/emulator.log" 2>&1 &
		python3 -I -c "
import socket,time,sys
for _ in range(200):
    try: s=socket.create_connection((\"127.0.0.1\",17400),1); s.settimeout(None); break
    except OSError: time.sleep(.2)
else: sys.exit(1)
f=open(sys.argv[1],\"wb\",0)
while (b:=s.recv(4096)): f.write(b)" "$run/serial.log" &
	else
		boot/linux/AROSBootstrap -c boot/linux/AROSBootstrap.conf > "$run/serial.log" 2>&1 &
	fi
	for ((i = 0; i < limit * 5; i++)); do
		[ -s "$run/upper/out/done.log" ] && break
		grep -qaE "Trap signal|UserAlert|Program failed|Guru|Software Failure" "$run/serial.log" 2>/dev/null && { echo "TRAP" > "$run/trap"; sleep 5; break; }
		sleep 0.2
	done
	sleep 0.5
	# a crash in the background, after the last command had ended
	[ -f "$run/trap" ] || ! grep -qaE "Trap signal|UserAlert|Program failed|Guru|Software Failure" "$run/serial.log" || echo "TRAP, late" > "$run/trap"
	echo "seconds=$((i / 5))" >> "$run/manifest.txt"
' bash "$run" "$lower" "$image" "$limit" $target "${EMU:-$HOME/emu/amiberry-dl/squashfs-root}" || true
chmod -R u+rwx "$run/ovl-work" 2>/dev/null || true
rmdir "$run/merged" 2>/dev/null || true
n=0; for c in "$@"; do n=$((n + 1)); o=$run/upper/out/$n
	echo "[$(basename "$run")] $c: $(cat "$o.rc" 2>/dev/null || echo "DID NOT END")"; tail -n "${LINES_SHOWN:-6}" "$o.txt" 2>/dev/null | sed 's/^/    /' || true; done
[ ! -f "$run/trap" ] || { echo "    TRAP:"; grep -aE "RIP=|RAX=|Task :|Error|Module|Function|PC" "$run/serial.log" | head -8 | sed 's/^/    /' || true; }
[ -s "$run/upper/out/done.log" ] || echo "    RUN INCOMPLETE"
