#!/bin/sh
# The launcher's Diamond / Pearl save check (port/tests/launcher_dp_save_test.c): builds it with the launcher core alone and runs it.
# Arguments: Diamond or Pearl save files, checked as both games, imported, imported again and restored from the backup.
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=${TMPDIR:-/tmp}/launcher_dp_save_test.$$
cc -std=gnu11 -O1 -w -DBWPORT_PLAT -DBWPORT_HG -DBWPORT_DP -I"$here/../src" -o "$out" "$here/launcher_dp_save_test.c" "$here/../src/launcher_core.c"
status=0
"$out" "$@" || status=$?
rm -f "$out"
exit $status
