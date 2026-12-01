#!/usr/bin/env python3
# lag.py REF.wav REFSTART RUN.wav RUNSTART [SECS] [WIN]: music-alone WAVs (DS rate) cut at the same sequence start; for each
# WIN-second window of RUN, the best lag (samples) into REF within +-LAGMAX: a steady music has a constant lag, a speed-up a
# lag that grows (RUN ahead), a skip a jump. Prints t, lag, corr per window, and the drift (lag change / time).
import sys, wave, numpy as np
def rd(p):
    w = wave.open(p); n = w.getnframes(); a = np.frombuffer(w.readframes(n), dtype='<i2').reshape(-1, w.getnchannels())
    return a.mean(axis=1).astype(np.float64), w.getframerate()
ref, r = rd(sys.argv[1]); rs = int(sys.argv[2]); run, r2 = rd(sys.argv[3]); us = int(sys.argv[4])
secs = float(sys.argv[5]) if len(sys.argv) > 5 else 30.0; win = float(sys.argv[6]) if len(sys.argv) > 6 else 0.5
ref = ref[rs:]; run = run[us:]
W = int(win * r); L = int(0.6 * r)
prev = None
out = []
for k in range(int(secs / win)):
    a = run[k * W:(k + 1) * W]
    if len(a) < W: break
    c0 = k * W - L if prev is None else k * W + prev - L
    lo = max(0, c0); hi = min(len(ref) - W, c0 + 2 * L)
    if hi <= lo: break
    seg = ref[lo:hi + W]
    if np.sqrt((a * a).mean()) < 30: out.append((k * win, None, 0)); continue
    n = 1
    while n < len(seg) + W: n *= 2
    cc = np.fft.irfft(np.fft.rfft(seg, n) * np.conj(np.fft.rfft(a, n)), n)[:hi - lo + 1]
    cs = np.concatenate(([0.0], np.cumsum(seg * seg)))
    e = np.sqrt((cs[W:W + hi - lo + 1] - cs[:hi - lo + 1]) * (a * a).sum()) + 1e-9
    j = int(np.argmax(cc / e)); lag = lo + j - k * W
    out.append((k * win, lag, cc[j] / e[j])); prev = lag
for t, lag, c in out:
    print(f'{t:6.1f} {"   -" if lag is None else lag:>8} {c:5.2f}')
v = [(t, l) for t, l, c in out if l is not None and c > 0.6]
if len(v) > 2:
    t = np.array([x[0] for x in v]); l = np.array([x[1] for x in v])
    print(f'drift {np.polyfit(t, l, 1)[0]:+.1f} samples/s ({np.polyfit(t, l, 1)[0] / r * 100:+.2f} % speed), lag range {l.min()}..{l.max()}, windows {len(v)}/{len(out)}')
