#!/usr/bin/env python3
"""sweepcache.py: a small result cache for the sweep runners (hg_app_sweep.py first).

A play that ran on an unchanged exe, with the same play definition, save, game ROM, environment and runner code, gives the same
row: a re-run returns the stored row and the play's files instead of playing it again. One file per play,
~/.cache/bwport/sweepcache/KEY.tar.gz (BWPORT_SWEEP_CACHE overrides the dir): row.json + the files of the play's output dir.
The key is a sha256 over the parts the caller names (key()); file_sha() hashes the exe by content, so a coverage or sanitizer
build is its own exe and its own entries, never mixed with the plain one. Entries untouched for sweepcache_days (disk_budget.toml,
enforced by disk_guard.sh) go; put() also keeps the whole dir under BWPORT_SWEEP_CACHE_MB (default 200), oldest use first.

    python3 tools/sweepcache.py --stats | --prune [--days N] [--max-mb M]
"""
import hashlib
import io
import json
import os
import sys
import tarfile
import time

MAX_ENTRY = 8 << 20   # an entry bigger than this (a crash log with a huge backtrace, a shots run) is not stored
_memo = {}


def cache_dir():
    return os.environ.get('BWPORT_SWEEP_CACHE') or os.path.join(os.path.expanduser('~'), '.cache', 'bwport', 'sweepcache')


def max_mb():
    return int(os.environ.get('BWPORT_SWEEP_CACHE_MB') or 200)


def file_sha(path):
    """sha256 of a file's content (memoised per size+mtime within the process); '' when it is not there."""
    try:
        st = os.stat(path)
    except OSError:
        return ''
    k = (path, st.st_size, st.st_mtime_ns)
    if k not in _memo:
        h = hashlib.sha256()
        with open(path, 'rb') as f:
            for blk in iter(lambda: f.read(1 << 20), b''):
                h.update(blk)
        _memo[k] = h.hexdigest()
    return _memo[k]


def key(*parts):
    return hashlib.sha256(json.dumps(parts, sort_keys=True, default=str).encode()).hexdigest()[:40]


def _path(k):
    return os.path.join(cache_dir(), k + '.tar.gz')


def get(k, dest):
    """Unpack entry K into the directory DEST; returns its meta dict, or None when there is none (or it is damaged)."""
    p = _path(k)
    try:
        with tarfile.open(p, 'r:gz') as t:
            meta = json.load(t.extractfile('row.json'))
            for m in t.getmembers():
                n = os.path.normpath(m.name)
                if m.name == 'row.json' or not m.isfile() or n.startswith(('..', '/')):
                    continue
                dst = os.path.join(dest, n)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                with open(dst, 'wb') as f:
                    f.write(t.extractfile(m).read())
        os.utime(p)   # the TTL counts from the last use
        return meta
    except (OSError, tarfile.TarError, ValueError, KeyError, EOFError):
        return None


def put(k, src, meta):
    """Store META and every file under the directory SRC as entry K. False when it is too big or the cache dir is not writable."""
    try:
        os.makedirs(cache_dir(), exist_ok=True)
        tmp = _path(k) + f'.{os.getpid()}.tmp'
        with tarfile.open(tmp, 'w:gz') as t:
            b = json.dumps(meta).encode()
            ti = tarfile.TarInfo('row.json')
            ti.size, ti.mtime = len(b), time.time()
            t.addfile(ti, io.BytesIO(b))
            for root, _, files in os.walk(src):
                for fn in sorted(files):
                    full = os.path.join(root, fn)
                    t.add(full, arcname=os.path.relpath(full, src))
        if os.path.getsize(tmp) > MAX_ENTRY:
            os.remove(tmp)
            return False
        os.replace(tmp, _path(k))
        prune(max_mb=max_mb())
        return True
    except OSError:
        return False


def prune(days=None, max_mb=None):
    """Drop entries unused for DAYS days, then the least recently used ones until the dir is under MAX_MB; returns (kept, bytes)."""
    d = cache_dir()
    try:
        ents = [(e.stat().st_mtime, e.stat().st_size, e.path) for e in os.scandir(d) if e.name.endswith(('.tar.gz', '.tmp'))]
    except OSError:
        return 0, 0
    now = time.time()
    keep = []
    for mt, sz, p in sorted(ents):
        if (days is not None and now - mt > days * 86400) or (p.endswith('.tmp') and now - mt > 3600):
            os.remove(p)
        else:
            keep.append((mt, sz, p))
    tot = sum(s for _, s, _ in keep)
    while max_mb is not None and keep and tot > max_mb << 20:
        mt, sz, p = keep.pop(0)
        os.remove(p)
        tot -= sz
    return len(keep), tot


def main():
    a = sys.argv[1:]
    if '--prune' in a:
        days = int(a[a.index('--days') + 1]) if '--days' in a else None
        mm = int(a[a.index('--max-mb') + 1]) if '--max-mb' in a else max_mb()
        n, tot = prune(days, mm)
        print(f'sweepcache: {n} entries, {tot / 1e6:.1f} MB kept in {cache_dir()}')
    else:
        n, tot = prune()
        print(f'sweepcache: {n} entries, {tot / 1e6:.1f} MB in {cache_dir()}')


if __name__ == '__main__':
    main()
