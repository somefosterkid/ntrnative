#!/bin/bash
# Audio rate counters (BWPORT_AUDIORATE) for a Black wild battle (tools/plays/black/snd1-battle) in real time, Music at normal speed.
# usage: bash port/acore/tools/bus/rate_battle.sh [CASE ...]   CASE = NAME:GAME/PLAY:BATTLESPEED:GAMESPEED:MUSICNORMAL:DEVICE
#   DEVICE: dummy (SDL's), fake=RATE,FRAMES (BWPORT_AUDIO_FAKEDEV: an exactly clocked device), or an SDL driver name
# Run from the repo root (offloaded: shipped with the job); logs in build/rate/NAME.log, one summary per case
mkdir -p build/rate
cases="$*"
[ -z "$cases" ] && cases="fbs4:black/snd1-battle:4:1:on:fake=48000,480"
for c in $cases; do
  IFS=: read -r name play bs gs mn dev <<<"$c"
  unset BWPORT_AUDIO_FAKEDEV BWPORT_RUN_AUDIODRIVER
  case "$dev" in fake=*) export BWPORT_AUDIO_FAKEDEV=${dev#fake=} ;; dummy) ;; *) export BWPORT_RUN_AUDIODRIVER=$dev ;; esac
  export BWPORT_AUDIORATE=1 BWPORT_AUDIOLOG=1 BWPORT_TICKLOG=1 BWPORT_SNDLOG=1 BWPORT_BATTLESPEED=$bs BWPORT_GAMESPEED=$gs BWPORT_MUSICNORMAL=$mn
  v=$(python3 tools/port_run.py --play $play --realtime --skip 1 --dir build/port/run_$name 2>&1 | tail -1)
  cp build/port/run_$name/out/log.txt build/rate/$name.log 2>/dev/null
  echo "== $name ($play bs $bs gs $gs mn $mn $dev): $v"
  grep -a -m2 "audio: device\|audio: fake\|audio: no output\|SDL Error" build/rate/$name.log
  python3 - build/rate/$name.log <<'PY'
import re, sys
S = {}
for line in open(sys.argv[1], errors='replace'):
    m = re.match(r'audiorate: dt ([\d.]+) S (\d) split (\d) push (\d+) in (\d+) out (\d+) dev (\d+) .* mus made (\d+) used (\d+) dropped (\d+) under (\d+) fill (\d+)', line)
    if m:
        v = [float(x) for x in m.groups()]
        k = (int(v[1]), int(v[2]))
        S.setdefault(k, []).append(v)
for k, rows in sorted(S.items()):
    rows = rows[1:] if len(rows) > 3 else rows
    if not rows: continue
    med = lambda i: sorted(r[i] for r in rows)[len(rows) // 2]
    tot = lambda i: sum(r[i] for r in rows)
    print(f'  S {k[0]} split {k[1]}: {len(rows)} s; median/s push {med(3):.0f} in {med(4):.0f} out {med(5):.0f} dev {med(6):.0f} mus used {med(8):.0f}; '
          f'mus used/out {tot(8) / max(1, tot(5)):.4f} (sum); used min..max {min(r[8] for r in rows):.0f}..{max(r[8] for r in rows):.0f}; dropped {tot(9):.0f} under {tot(10):.0f}')
PY
  grep -a "ticklog" build/rate/$name.log | grep -o "s10 j[0-9]* m[0-9]* f[0-9]*" | awk '{print $2, $3, $4}' | tr -d 'jmf' | awk '{t=$1+$2+$3; if (t>0) printf "%d ", t} END {print ""}' | sed 's/^/  slot10 ticks\/s: /'
done
