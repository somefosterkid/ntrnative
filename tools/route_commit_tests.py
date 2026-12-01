#!/usr/bin/env python3
"""tools/route_commit.sh in a scratch repo: the Worker trailer, the default file list, a text-check finding stops the commit."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent / "route_commit.sh"


def repo(check_exit):
    d = Path(tempfile.mkdtemp())
    run = lambda *a: subprocess.run(a, cwd=d, check=True, capture_output=True, text=True)  # noqa: E731
    run("git", "init", "-q", "-b", "wt-zz9")
    run("git", "config", "user.email", "t@t")
    run("git", "config", "user.name", "t")
    (d / "tools/routes").mkdir(parents=True)
    (d / "tools/rom_text_check.py").write_text(f"import sys\nprint('checked', sys.argv[1:])\nsys.exit({check_exit})\n")
    (d / "tools/routes/hg.txt").write_text("a\n")
    run("git", "add", "-A")
    run("git", "commit", "-q", "-m", "base")
    (d / "tools/routes/hg.txt").write_text("a\nb\n")
    return d


def go(d, *args, env=None):
    return subprocess.run(["bash", str(SCRIPT), *args], cwd=d, capture_output=True, text=True, env=dict(os.environ, **(env or {})))


def test_commits_the_changed_route_file_with_the_trailer():
    d = repo(0)
    p = go(d, "route hg x: why")
    assert p.returncode == 0 and "route hg x: why" in p.stdout and "checked ['tools/routes/hg.txt']" in p.stdout, p
    body = subprocess.run(["git", "log", "-1", "--format=%B"], cwd=d, capture_output=True, text=True).stdout
    assert body == "route hg x: why\n\nWorker: zz9\n\n", repr(body)


def test_worker_env_names_the_trailer_and_files_can_be_given():
    d = repo(0)
    (d / "other.txt").write_text("x")
    p = go(d, "m", "tools/routes/hg.txt", env={"WORKER": "abc"})
    assert p.returncode == 0, p
    assert "Worker" + ": abc" in subprocess.run(["git", "log", "-1", "--format=%B"], cwd=d, capture_output=True, text=True).stdout


def test_a_finding_stops_the_commit():
    d = repo(1)
    p = go(d, "m")
    assert p.returncode == 1 and "not committed" in p.stderr, p
    assert subprocess.run(["git", "log", "--oneline"], cwd=d, capture_output=True, text=True).stdout.count("\n") == 1


def test_nothing_changed_and_no_message():
    d = repo(0)
    subprocess.run(["git", "checkout", "-q", "tools/routes/hg.txt"], cwd=d, check=True)
    assert go(d, "m").returncode == 2
    assert go(d).returncode == 2


if __name__ == "__main__":
    bad = 0
    for name, fn in sorted(globals().items()):
        if name.startswith("test_"):
            try:
                fn()
                print("ok", name)
            except AssertionError as e:
                bad += 1
                print("FAIL", name, e)
    sys.exit(1 if bad else 0)
