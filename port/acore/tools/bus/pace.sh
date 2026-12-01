#!/bin/bash
# tick pacing check: BWPORT_PRESENTLOG of a real-time play; prints ticks per second from the T lines and the U (uncapped) count
mkdir -p build/rate
export BWPORT_PRESENTLOG=$PWD/build/rate/pl.txt BWPORT_AUDIORATE=1 BWPORT_AUDIO_FAKEDEV=48000,480 BWPORT_MUSICNORMAL=on
python3 tools/port_run.py --play black/route1-battle --realtime --skip 1 --dir build/port/run_pl 2>&1 | tail -1
grep -i "framerate\|frameskip\|speed" build/port/run_pl/sim_config.ini "build/port/run_pl/Pokemon Black/sim_config.ini" 2>/dev/null | head
python3 - build/rate/pl.txt <<'PY'
import sys
T = []; U = 0; other = {}
for l in open(sys.argv[1]):
    p = l.split()
    if p[0] == 'T': T.append((int(p[1]), int(p[2])))
    elif p[0] == 'U': U += 1
    else: other[p[0]] = other.get(p[0], 0) + 1
print('T lines', len(T), 'U lines', U, 'other', other)
restarts = sum(1 for i in range(1, len(T)) if T[i][1] <= T[i-1][1])
print('timeline restarts', restarts)
t0 = T[0][0]
for s in range(0, (T[-1][0] - t0) // 1000000, 5):
    n = sum(1 for t, _ in T if t0 + s * 1e6 <= t < t0 + (s + 1) * 1e6)
    print(f'  {s}s: {n} ticks', end=';')
print()
d = [T[i][0] - T[i-1][0] for i in range(1, len(T)) if T[i][1] == T[i-1][1] + 1]
d.sort(); print('tick interval us: median', d[len(d)//2], 'p5', d[len(d)//20], 'p95', d[len(d)*19//20])
PY
grep "audiorate: ticks" build/port/run_pl/out/log.txt | tail -3
