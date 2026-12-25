#!/bin/bash
# Builds upstream's tests that use pthreads, unchanged, from an AROS checkout's
# developer/debug/test (a copy is enough).
# usage: [TARGET=up|smp|m68k] PTHREAD=path/to/libpthread.a build-upstream.sh TEST_SOURCES NEW_OUTDIR
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/target.sh"
[ ! -e "$2" ] || { echo "$2 exists" >&2; exit 2; }
mkdir -p "$2"; out=$(cd "$2" && pwd); cd "$1"
inc="-I$(dirname "$(find . -name test.h | head -1)")"
tests="misc/pthreadcondexit misc/pthreadselftest misc/pthreadspintest misc/pthreadtest
 crt/posixc/fd_concurrent crt/posixc/mempool crt/posixc/pipe_no_reader crt/posixc/remove_errno crt/posixc/open_errno crt/posixc/stdio_closed crt/stdc/errno_task"
[ "${TARGET:-up}" != smp ] || tests="$tests smp/smppthreads smp/smpmultiwake smp/smptimer"
for t in $tests; do
	"${gcc[@]}" -O2 -w -I. "$inc" "$t.c" -o "$out/$(basename "$t")" "${PTHREAD:?}" || echo "NOT BUILT $t"
done
