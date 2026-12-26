#!/bin/bash
# Builds AROS 5e0716c030 with the pair's compiler, and from it the bases of
# recipes.tsv. MIT licence.
# usage: make-base.sh WORKDIR [BASE...]        default: 5e07 5e07+close1
#   PAIR=       the matched pair (pair.sh)
#   AROS_GIT=   where to fetch AROS from, default github
#   PORTS=      cache for the sources of third parties, default WORKDIR/ports
#   JOBS=       default: all processors but one
#   REV=        another revision of AROS, in a WORKDIR of its own; with TREE=1 it stops
#               when all of AROS is built
#   EXTRA=      "MMAKE:LIBRARY ...": stock libraries linked again with the genmodule of
#               each base, into WORKDIR/extra/BASE/Libs; 5e07 must come last, as always
# Leaves: WORKDIR/systems/BASE/{Libs,C}, WORKDIR/sdk.env for build.sh.
# WORKDIR/{src,build} are kept; a second call builds only what is missing.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); . "$here/pair.sh"
rev=${REV:-5e0716c03037986e3ca4a4f43f5e589d1170c798}; patches=$(realpath -e "$here/../../patches")
[ $# -ge 1 ] || { sed -n '2,16s/^# //p' "$0"; exit 2; }
mkdir -p "$1"; w=$(cd "$1" && pwd); shift; [ $# -gt 0 ] || set -- 5e07 5e07+close1
jobs=${JOBS:-$(($(nproc) > 1 ? $(nproc) - 1 : 1))}; ports=${PORTS:-$w/ports}; mkdir -p "$ports"
say() { echo "[$(date +%T)] $*"; }
quiet() { local log=$w/$1.log; shift; "$@" > "$log" 2>&1 || { tail -20 "$log" >&2; echo "failed; all of it in $log" >&2; exit 1; }; }
for b; do cut -f1 "$here/recipes.tsv" | grep -qxF "$b" || { echo "no recipe for $b" >&2; exit 2; }; done
if [ ! -e "$w/src/.fetched" ]; then
	say "fetching AROS $rev and its submodules"
	[ -e "$w/src/.git" ] || git init -q "$w/src"
	quiet fetch git -C "$w/src" fetch --depth 1 "${AROS_GIT:-https://github.com/aros-development-team/AROS.git}" "$rev"
	git -C "$w/src" checkout -q --force "$rev"
	quiet submodules git -C "$w/src" submodule update --init --depth 1 --jobs 8
	touch "$w/src/.fetched"
fi
b=$w/build
if [ ! -e "$b/.complete" ]; then
	mkdir -p "$b"; cd "$b"
	say "configuring"; [ -e config.status ] || quiet configure "$w/src/configure" --target=linux-x86_64 --with-aros-toolchain=yes --with-aros-toolchain-install="$PAIR/crosstools" --with-portssources="$ports"
	say "building all of AROS with $jobs jobs; this takes long"; quiet make make -j"$jobs"
	touch .complete
fi
[ -z "${TREE:-}" ] || { say "all of AROS $rev is built in $b"; trap - EXIT; exit 0; }
out=$b/bin/linux-x86_64/AROS/Libs
clean() { git -C "$w/src" checkout -q -- compiler rom tools; git -C "$w/src" clean -fdq compiler rom tools; }
trap clean EXIT
genmodule() { # BASE : configure built this tool; again only if its sources are others now
	local g=$b/bin/linux-x86_64/tools/genmodule d=$w/src/tools/genmodule sum
	sum=$(cat "$d"/*.[ch] | sha256sum); [ -e "$g.sum" ] || (git -C "$w/src" archive HEAD tools/genmodule | tar -xO --wildcards '*.[ch]' | sha256sum) > "$g.sum"
	[ "$sum" = "$(cat "$g.sum")" ] && return
	quiet "make-$1-genmodule" gcc -g -I"$b/bin/linux-x86_64/gen/include" -I"$b/tools/genmodule" $(sed -n 's/^ *\([a-z0-9]*\.c\).*/\1/p' "$d/Makefile.deps" | sed "s#^#$d/#") -o "$g"; echo "$sum" > "$g.sum"
}
build() { # BASE : its sources into the tree, its libraries into systems/
	local base=$1 list targets p
	list=$(awk -F'\t' -v b="$base" '$1==b{print $2}' "$here/recipes.tsv"); targets=$(awk -F'\t' -v b="$base" '$1==b{print $3}' "$here/recipes.tsv")
	clean; for p in $list; do [ "$p" = - ] || git -C "$w/src" apply "$patches/$p"; done
	cd "$b"; genmodule "$base"
	for p in compiler-stdc compiler-posixc kernel-dos $(grep -ow kernel-lddemon <<< "$targets"); do quiet "make-$base-$p" make -j"$jobs" $p-quick; done
	rm -rf "$w/systems/$base"; mkdir -p "$w/systems/$base"/{Libs,C}
	cp "$out"/{dos,stdc,stdcio,posixc}.library "$w/systems/$base/Libs/"
	[[ $targets != *kernel-lddemon* ]] || { mkdir "$w/systems/$base/Devs"; cp "$out/../Devs/lddemon.resource" "$w/systems/$base/Devs/"; }
	cp bin/linux-x86_64/tools/genmodule "$w/systems/$base/genmodule"	# for libraries that have to be linked again with it
	echo "$base: 5e0716c030 with ${list}" > "$w/systems/$base/C/system.txt"
	python3 -I "$here/which-base.py" "$w/systems/$base" --sums | sed "s/^/$base\t/; s/ /\t/" > "$w/built.new"; mv "$w/built.new" "$w/systems/$base/built.tsv"
	for p in ${EXTRA:-}; do
		rm -f "$out/${p#*:}.library"; quiet "make-$base-${p%%:*}" make -j"$jobs" "${p%%:*}"; [ -e "$out/${p#*:}.library" ]
		mkdir -p "$w/extra/$base/Libs"; cp "$out/${p#*:}.library" "$w/extra/$base/Libs/"
	done
	say "$(python3 -I "$here/which-base.py" "$w/systems/$base")"
}
for x; do [ "$x" = 5e07 ] || build "$x"; done
build 5e07		# last: the SDK that the programs are built with belongs to the reference
{ echo "export PAIR='$PAIR'"; echo "export SDK='$b/bin/linux-x86_64/AROS/Developer'"; echo "export GENMODULE='$b/bin/linux-x86_64/tools/genmodule'"; } > "$w/sdk.env"
say "done. Next: . $w/sdk.env; $here/build.sh $w/programs"
