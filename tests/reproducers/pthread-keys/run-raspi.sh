#!/bin/bash
# Like run.sh, for raspi-aarch64 with SMP in QEMU (raspi3b, four CPUs).
# usage: SYSTEM=system-dir CARD=base-card.img run-raspi.sh NEW_RUN_DIR LIMIT_S PROGRAM_DIR[:DIR...] COMMAND...
#   SYSTEM  has the boot files (aros-aarch64-raspi.img, aros-aarch64-bsp.rom, *.dtb)
#   CARD    a card with one FAT32 partition at 1 MiB and at least C, Libs, L, Devs, S, Classes; copied for the run
# The guest restarts when the commands have ended, which ends QEMU.
set -euo pipefail
run=$1 limit=$2 dirs=$3; shift 3
[ ! -e "$run" ] || { echo "$run exists" >&2; exit 2; }
space=$(realpath "$(dirname "$0")/../../space.sh"); "$space" check
mkdir -p "$run"/{S,out}; run=$(cd "$run" && pwd); export MTOOLS_SKIP_CHECK=1; trap '[ -n "${KEEP:-}" ] || rm -f "$run/card.img"; "$space" used "$run" || true' EXIT; trap 'exit 130' INT TERM HUP; card=$run/card.img
cp --sparse=always "${CARD:?}" "$card"; p=$card@@1M
IFS=: read -ra list <<< "$dirs"
for d in "${list[@]}"; do
	if [ -d "$d/C" ]; then mcopy -oQ -i "$p" "$d"/C/* ::/C/; mcopy -oQ -i "$p" "$d"/Libs/* ::/Libs/; else mcopy -oQ -i "$p" "$d"/* ::/C/; fi
done
{
	printf 'FailAt 30\nMakeDir RAM:T\nAssign T: RAM:T\nMakeDir RAM:ENV\nAssign ENV: RAM:ENV\nAssign LIBS: SYS:Classes ADD\nMount DEVS:DOSDrivers/PIPE\nStack 262144\n'; n=0
	for c in "$@"; do n=$((n + 1)); q=${c%% *}; a=; [ "$q" = "$c" ] || a=${c#* }
		o=SYS:out/$n.txt; [ "$q" != Run ] || o=NIL:	# Run cannot take its output from a file on this file system
		printf '%s >%s %s\nEcho "rc $RC" >SYS:out/%d.rc\n' "$q" "$o" "$a" $n; done
	printf 'Echo done >SYS:out/done.log\nWait 4\nReboot\n'
} > "$run/S/Startup-Sequence"
mcopy -oQ -i "$p" "$run/S/Startup-Sequence" ::/S/; mmd -i "$p" ::/out
qemu-system-aarch64 -M raspi3b -m 1G -kernel "$SYSTEM/aros-aarch64-raspi.img" -dtb "$SYSTEM/bcm2710-rpi-3-b.dtb" -initrd "$SYSTEM/aros-aarch64-bsp.rom" \
	-drive "file=$card,if=sd,format=raw" -serial null -serial "file:$run/serial.log" -display none -nic none -no-reboot > "$run/qemu.log" 2>&1 & q=$!
for ((i = 0; i < limit * 5; i++)); do
	kill -0 $q 2>/dev/null || break
	grep -qaE "Software Failure|UserAlert|Program failed|Guru|Trap" "$run/serial.log" 2>/dev/null && { : > "$run/trap"; sleep 5; break; }
	sleep 0.2
done
kill $q 2>/dev/null || true; wait $q 2>/dev/null || true
{ echo "seconds=$((i / 5))"; qemu-system-aarch64 --version | head -1; sha256sum "$SYSTEM/aros-aarch64-raspi.img" "$SYSTEM/aros-aarch64-bsp.rom"; for d in "${list[@]}"; do find "$d" -type f -exec sha256sum {} +; done; } > "$run/manifest.txt"
mcopy -snQ -i "$p" ::/out "$run/" 2>/dev/null || true; rm "$card"
n=0; for c in "$@"; do n=$((n + 1)); o=$run/out/$n
	echo "[$(basename "$run")] $c: $(cat "$o.rc" 2>/dev/null || echo "DID NOT END")"; tail -n "${LINES_SHOWN:-6}" "$o.txt" 2>/dev/null | sed 's/^/    /' || true; done
[ ! -f "$run/trap" ] || { echo "    TRAP:"; grep -aE "Task :|Error|Module|Function|PC" "$run/serial.log" | head -8 | sed 's/^/    /' || true; }
[ -s "$run/out/done.log" ] || echo "    RUN INCOMPLETE"
