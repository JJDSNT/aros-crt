#!/bin/bash
# Like run-raspi.sh, for the native pc-x86_64 with SMP in QEMU: four CPUs, no network. MIT licence.
# usage: SYSTEM=dir CARD=base-disk.img run-pc.sh NEW_RUN_DIR LIMIT_S PROGRAM_DIR[:DIR...] COMMAND...
#   SYSTEM  has bootstrap, kernel and the packages, all unpacked. CARD: a disk with one FAT32 partition at 1 MiB; copied for the run
set -euo pipefail
run=$1 limit=$2 dirs=$3; shift 3; [ ! -e "$run" ] || { echo "$run exists" >&2; exit 2; }
space=$(realpath "$(dirname "$0")/../../space.sh"); "$space" check
mkdir -p "$run"/{S,out}; run=$(cd "$run" && pwd); export MTOOLS_SKIP_CHECK=1; trap '[ -n "${KEEP:-}" ] || rm -f "$run/card.img"; "$space" used "$run" || true' EXIT; trap 'exit 130' INT TERM HUP; card=$run/card.img; cp --sparse=always "${CARD:?}" "$card"; p=$card@@1M
IFS=: read -ra list <<< "$dirs"
for d in "${list[@]}"; do [ ! -d "$d/C" ] || mcopy -oQ -i "$p" "$d"/C/* ::/C/; [ ! -d "$d/Libs" ] || mcopy -oQ -i "$p" "$d"/Libs/* ::/Libs/; done
{
	printf 'FailAt 30\nMakeDir RAM:T\nAssign T: RAM:T\nMakeDir RAM:ENV\nAssign ENV: RAM:ENV\nAssign >SYS:out/setup.txt\nMount >NIL: DEVS:DOSDrivers/PIPE\nStack 262144\n'; n=0
	for c in "$@"; do n=$((n + 1)); q=${c%% *}; a=; [ "$q" = "$c" ] || a=${c#* }
		printf '%s >SYS:out/%d.txt %s\nEcho "rc $RC" >SYS:out/%d.rc\n' "$q" $n "$a" $n; done
	printf 'Echo done >SYS:out/done.log\nWait 4\nReboot\n'
} > "$run/S/Startup-Sequence"
mcopy -oQ -i "$p" "$run/S/Startup-Sequence" ::/S/; mmd -i "$p" ::/out
mods="$SYSTEM/kernel"; for m in aros-bsp aros-acpi aros-base aros-fs aros-legacy; do [ ! -f "$SYSTEM/$m.pkg" ] || mods="$mods,$SYSTEM/$m.pkg"; done
qemu-system-x86_64 -M "${MACHINE:-pc}" -accel tcg,thread=multi -cpu "${CPU:-max}" -smp "${CPUS:-4}" -m 1G -kernel "$SYSTEM/bootstrap" -append "vesa=640x480x8 ATA=32bit nomonitors debug=serial ${BOOTARGS:-}" -initrd "$mods" \
	-drive "file=$card,if=ide,format=raw" -serial "file:$run/serial.log" -display none -nic none -no-reboot > "$run/qemu.log" 2>&1 & q=$!
for ((i = 0; i < limit * 5; i++)); do
	kill -0 $q 2>/dev/null || break
	grep -qaE "Software Failure|UserAlert|Program failed|Guru|Trap" "$run/serial.log" 2>/dev/null && { : > "$run/trap"; sleep 5; break; }
	sleep 0.2
done
kill $q 2>/dev/null || true; wait $q 2>/dev/null || true
{ echo "seconds=$((i / 5))"; qemu-system-x86_64 --version | head -1; sha256sum "$SYSTEM"/*; for d in "${list[@]}"; do find "$d" -type f -exec sha256sum {} +; done; } > "$run/manifest.txt"
mcopy -snQ -i "$p" ::/out "$run/" 2>/dev/null || true; rm "$card"
# RAM: needs locale.library and iffparse.library on the disk. Without them T: is missing, and who uses it waits for an answer to a requester
grep -qaE '^T +.*RAM' "$run/out/setup.txt" 2>/dev/null || echo "[$(basename "$run")] SETUP FAILED: no T: in RAM:, results that use it are void"
n=0; for c in "$@"; do n=$((n + 1)); o=$run/out/$n
	echo "[$(basename "$run")] $c: $(cat "$o.rc" 2>/dev/null || echo "DID NOT END")"; tail -n "${LINES_SHOWN:-6}" "$o.txt" 2>/dev/null | sed 's/^/    /' || true; done
[ ! -f "$run/trap" ] || { echo "    TRAP:"; grep -aE "Task :|Error|Module|Function|PC" "$run/serial.log" | head -8 | sed 's/^/    /' || true; }
[ -s "$run/out/done.log" ] || echo "    RUN INCOMPLETE"
