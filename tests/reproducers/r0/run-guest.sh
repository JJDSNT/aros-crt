#!/bin/sh
# Boot one R0 scenario on an overlay guest (aros-sdk POLICY section 6).
# usage: run-guest.sh GUEST PROGRAMS NAME SCRIPT [TIMEOUT_S]
#   GUEST     read-only image directory; PROGRAMS  directory copied into C:
#   SCRIPT    AmigaDOS commands, all run by one Shell process
# Keeps .work/runs/NAME/{inputs,upper,serial.log,manifest.txt}.
set -eu
guest=$(realpath -e "$1"); programs=$(realpath -e "$2"); name=$3
script=$(realpath -e "$4"); limit=${5:-60}
project=$(CDPATH= cd -P -- "$(dirname -- "$0")/../../.." && pwd)
run="$project/.work/runs/$name"
[ ! -e "$run" ] || { echo "$run exists" >&2; exit 2; }
mkdir -p "$run/inputs/C" "$run/inputs/S" "$run/inputs/out" \
	"$run/upper" "$run/ovl-work" "$run/merged"
cp "$programs"/* "$run/inputs/C/"
{
	echo 'FailAt 30'
	cat "$script"
	echo 'Echo done >SYS:out/done.log'
	echo 'Shutdown'
} > "$run/inputs/S/run"
printf 'Run >NIL: Execute S:run\n' > "$run/inputs/S/User-Startup"
{
	date -u +utc=%Y-%m-%dT%H:%M:%SZ
	echo "guest=$guest"
	echo "timeout=$limit"
	( cd "$guest" && sha256sum boot/linux/AROSBootstrap boot/linux/kernel \
		Libs/posixc.library Libs/stdc.library Libs/stdcio.library \
		Libs/freetype2.library Libs/expat.library )
	( cd "$run/inputs" && find . -type f -exec sha256sum {} + | sort -k2 )
} > "$run/manifest.txt"
unshare --user --map-current-user --keep-caps --mount sh -eu -c '
	run=$1
	mount -t overlay overlay \
		-o "lowerdir=$run/inputs:$2,upperdir=$run/upper,workdir=$run/ovl-work" \
		"$run/merged"
	cd "$run/merged"
	rc=0
	timeout -k 5 "$3" xvfb-run -a boot/linux/AROSBootstrap \
		> "$run/serial.log" 2>&1 || rc=$?
	echo "bootstrap_rc=$rc" >> "$run/manifest.txt"
' sh "$run" "$guest" "$limit"
rm -rf "$run/ovl-work" "$run/merged"
if [ -f "$run/upper/out/done.log" ]; then echo "$name complete"; else echo "$name INCOMPLETE"; fi
