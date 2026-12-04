#!/bin/bash
# The quick check, for every merge and push (about a minute; docs/port-worker.md, "Routes"): builds build/port/macos's bwport, then
# replays the legs flagged `quick` in tools/routes/*.txt for all four games, in parallel, in Max from saves, after the unit checks of
# tools/controls_config_test.py. Ends with PASS or FAIL.
# The full route (tools/route.py all, or one GAME) is for changes to game code, pokebw2 patches or the port's game hooks, and before an IPA.
# tools/check.sh [route.py options, e.g. -j 6]
ROOT=$(cd "$(dirname "$0")/.." && pwd)
LOG=${TMPDIR:-/tmp}/check-build.log
if [ -d "$ROOT/build/port/macos" ]; then
  nice -n 10 ninja -C "$ROOT/build/port/macos" bwport > "$LOG" 2>&1 || { tail -5 "$LOG"; echo "check: FAIL (build)"; exit 1; }
fi
# the controller mapper's and the button colours' config code (a few seconds; its --mutants and --game are the mapper's own gate,
# docs/settings-layout.md "Controller buttons"): the flags of the macOS build there is
for b in macos macos-release; do
  if [ -f "$ROOT/build/port/$b/build.ninja" ]; then
    BWPORT_BUILD="$ROOT/build/port/$b" python3 "$ROOT/tools/controls_config_test.py" > "$LOG.controls" 2>&1 ||
      { tail -5 "$LOG.controls"; echo "check: FAIL (tools/controls_config_test.py)"; exit 1; }
    break
  fi
done
if "$ROOT/tools/route.py" all --quick "$@"; then echo "check: PASS"; else echo "check: FAIL"; exit 1; fi
