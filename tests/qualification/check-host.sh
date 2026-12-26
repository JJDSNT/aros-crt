#!/bin/bash
# Says what this host lacks for the suite. MIT licence.
. "$(dirname "$0")/pair.sh"; bad=0
no() { echo "MISSING: $*"; bad=1; }
[ "$(uname -sm)" = "Linux x86_64" ] || no "Linux on x86_64"
for c in bash python3 unshare ip Xvfb mount git make gcc strings xargs; do command -v "$c" > /dev/null || no "program $c"; done
t=$(mktemp -d); mkdir "$t"/{a,b,c,d}
unshare --user --map-current-user --keep-caps --mount --pid --fork --net bash -c "mount -t overlay overlay -o lowerdir=$t/a,upperdir=$t/b,workdir=$t/c $t/d && ip link set lo up" 2> /dev/null || no "overlay mounts in a user namespace (kernel 5.11 or later, user namespaces allowed)"
chmod -R u+rwx "$t"; rm -rf "$t"
[ -x "$PAIR/crosstools/x86_64-aros-gcc" ] || no "the pair's compiler: $PAIR/crosstools/x86_64-aros-gcc"
echo 'int main(void){return 0;}' | "$PAIR/crosstools/x86_64-aros-gcc" -x c -c -o /dev/null - 2> /dev/null || no "a compiler that works here (it embeds its path; the pair has to lie where it was built)"
[ -x "$PAIR/guest/boot/linux/AROSBootstrap" ] || no "the pair's guest: $PAIR/guest"
free=$(($(df -Pk . | awk 'NR==2{print $4}') / 1048576)); [ $free -ge 25 ] || no "25 GB of free disk here (there are $free), of which 15 are for building a base"
[ $bad = 0 ] && echo "host complete; $(nproc) processors, $free GB free, pair $(basename "$PAIR")"
exit $bad
