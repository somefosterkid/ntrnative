#!/usr/bin/env python3
"""Seam saves for parallel route writing: `route.py GAME seam` builds, `route.py GAME seamcheck` checks the stitch.

    route.py GAME seam FROM_SAVE --like TARGET_SAVE --name NEW [--desc TEXT]
    route.py GAME seam FROM_SAVE --spec FILE --name NEW         # no target save yet: what the target has, listed by hand
    route.py GAME seamcheck A_END_SAVE B_START_SAVE             # segment A's end against segment B's start

A seam is a CHEAT leg from a real save: the X: tokens (money, badges, items, party level, flags, works) and a warp that make the
game state of the target (a later real save, or a hand-written spec) in one leg; it is run x3 (SAME) and stored as NEW. The writer of
segment B starts from NEW while segment A is still being written; when A reaches the seam, `seamcheck A_END NEW` says what differs.
The leg is a test leg (BWPORT_ROUTES_DIR: it never touches tools/routes/GAME.txt); its tokens and the story names are printed.

--spec FILE, one `key: values` a line (`#` comments), numbers decimal or 0x:
    money: 60448            badges: 3 4          (bit numbers: Johto 0..7, Kanto 8..15 / Gen 5 0..7)
    items: 382x1 4x5        (item ID x count, added to the bag)
    flags: 0x9c 0x156 -0x1fb   (a leading - clears)        works: 0x407c=4 0x411f=2
    lv: 0=39 1=30           (party slot = level; Gen 4)    mon: 25x10 (species x level, added; Gen 4)    heal: yes (Gen 4)
    place: ZONE X Z [DIR]   (DIR 0 up 1 down 2 left 3 right; the warp)
The story ids of a spec can come from `tools/story.py GAME who-sets flag 0x.. | work 0x..` and the decomp's event scripts.

What `--like` cannot copy (printed as the remaining difference): items or badges the target has fewer of, a species that changed,
moves, the PC, the Pokedex, NPC positions and anything else not in the story flags/works. Counters, RNG and play time are never
compared. The facts a seamcheck calls MATTER: place, badges, party species/levels, key items and TMs, story flags and works;
money, other bag items and party HP are MINOR (listed).
"""
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import route_state  # noqa: E402

GEN4 = route_state.GEN4
LOCAL_WORKS = range(0x4000, 0x4020)   # a zone's own puzzle state, cleared at each map change (story.py LOCAL_WORKS)
MINOR_POCKETS = ("items", "medicine", "berries", "balls", "battle", "mail")   # the story rides on key items and TMs/HMs
COUNTER = re.compile(r"STEPS|STEP_COUNT|FRIENDSHIP|_RAND|TIMER|TURNS|DAY_COUNT|POISON|WALK_|_TIME$")   # works that only count (names, when known)
SHOW = 12


def num(s):
    return int(s, 0)


def parse_spec(text):
    """a --spec file -> the seam dict (see the module doc); raises ValueError naming the line"""
    sp = dict(money=None, badges=[], items=[], flags_on=[], flags_off=[], works={}, lv={}, mons=[], heal=False, place=None)
    for n, line in enumerate(text.splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        key, _, rest = line.partition(":")
        v = rest.split()
        try:
            if key == "money":
                sp["money"] = num(v[0])
            elif key == "badges":
                sp["badges"] += [num(x) for x in v]
            elif key == "items":
                sp["items"] += [tuple(num(y) for y in x.split("x")) for x in v]
            elif key == "flags":
                for x in v:
                    (sp["flags_off"] if x.startswith("-") else sp["flags_on"]).append(num(x.lstrip("-")))
            elif key == "works":
                sp["works"].update({num(x.split("=")[0]): num(x.split("=")[1]) for x in v})
            elif key == "lv":
                sp["lv"].update({num(x.split("=")[0]): num(x.split("=")[1]) for x in v})
            elif key == "mon":
                sp["mons"] += [tuple(num(y) for y in x.split("x")) for x in v]
            elif key == "heal":
                sp["heal"] = v[0].lower() in ("1", "yes", "true")
            elif key == "place":
                sp["place"] = tuple(num(x) for x in v[:4])
                if len(sp["place"]) < 3:
                    raise ValueError("place needs ZONE X Z")
            else:
                raise ValueError("unknown key %r" % key)
        except (ValueError, IndexError) as e:
            raise ValueError("spec line %d (%s): %s" % (n, line, e))
    return sp


def ignored_flags(game, st):
    """flags a diff leaves out: a zone's own (cleared at each map change) and the daily ones"""
    import story
    local = set(story.TEMP_FLAGS) | set(range(1, 0x41) if game in GEN4 else story.LOCAL_FLAGS)
    return local | set(story.DAILY_FLAGS.get(game, ()))


def spec_from_diff(game, a, b):
    """FROM save a -> TARGET save b: (the seam dict, [what the tokens cannot do])"""
    sp = parse_spec("")
    skip = ignored_flags(game, a)
    names = names_for(game)
    notes = []
    if a.money != b.money:
        sp["money"] = b.money
    for bit in range(16):
        have, want = a.badge_bits >> bit & 1, b.badge_bits >> bit & 1
        if want and not have:
            sp["badges"].append(bit)
        elif have and not want:
            notes.append("badge %d is held in FROM but not in TARGET (cannot be taken away)" % bit)
    for pocket in b.bag:
        for item, n in sorted(b.bag[pocket].items()):
            was = a.bag.get(pocket, {}).get(item, 0)
            if n > was:
                sp["items"].append((item, n - was))
        for item, was in sorted(a.bag.get(pocket, {}).items()):
            if b.bag[pocket].get(item, 0) < was:
                notes.append("item %d x%d -> x%d (%s): cannot be removed" % (item, was, b.bag[pocket].get(item, 0), pocket))
    sp["flags_on"] = sorted(b.flags - a.flags - skip)
    sp["flags_off"] = sorted(a.flags - b.flags - skip)
    for k in sorted(set(a.works) | set(b.works)):
        if a.works.get(k, 0) != b.works.get(k, 0) and k not in LOCAL_WORKS and not COUNTER.search(names.get(k, "")):
            sp["works"][k] = b.works.get(k, 0)
    if game in GEN4:
        for i, p in enumerate(b.party):
            if i >= len(a.party):
                sp["mons"].append((p[0], p[1]))
            elif a.party[i][0] != p[0]:
                notes.append("party slot %d: species %d -> %d (an evolution / another Pokemon: not a cheat)" % (i, a.party[i][0], p[0]))
            elif a.party[i][1] != p[1]:
                sp["lv"][i] = p[1]
        if len(b.party) < len(a.party):
            notes.append("party: %d Pokemon in FROM, %d in TARGET (cannot be removed)" % (len(a.party), len(b.party)))
        if any(p[2] < p[3] for p in a.party) and all(p[2] == p[3] for p in b.party):
            sp["heal"] = True
    elif a.party != b.party:
        notes.append("party differs (X:lv / X:mon on Gen 5: only X:mon exists; the party is not copied)")
    if (a.zone, a.tile) != (b.zone, b.tile):
        sp["place"] = (b.zone,) + tuple(b.tile) + ((b.face,) if getattr(b, "face", None) is not None else ())
    return sp, notes


def tokens(game, sp):
    """the pilot line of the seam leg (X: cheats in the order money, badges, items, party, works, flags; the warp last)"""
    t = ["Pa"] + (["Wf:60"] if game in GEN4 else [])
    if sp["money"] is not None:
        t.append("X:money:%d" % sp["money"])
    t += ["X:badge:%d" % b for b in sp["badges"]]
    t += ["X:item:%d:%d" % it for it in sp["items"]]
    t += ["X:mon:%d:%d" % m for m in sp["mons"]]
    t += ["X:lv:%d:%d" % kv for kv in sorted(sp["lv"].items())]
    if sp["heal"]:
        t.append("X:heal")
    t += ["X:work:0x%x:%d" % kv for kv in sorted(sp["works"].items())]
    t += ["X:flag:0x%x:1" % f for f in sp["flags_on"]] + ["X:flag:0x%x:0" % f for f in sp["flags_off"]]
    if sp["place"]:
        t.append("X:warp:" + ":".join(str(x) for x in sp["place"]))
        t.append("Wf:60")
    t += ["S", "W30"]
    return " ".join(t)


def names_for(game):
    try:
        import route_story_names as N
        # dp, pe: pokediamond's constants/flags.h and vars.h hold no flag or var names (only the counts): numbers only, no reader
        return N.read_pt() if game == "pt" else N.read_hg() if game in ("hg", "ss") else {}
    except (OSError, SystemExit):
        return {}


def comment_lines(game, sp, like):
    """`#` lines for the leg: what it stands in for, with the story names of its flags and works"""
    names = names_for(game)

    def nm(i):
        return "0x%x %s" % (i, names[i]) if i in names else "0x%x" % i
    out = ["# SEAM %s: cheat tokens, not a playthrough (tools/route_seam.py); stands in for %s" % (game, like)]
    if sp["flags_on"] or sp["flags_off"]:
        out.append("# flags: " + ", ".join(["+" + nm(f) for f in sp["flags_on"]] + ["-" + nm(f) for f in sp["flags_off"]]))
    if sp["works"]:
        out.append("# works: " + ", ".join("%s=%d" % (nm(k), v) for k, v in sorted(sp["works"].items())))
    return out


def split_diff(game, a, b):
    """SaveA -> SaveB: (matters, minor), lists of text lines; counters, RNG and play time are not read at all"""
    skip = ignored_flags(game, a)
    names = names_for(game)

    def nm(i):
        return "0x%x%s" % (i, " " + names[i] if i in names else "")

    def cut(items):
        return "; ".join(items[:SHOW]) + ("; +%d more" % (len(items) - SHOW) if len(items) > SHOW else "")
    matter, minor = [], []
    if (a.zone, a.tile) != (b.zone, b.tile):
        matter.append("place: zone %d %d,%d -> zone %d %d,%d" % ((a.zone,) + tuple(a.tile) + (b.zone,) + tuple(b.tile)))
    if a.badge_bits != b.badge_bits:
        matter.append("badges: 0x%02x -> 0x%02x" % (a.badge_bits, b.badge_bits))
    sa, sb = [(p[0], p[1]) for p in a.party], [(p[0], p[1]) for p in b.party]
    if sa != sb:
        matter.append("party (species,level): %s -> %s" % (sa, sb))
    elif [p[2:5] for p in a.party] != [p[2:5] for p in b.party]:
        minor.append("party HP/item: %s -> %s" % ([p[2:5] for p in a.party], [p[2:5] for p in b.party]))
    if a.money != b.money:
        minor.append("money: %d -> %d" % (a.money, b.money))
    for pocket in b.bag:
        d = []
        for item in sorted(set(a.bag.get(pocket, {})) | set(b.bag[pocket])):
            x, y = a.bag.get(pocket, {}).get(item, 0), b.bag[pocket].get(item, 0)
            if x != y:
                d.append("%d x%d->x%d" % (item, x, y))
        if d:
            (minor if pocket in MINOR_POCKETS else matter).append("bag %s: %s" % (pocket, cut(d)))
    wk = ["%s %s->%s" % (nm(k), a.works.get(k, 0), b.works.get(k, 0)) for k in sorted(set(a.works) | set(b.works))
          if a.works.get(k, 0) != b.works.get(k, 0) and k not in LOCAL_WORKS and not COUNTER.search(names.get(k, ""))]
    if wk:
        matter.append("works (%d): %s" % (len(wk), cut(wk)))
    on, off = sorted(b.flags - a.flags - skip), sorted(a.flags - b.flags - skip)
    if on or off:
        matter.append("flags: +%d (B has, A not): %s | -%d (A has, B not): %s" % (len(on), cut([nm(f) for f in on]) or "-", len(off), cut([nm(f) for f in off]) or "-"))
    return matter, minor


def seamcheck(game, an, bn, out=print):
    """the stitch check: 0 when nothing that matters differs"""
    matter, minor = split_diff(game, route_state.load(game, an), route_state.load(game, bn))
    out("seamcheck %s: A_END %s -> B_START %s" % (game, an, bn))
    for l in matter:
        out("  MATTERS " + l)
    for l in minor:
        out("  minor   " + l)
    out("stitch: %s" % ("OK (no story, place, badge, party or key-item difference)" if not matter else
                        "DIFFERS in %d fact(s) that matter: segment A must reach them, or B's start must be moved" % len(matter)))
    return 1 if matter else 0


def seam(game, argv, root, saves, work, store, runner=None):
    import argparse
    import tempfile
    import route_add
    ap = argparse.ArgumentParser(prog="route.py %s seam" % game, description=__doc__.split("\n\n")[0])
    ap.add_argument("start", help="the real save the seam starts from")
    ap.add_argument("--like", metavar="TARGET", help="a later real save: the seam makes its story state")
    ap.add_argument("--spec", metavar="FILE", help="the target's state listed by hand (the module doc's format)")
    ap.add_argument("--name", required=True, help="the new save's name (never overwrites)")
    ap.add_argument("--desc", default="", help="the README line's text")
    ap.add_argument("--dry", action="store_true", help="print the leg, run nothing")
    a = ap.parse_args(argv)
    if bool(a.like) == bool(a.spec):
        ap.error("give --like TARGET or --spec FILE")
    notes, target = [], None
    start = route_state.load(game, a.start)
    if a.like:
        target = route_state.load(game, a.like)
        sp, notes = spec_from_diff(game, start, target)
    else:
        try:
            sp = parse_spec(Path(a.spec).read_text())
        except (OSError, ValueError) as e:
            print("route seam: %s" % e)
            return 2
    if sp["place"] is None and target is None:
        print("route seam: --spec needs a place: line (the seam's warp)")
        return 2
    toks = tokens(game, sp)
    leg = "seam-" + a.name
    end = "zone %d %d,%d" % sp["place"][:3] if sp["place"] else "?"
    print("seam %s: %s -> %s (%s)" % (game, a.start, a.name, "like " + a.like if a.like else "spec " + a.spec))
    print("tokens: " + (toks if len(toks) < 400 else toks[:400] + " ... (%d tokens)" % len(toks.split())))
    for n in notes:
        print("cannot copy: " + n)
    if a.dry:
        return 0
    tmp = Path(tempfile.mkdtemp(prefix="seam-", dir=str(work)))
    os.environ["BWPORT_ROUTES_DIR"] = str(tmp)
    spec = dict(name=leg, start=a.start, tokens=toks, end=end, save=a.name, flags="")
    ctx = dict(root=root, saves=saves, work=work, store=store)
    ok, lines = route_add.add_leg(game, spec, comment_lines(game, sp, a.like or a.spec),
                                  a.desc or "seam from %s, like %s (cheat tokens: tools/route_seam.py)" % (a.start, a.like or a.spec),
                                  False, ctx, runner=runner)
    print("\n".join(lines))
    if not ok:
        return 1
    if target is not None:
        print("remaining difference NEW -> TARGET %s:" % a.like)
        seamcheck(game, a.name, a.like)
    return 0


def main(game, argv, root, saves, work, store):
    if argv[0] == "seamcheck":
        if len(argv) != 3:
            print("usage: route.py GAME seamcheck A_END_SAVE B_START_SAVE")
            return 2
        try:
            return seamcheck(game, argv[1], argv[2])
        except (OSError, ValueError) as e:
            print("route seamcheck: %s" % e)
            return 1
    return seam(game, argv[1:], root, saves, work, store)


if __name__ == "__main__":
    sys.exit("run it as: tools/route.py GAME seam ... | seamcheck A B")
