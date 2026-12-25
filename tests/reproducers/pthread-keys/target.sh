# Sourced: sets gcc (an array) and ar for TARGET.
#   up, m68k  the current pairs of aros-sdk
#   smp       the hosted pair's compiler with the SDK of a hosted SMP build,
#             SMP_SDK=.../AROS/Developer (its semaphores have another layout)
#   raspi     raspi-aarch64 with SMP: RASPI_CC, a compiler (or a wrapper) that
#             finds the target's SDK, and RASPI_AR
hosted=$(realpath "$HOME/aros-sdk/hosted-x86_64/current")
m68k=$(realpath "$HOME/aros-sdk/amiga-m68k/current")
case ${TARGET:-up} in
up) gcc=("$hosted/bin/x86_64-aros-gcc"); ar=$hosted/bin/x86_64-aros-ar ;;
smp) gcc=("$hosted/crosstools/x86_64-aros-gcc" "--sysroot=${SMP_SDK:?}"); ar=$hosted/bin/x86_64-aros-ar ;;
m68k) gcc=("$m68k/bin/m68k-aros-gcc"); ar=$m68k/bin/m68k-aros-ar ;;
raspi) gcc=("${RASPI_CC:?}"); ar=${RASPI_AR:?} ;;
*) echo "unknown TARGET" >&2; exit 2 ;;
esac
