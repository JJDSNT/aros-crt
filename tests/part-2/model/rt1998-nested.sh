#!/bin/bash
# rt1998-nested.sh AROS_WITH_HISTORY WORKDIR : is it a fault of the code of 1998, or of its design, that a program inside a Shell takes the Shell's account away?
# Three small repairs of RT_Init() / RT_Exit(), each on a copy. What rt1998.sh runs stays as it was.
set -eu; M=$(cd "$(dirname "$0")" && pwd); bash "$M/rt1998.sh" "$1" "$2" > /dev/null; cd "$2"
F="-std=gnu89 -w -g -O1 -Ii -I. -fsanitize=address,undefined -fno-sanitize=alignment"
for f in 0 1 2 3; do
  rm -rf "f$f"; mkdir "f$f"; cp -r i rt.c rt_exec.c rt.h main.c rt_types.h "f$f"
  python3 -I - "f$f" $f <<'P'
import sys
d, f = sys.argv[1], int(sys.argv[2]); c = open(d + '/rt.c', encoding='latin-1').read(); h = open(d + '/rt.h', encoding='latin-1').read()
def r(s, a, b): assert s.count(a) == 1, (s.count(a), a); return s.replace(a, b)
if f:
    c = r(c, 'RTData * intRTD = NULL;', 'static int fresh;\nRTData * intRTD = NULL;')
    c = r(c, '    rtd->rtd_StackPtr = STACKDEPTH;', '    rtd->rtd_StackPtr = STACKDEPTH; fresh = 1;')
    c = r(c, '    rtd = GetRTData ();\n\n    for (t=0; t<RTT_MAX; t++)', '    rtd = GetRTData ();\n    if (!fresh) return;\n    fresh = 0;\n\n    for (t=0; t<RTT_MAX; t++)')
if f >= 2: h = r(h, '    ULONG\t   rtd_StackPtr;', '    ULONG\t   rtd_StackPtr; int depth; void *outer;')
if f == 2:
    c = r(c, '    rtd->rtd_StackPtr = STACKDEPTH;', '    rtd->rtd_StackPtr = STACKDEPTH; rtd->depth = 1;')
    c = r(c, '\tkprintf ("RT_Init() called twice %p\\n", rtd);', '\trtd->depth++;')
    c = r(c, '\treturn;\n\n    for (t=RTT_MAX-1; t>=0; t--)', '\treturn;\n    if (rtd->depth > 1) return;\n\n    for (t=RTT_MAX-1; t>=0; t--)')
    c = r(c, '    FreeMem (rtd, sizeof (RTData));', '    if (--rtd->depth) return;\n    FreeMem (rtd, sizeof (RTData));')
if f == 3:
    a = c.index('    if ((rtd = GetRTData ()))\n    {\n\tkprintf ("RT_Init() called twice'); b = c.index('    }\n', a) + 6
    c = c[:a] + '    void *outer = GetRTData ();\n' + c[b:]
    c = r(c, '    rtd->rtd_StackPtr = STACKDEPTH;', '    rtd->rtd_StackPtr = STACKDEPTH; rtd->outer = outer;')
    c = r(c, '    FreeMem (rtd, sizeof (RTData));\n\n    SetRTData (NULL);', '    { void *outer = rtd->outer; FreeMem (rtd, sizeof (RTData)); SetRTData (outer); }')
open(d + '/rt.c', 'w', encoding='latin-1').write(c); open(d + '/rt.h', 'w', encoding='latin-1').write(h)
P
  ( cd "f$f"; mkdir b; cd b; cp -r ../i ../*.c ../*.h .; for x in rt rt_exec; do gcc $F -DTRACKING -c $x.c -o $x.o; done; gcc $F -DFORM=$f -c main.c -o main.o; gcc $F main.o rt.o rt_exec.o -o n )
  echo "form $f: $(diff rt.c "f$f/rt.c" | grep -c '^[<>]') lines of rt.c differ"; ASAN_OPTIONS=detect_leaks=0 "f$f/b/n" 2>"f$f/err" || true; grep -m1 -E 'ERROR|runtime error' "f$f/err" | cut -c1-150 || true
done
