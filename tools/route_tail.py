#!/usr/bin/env python3
"""Where a route chain ends, and the pilot's token syntax, for route writers (numbers and tokens only):

    python3 tools/route.py GAME tail [N]    # the last N legs (5) of tools/routes/GAME.txt: name, start save, end zone + tile, the save it
                                            # makes; then `state` of the chain's end save (badges, money, party, bag) and its named
                                            # story values (tools/story.py's `state`), and the command for the next story step
    python3 tools/route.py GAME tokens      # a cheat sheet of the common pilot tokens, read from the header of port/src/route_test.c
                                            # (the token parser's own documentation) plus G:zone (route.py expand_zones)
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

# the tokens of the cheat sheet, as the header of route_test.c starts their line (its first sentence is printed)
CHEAT = ("X,Z", "G:X,Z", "G:warp:N", "G:npc:N", "G:trig:N", "G:bg:N", "G:item:N", "Wf[:N]", "Ws:FLAG", "Pa Pb", "Py Pn", "To:N", "S",
         "E:on E:off")
GZONE = "G:zone:N or G:zone:A-N  the hops of the atlas path (warps, matrix edges, scripted doors) from the zone the player is in (or A) to N"


def header_tokens(text):
    """{token field: its description} of the BWPORT_PILOT block of route_test.c's header: a token line is `//`, 25 spaces, the token,
    two or more spaces and the text (a continuation line is indented deeper)"""
    out, last = {}, None
    for line in text.splitlines():
        if not line.startswith("//"):
            break   # the header ends at the first line that is not a comment
        m = re.match(r"// {25}(\S.*?) {2,}(\S.*)$", line)
        if m:
            last = m[1]
            out.setdefault(last, m[2])
        elif last and re.match(r"// {26,}\S", line):
            out[last] += " " + line[2:].strip()
        else:
            last = None
    return out


def first_sentence(s, n=100):
    s = re.split(r"(?<=\.) |; ", s)[0]
    return s if len(s) <= n else s[:n - 3].rsplit(" ", 1)[0] + "..."


def tokens(root):
    """the cheat sheet lines"""
    toks = header_tokens((Path(root) / "port/src/route_test.c").read_text())
    out = ["pilot tokens (port/src/route_test.c's header; full list: grep -n '^//  ' there; legs: tools/routes/GAME.txt, `name | start | tokens | end | save`):"]
    out.append("  " + GZONE[:140])
    for k in CHEAT:
        if k in toks:
            out.append("  %-10s %s" % (k, first_sentence(toks[k])))
    return out


def tail(game, n=5):
    """the last n legs and the end save's state"""
    import route
    import route_state
    import story
    legs = route.read_legs(game)
    out = ["%s chain: %d legs (tools/routes/%s.txt); the last %d:" % (game, len(legs), game, min(n, len(legs)))]
    for l in legs[-n:]:
        out.append("  %-14s from %-14s end %-18s save %s%s" % (l["name"], l["start"], l["end"], l["save"],
                                                          " [%s]" % " ".join(l["flags"]) if l["flags"] else ""))
    end = next((l for l in reversed(legs) if l["save"] != "-"), None)
    if end is None:
        return out + ["no leg makes a save"]
    name = end["save"]
    try:
        out += ["", "end save %s (leg %s):" % (name, end["name"])]
        out += route_state.state_lines(game, name, route_state.load(game, name))
        st = story.load_state(game, name)
        story.load_names4(game)
        vals = ["%s=%d" % (story.NAMES4.get(k, "0x%x" % k).replace("VAR_", ""), v) for k, v in sorted(st.works.items())
                if v and not re.match(r"VAR_(TEMP|OBJ)", story.NAMES4.get(k, ""))]
        out.append("story values (nonzero works, temp and object vars left out): " + " ".join(vals[:40])
                   + (" +%d" % (len(vals) - 40) if len(vals) > 40 else ""))
        out.append("next story step: python3 tools/story.py %s next %s" % (game, name))
    except (OSError, ValueError) as e:
        out.append("no state: %s" % e)
    return out


def main(game, argv, root):
    if argv[0] == "tokens":
        print("\n".join(tokens(root)))
        return 0
    n = int(argv[1]) if len(argv) > 1 else 5
    print("\n".join(tail(game, n)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1], sys.argv[2:], Path(__file__).resolve().parents[1]))
