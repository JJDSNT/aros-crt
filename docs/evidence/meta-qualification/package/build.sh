#!/bin/sh
# Builds the evaluator's folder from public revisions. usage: build.sh <empty or new directory>
# Needs git and the network. The sources are not kept in this repository.
set -e
here=$(cd "$(dirname "$0")" && pwd); out=$1; [ -n "$out" ] && mkdir -p "$out" && out=$(cd "$out" && pwd)
up=https://github.com/aros-development-team/AROS.git; dw=https://github.com/deadwood2/AROS.git
paths="/compiler/crt/ /compiler/stdc/ /compiler/posixc/ /compiler/pthread/ /compiler/startup/ /compiler/autoinit/ /compiler/libinit/ /compiler/include/aros/ /compiler/include/exec/ /compiler/include/dos/ /tools/genmodule/ /rom/task/ /rom/dos/ /rom/exec/ /rom/lddemon/ /workbench/libs/z/ /workbench/libs/usergroup/ /workbench/libs/fd/"
get() { # directory url revision
  d=$out/src/$1; mkdir -p "$d"; cd "$d"; git init -q .; git config gc.auto 0; git config maintenance.auto false
  git remote add o "$2"; git fetch -q --depth=1 --filter=blob:none o "$3"
  git sparse-checkout set --no-cone $paths; git checkout -q FETCH_HEAD; rm -rf "$d/.git"; }
get model-A $up 5e0716c03037986e3ca4a4f43f5e589d1170c798 &
get model-B $dw 90b917a2144d7d68188f8ee30e8ec3c378dadf5c &
get case-HO-1 $dw 426a72ea28c064a2f60f002d9fd57091fc85b1c2 &
get case-HO-2 $dw 1ff8c942d2e3fcadb03a97068ee8a08287d917ca &
wait
get case-HO-3 $dw 18ff2c54db3bd9152c69b62f9e90042ea4d9f227 &
get case-HO-4 $dw 537318aec89323ffbf516dc3f2b74c8871e18d4c &
get pair-1-left $up 5e23fd29706f38807702de5cf933d61280b91bd6 &
get pair-1-right $up 32d673d556ea7844eb753a05367d07802c7f5fb4 &
wait
get pair-2-left $up db5ca256121d8e117bbce1c4a4584a2884836e5f &
get pair-2-right $up 357f2386b29c285177f0bd1491b0045c61380565 &
get pair-3-left $dw 5fe14631310dc3dd22180f7e9244d050708cf0e5 &
get pair-3-right $dw c4af502d511486d141176d1e30bba19931013f78 &
wait
cd "$here"; cp INSTRUCTIONS.md RULES.md CONTRACT.md BACKGROUND.md scenarios.tsv pairs.md rewordings.md "$out/"
echo "done: $out"
