#!/bin/bash
# Copies a patched compiler/pthread and puts half a second before the hook is
# added, for "keystress first".
# usage: widen.sh SOURCE_DIR NEW_DIR
set -euo pipefail
[ ! -e "$2" ] || { echo "$2 exists" >&2; exit 2; }
cp -r "$1" "$2"
sed -i 's/^\( *\)AddTaskNotifyHook(&foreignhook);/\1Delay(25);\n&/' "$2/pthread.c"
[ "$(grep -c 'Delay(25);' "$2/pthread.c")" = 1 ]
