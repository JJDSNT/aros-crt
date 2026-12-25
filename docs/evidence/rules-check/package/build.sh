#!/bin/sh
# Builds an evaluator's folder from public revisions. usage: build.sh <new directory>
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
wait
get tree-1 $up d62046e69d4dc6252cec5947e0a74fb7265b30a7 &
get tree-2 $up cf305037adbc34dbe47cc1777f2a560eda58232d &
wait
get pair-left $up 966097d4c07fe5a1af3b20ebaa41d40dd8311c09 &
get pair-right $up 4a5ed5de5bf51e88ec9712fcd506f8382cdf4bd4 &
wait
cd "$here"; cp INSTRUCTIONS.md RULES.md CONTRACT.md BACKGROUND.md EVIDENCE.md cases.tsv "$out/"; mkdir -p "$out/results"
echo "done: $out"
