#!/bin/bash
# The short check of the first experimental release. Original project material, MIT licence.
# usage: CC=x86_64-aros-gcc CXX=x86_64-aros-g++ release-check.sh AROS_IMAGE GENMODULE NEW_OUTDIR
#   AROS_IMAGE  the directory AROS/ of a hosted x86_64 build of the experiment, with Developer/. It is only read
# Each line says what is expected and what came. "says nothing": the condition of the fault was not met. It is no qualification.
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); export GUEST=$(realpath "$1"); gm=$(realpath "$2"); [ ! -e "$3" ] || { echo "$3 exists"; exit 2; }
mkdir -p "$3"; out=$(cd "$3" && pwd); P=$out/prog; SDK=$GUEST/Developer; export SDK CC CXX N=$'\n'
bash "$here/mlib.sh" "$P" "$gm"; bash "$here/cend.sh" "$P" "$gm"
for p in place ends living; do "$CC" --sysroot="$SDK" -O2 -w "$here/$p.c" -o "$P/C/$p" -lpthread; done; "$CC" --sysroot="$SDK" -O2 -fno-builtin -w "$here/answer.c" -o "$P/C/answer"
r() { t=$1; shift; LINES_SHOWN=60 bash "$here/../reproducers/pthread-keys/run.sh" "$out/$t" "${LIMIT:-60}" "$P" "Wait 2" "$@" < /dev/null > "$out/$t.txt" 2>&1; }
later() { echo "Echo x${N}Stack 1000000${N}place opener $1${N}place a1 >RAM:a1${N}place a2 >RAM:a2${N}place a3 >RAM:a3"; }
code() { echo "Echo x${N}$1${N}Echo >RAM:rc code \$RC"; }
r freetype "$(later freetype2.library)" "Type RAM:place" "Type RAM:a1" "Type RAM:a2" "Type RAM:a3" & sleep 1
# Mesa has to lie in the upper layer of the guest: from the lower one it takes minutes to load
P0=$P; P=$out/gl-prog; mkdir -p "$P/C" "$P/Libs"; cp "$P0/C/place" "$P/C/"; cp "$GUEST"/Libs/{gl,glu,egl,gallium,mesa3dgl*}.library "$P/Libs/"
r gl "$(later gl.library)" "Type RAM:place" "Type RAM:a1" "Type RAM:a2" "Type RAM:a3" & sleep 1
P=$P0; r library "cuse one ogsAvcul" "bare p" "cuse serve t 15" "ends nDwcm" "ends A0" & wait
r exit "$(code 'abrt l E')" "Type RAM:rc" "abrt s" "$(code 'abrt P E')" "Type RAM:rc" "abrt s" "muse 0 u" "$(code 'musedos N E')" "Type RAM:rc" & sleep 1
r _exit "$(code 'abrt l b')" "Type RAM:rc" "abrt s" "$(code 'abrt P b')" "Type RAM:rc" "abrt s" "muse 0 u" & sleep 1
r abort "Echo x${N}Run >NIL: answer${N}Wait 1" "$(code 'abrt l h')" "Type RAM:rc" "abrt s" "$(code 'abrt l')" "Type RAM:rc" "abrt s" "$(code 'musedos N a')" "Type RAM:rc" "answer off" "muse 0 u" & wait
python3 -I - "$out" <<'PY'
import re, sys
d = sys.argv[1]; bad = 0
def text(n): return open(f'{d}/{n}.txt', 'rb').read().decode('latin-1')
def say(what, want, got):
    global bad; ok = want == got; bad += not ok; print(f"{'ok    ' if ok else 'DIFFERS'} {what}: expected {want}, came {got}")
for n in ('freetype', 'gl'):
    t = text(n); at = dict(re.findall(r'(opener|a[123]) at (\w+)', t)); same = [a for a in ('a1', 'a2', 'a3') if a in at and at[a] == at.get('opener')]
    if not same: print(f"says nothing {n}: no later program had the opener's place, or the run did not end"); bad += 1
    else: say(f'#2100, {n}.library, output of later programs', len(same), sum(a + ' printed' in t for a in same))
t = text('library')
say('C++ library: ended, in order', ['atexit() function RAN', 'object in a function ENDED', 'static object ENDED'], re.findall(r'(atexit\(\) function RAN|object in a function ENDED|static object ENDED)', t)[:3])
say('plain process', True, 'p: block whole' in t); say('bytes kept for each loading', ['0'], re.findall(r'serve t: (-?\d+) bytes', t))
say('programs with threads end', 'nDwcmA0', ''.join(re.findall(r'(\w): ended after', t)))
for n, c in (('exit', ['3', '3', '3']), ('_exit', ['4', '4']), ('abort', ['20', '20', '20'])): say(f'{n}: codes', c, re.findall(r'code (\d+)', text(n)))
say('exit: exit functions run', 2, text('exit').count('atexit() function')); say('_exit, abort: exit functions run', 0, text('_exit').count('atexit() function') + text('abort').count('atexit() function'))
say("abort: the program's handler asked", 1, text('abort').count('handler of the program RAN'))
say('library in use afterwards', 3, sum('u library' in text(n) for n in ('exit', '_exit', 'abort')))
say('guests that did not end', 0, sum('RUN INCOMPLETE' in text(n) or 'TRAP' in text(n) for n in ('freetype', 'gl', 'library', 'exit', '_exit', 'abort')))
print('all as expected' if not bad else f'{bad} not as expected'); sys.exit(bool(bad))
PY
