#!/bin/bash
# The real GNU find against the memory of a vfork() child. MIT licence; nothing of findutils is part of this repository.
# Builds findutils 4.11.0 with the diff of AROS contrib. usage: CC="...-aros-gcc --sysroot=SDK" AR= RANLIB= DIFF=findutils-4.11.0-aros.diff find.sh NEW_DIR
# Then, in AROS, with N standing for 270 letters n (longer than the 256 bytes that quotearg.c has ready):
#   MakeDir RAM:fd, files RAM:fd/a, RAM:fd/bbbbbbbbbbbbbbbbbbbbbbbbbbbbbb, RAM:fd/c; CD RAM:
#   find fd nosuchpath -type f -exec N{} ";" *>RAM:e2      right: four messages, one for each file and one for nosuchpath
set -euo pipefail; diff=$(realpath "$DIFF"); mkdir "$1"; cd "$1"
curl -sSL -A source-reader -o f.tar.xz https://ftp.gnu.org/gnu/findutils/findutils-4.11.0.tar.xz
echo "bfd19cb06cc71f3352d567e90284d8cdac02ac89774bbeadf0b533b0c11432fd  f.tar.xz" | sha256sum -c; tar xf f.tar.xz; patch -s -p1 -d findutils-4.11.0 < "$diff"
# open(".") fails on the AROS used here, unchanged or not, and find then gives up: remember the directory by the name "", which is the current one
sed -i 's/^  cwd->desc = open (".", O_SEARCH | O_CLOEXEC);/  cwd->desc = -1; cwd->name = strdup (""); return 0;/; s/^#include <errno.h>/&\n#include <string.h>/' findutils-4.11.0/gl/lib/save-cwd.c
mkdir b; cd b; ../findutils-4.11.0/configure --host=x86_64-aros --disable-nls --disable-year2038 CC="$CC" AR="$AR" RANLIB="$RANLIB" CFLAGS="-O2 -w"; make -j3; ls -l find/find
