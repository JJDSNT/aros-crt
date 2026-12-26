# Sourced. The matched pair (toolchain and guest) of aros-sdk; PAIR= names another place.
PAIR=$(realpath -e "${PAIR:-$HOME/aros-sdk/hosted-x86_64/current}") || { echo "no pair: set PAIR, see docs/run-the-suite.md" >&2; exit 2; }
export PAIR
