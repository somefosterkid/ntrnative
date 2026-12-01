#!/bin/bash
# Commit route legs: bash tools/route_commit.sh "message" [FILE ...]
# Checks the files for game text (tools/rom_text_check.py: the ROM index comes from a disk cache, a fraction of a second warm),
# stages them and commits with the worker trailer as the last line (ID = the last dash-separated part of the branch's name;
# WORKER=ID overrides).
# FILE defaults to the changed files under tools/routes/. Prints the one-line commit; exit 1 when the text check finds something.
set -o pipefail
cd "$(git rev-parse --show-toplevel)" || exit 2
msg=$1
[ -n "$msg" ] || { echo "usage: bash tools/route_commit.sh \"message\" [FILE ...]" >&2; exit 2; }
shift
files=("$@")
if [ ${#files[@]} -eq 0 ]; then
    mapfile -t files < <(git diff --name-only -- tools/routes)
fi
[ ${#files[@]} -gt 0 ] || { echo "route_commit: no changed file under tools/routes/" >&2; exit 2; }
python3 tools/rom_text_check.py "${files[@]}" 2>&1 | tail -2
[ "${PIPESTATUS[0]}" -eq 0 ] || { echo "route_commit: rom_text_check found game text: not committed" >&2; exit 1; }
branch=$(git symbolic-ref --short HEAD)
id=${WORKER:-${branch##*-}}
f=$(mktemp)
printf '%s\n\nWorker: %s\n' "$msg" "$id" > "$f"
git add -- "${files[@]}" && git commit -q -F "$f"
rc=$?
rm -f "$f"
[ $rc -eq 0 ] && git log --oneline -1
exit $rc
