#!/bin/sh
# Builds port/tests/g3_equiv_test.cpp against libntr's geometry-command processor as it is in this tree and as it was at
# OLD_REF, runs both on the same random command lists and compares what the game could read afterwards (the G3 register
# block). Exit 0 = identical.
#   port/tests/run_g3_equiv_test.sh [PORT_BUILD_DIR] [OLD_REF]      (default build/port/linux, the tree's HEAD)
# PORT_BUILD_DIR is a built PC port (ninja made libntr's archives there); its compile command for g3_handler.cpp gives the flags.
set -e
cd "$(git rev-parse --show-toplevel)"
B=${1:-build/port/linux} OLD=${2:-HEAD}
OUT=${TMPDIR:-/tmp}/g3_equiv.$$
mkdir -p "$OUT"
SRC=port/subprojects/libntr/libraries/sim/src
CMD=$(ninja -C "$B" -t commands | grep -F "sim/src/g3_handler.cpp" | grep -F -- " -c " | head -1)
[ -n "$CMD" ] || { echo "run_g3_equiv_test: no compile command for g3_handler.cpp in $B"; exit 2; }
cc_obj() {   # SOURCE OBJECT: the same command with another source and object
    python3 - "$CMD" "$1" "$2" "$B" <<'PY' | sh
import re, sys, os
cmd, src, obj, b = sys.argv[1:5]
cmd = re.sub(r' -MD -MQ \S+ -MF \S+', '', cmd)
cmd = re.sub(r' -o \S+', ' -o ' + obj, cmd)
cmd = re.sub(r' -c \S+', ' -c ' + os.path.abspath(src), cmd)
print('cd ' + b + ' && ' + cmd)
PY
}
mkdir -p "$OUT/new" "$OUT/old"
cc_obj "$SRC/g3_handler.cpp" "$OUT/new/g3_handler.o"
cc_obj "$SRC/sim_g3_CommandProcessor.cpp" "$OUT/new/cp.o"
cc_obj port/tests/g3_equiv_test.cpp "$OUT/test.o"
for f in g3_handler sim_g3_CommandProcessor; do git show "$OLD:$SRC/$f.cpp" > "$SRC/old_$f.cpp"; done
trap 'rm -f "$SRC"/old_g3_handler.cpp "$SRC"/old_sim_g3_CommandProcessor.cpp; rm -rf "$OUT"' EXIT
cc_obj "$SRC/old_g3_handler.cpp" "$OUT/old/g3_handler.o"
cc_obj "$SRC/old_sim_g3_CommandProcessor.cpp" "$OUT/old/cp.o"
LIBS=$(find "$B/subprojects/libntr" -name 'lib*.a' | sort)
for v in new old; do
    # a symbol the test's own objects define wins over the archives' copy
    g++ -no-pie -o "$OUT/t_$v" "$OUT/test.o" "$OUT/$v/g3_handler.o" "$OUT/$v/cp.o" -Wl,--start-group $LIBS -Wl,--end-group \
        -lSDL2 -lpthread -lm -ldl -Wl,--allow-multiple-definition -Wl,--unresolved-symbols=ignore-all
done
N=${G3_LISTS:-3000}
for seed in 1 2 3; do
    for v in old new; do
        "$OUT/t_$v" $N $seed > "$OUT/$v.$seed.txt" || {
            echo "g3_equiv_test: $v crashed (seed $seed) after $(wc -l < "$OUT/$v.$seed.txt") lists"
            command -v gdb >/dev/null && gdb -batch -ex "watch s_curMtxMode if (int)s_curMtxMode > 3" -ex run -ex bt --args "$OUT/t_$v" $N $seed 2>&1 | tail -16 | cut -c1-200
            exit 1
        }
    done
    tail -1 "$OUT/new.$seed.txt"
    cmp "$OUT/new.$seed.txt" "$OUT/old.$seed.txt" || { echo "g3_equiv_test: seed $seed DIFFERS"; diff "$OUT/new.$seed.txt" "$OUT/old.$seed.txt" | head -5; exit 1; }
    # not a vacuous run: the register block changes
    [ "$(cut -d' ' -f3 "$OUT/new.$seed.txt" | sort -u | wc -l)" -gt 100 ] || { echo "g3_equiv_test: seed $seed: the state hardly changes"; exit 1; }
done
echo "g3_equiv_test: ok (3 seeds x $N lists identical)"
