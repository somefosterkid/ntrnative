// F:teach on HeartGold / SoulSilver (fly2, 2026-11-29): the Gen 4 side of route_teach.h's TeachStep (it calls this one for "HG" / "SS"),
// the same way: a TM or HM taught from the Bag through the game's own menus. Test-only; included by route_test.c after route_teach.h.
//
//   F:teach:ITEM:SLOT[:FORGET]     ITEM an item id (421 = HM02 Fly), SLOT the party slot 0-5 (HeartGold and SoulSilver: a slot, not
//                                  Black and White species: the party's species can repeat and the order is the player's)
//                X, the BAG entry (bagKey: the game's own move table), A; the Bag (bag_app_main.c's hook PortRoute4_Bag): R to the
//                TMs and HMs pocket, the cursor to ITEM (the page arrows when it is not on the first page), A, Use, A; the party list
//                (the F:fly hook): the cursor to SLOT, A; A through the messages until the Bag takes keys again; B out of the Bag and
//                the field menu; done when the field has been free 30 frames and the slot's moves hold a move it did not know.
//                FORGET (a move id) is for a Pokemon that knows 4 moves; not done yet (the summary screen has no hook): "stuck".
//
// Ends the leg, "stuck: F:teach: ...", when: SLOT is no party member; it knows 4 moves; the pocket has no ITEM; the list does not
// teach it (it cannot learn the move: the game says so and shows the list again); a menu does not open.
// The logs: "pilot: F:teach:ITEM: <phase> at V-blank N" at each phase.

static int Teach4Step(const PortRouteState *st, const char *tok, int age) {
    static int sPhase, sWait, sTries, sItem, sSlot, sForget, sFree, sSaw, sStable, sLastIdx, sLastScroll, sOld[4];
    static unsigned sDir;
    static const char *sFor;
    unsigned now = OS_GetVBlankCount();
    PortRouteMenu m;
    const PortRouteBag *bag = &gPortRouteBag;
    int menuInput = TeachFresh(gPortRouteMenu.vblank, now) && gPortRouteMenu.input;
    int bagLive = TeachFresh(bag->vblank, now) && bag->alive;
    int listReady = TeachFresh(gPortRoutePList.vblank, now) && gPortRoutePList.state == 2;
    char name[40];
    int i;

    if (tok != sFor || age == 1) {
        const char *p = tok + 8;

        sFor = tok;
        sPhase = sWait = sTries = sFree = sSaw = sStable = 0;
        sLastIdx = sLastScroll = -2;
        sItem = atoi(p);
        p = strchr(p, ':');
        sSlot = p != NULL ? atoi(p + 1) : -1;
        p = p != NULL ? strchr(p + 1, ':') : NULL;
        sForget = p != NULL ? atoi(p + 1) : 0;
        sMenuSlot = -1;
        sMenuBlocked = 0;
        sDir = 0;
        gPortRouteBag.vblank = 0;
        gPortRouteBag.alive = 0;
        gPortRoutePList.vblank = 0;
    }
    snprintf(name, sizeof name, "F:teach:%d", sItem);
    sWait++;
    if (bagLive && bag->index == sLastIdx && bag->scroll == sLastScroll && bag->phase != 0) {   // the cursor rests: a key is read
        sStable++;
    } else {
        sStable = 0;
    }
    if (sWait % 120 == 0) {   // a phase that waits: the hooks' state
        fprintf(stderr, "pilot: %s: phase %d wait %d: state %d menu %d bag %d/%d pocket %d cell %d scroll %d idx %d menu %d/%d list %d st %d cur %d stable %d\n",
                name, sPhase, sWait, bag->result, menuInput, bagLive, bag->phase, bag->pocket, bag->cell, bag->scroll, bag->index, bag->menuLive, bag->menuCursor,
                listReady, gPortRoutePList.state, gPortRoutePList.cursorPos, sStable);
    }
    sLastIdx = bag->index;
    sLastScroll = bag->scroll;
    switch (sPhase) {
    case 0:   // the checks, the field free for 8 frames, then X
        if (sItem <= 0 || sSlot < 0 || sSlot > 5 || gPortRouteParty[sSlot][0] == 0) {
            End(st, "stuck: F:teach: want F:teach:ITEM:SLOT[:FORGET] (numbers: item, party slot 0-5 holding a Pokemon, move)");
        }
        if (gPortRouteParty[sSlot][4] != 0) {
            End(st, "stuck: F:teach: it knows 4 moves: forgetting one is not done for HeartGold / SoulSilver yet");
        }
        if (st->event) {
            sWait = 0;
            PressEvent(st);
            return 0;
        }
        SetKeys(sWait >= 8 ? 0x400u : 0);
        if (sWait >= 8) {
            for (i = 0; i < 4; i++) {
                sOld[i] = gPortRouteParty[sSlot][1 + i];
            }
            fprintf(stderr, "pilot: %s: X at V-blank %u, slot %d (species %d), forget %d\n", name, now, sSlot, gPortRouteParty[sSlot][0], sForget);
            sPhase = 1;
            sWait = 0;
        }
        return 0;
    case 1:   // X held a second frame, then the menu takes input
        SetKeys(sWait == 1 ? 0x400u : 0);
        if (menuInput) {
            sPhase = 2;
            sWait = 0;
            sMenuSlot = -1;
            sMenuBlocked = 0;
            sDir = 0;
        } else if (sWait > 300) {
            if (++sTries > 3) {
                End(st, "stuck: F:teach: the field menu does not open");
            }
            sPhase = 0;
            sWait = 0;
        }
        return 0;
    case 2:   // to the Bag entry, then A
        if (!menuInput) {
            SetKeys(0);
            if (sWait > 300) {
                End(st, "stuck: F:teach: the field menu stopped taking input");
            }
            return 0;
        }
        if (gPortRouteMenu.bagSlot < 0) {
            End(st, "stuck: F:teach: the field menu has no Bag entry");
        }
        if (sWait % 6 == 1 && sWait > 6 && gPortRouteMenu.slot == gPortRouteMenu.bagSlot) {
            fprintf(stderr, "pilot: %s: A on the Bag entry (slot %d) at V-blank %u\n", name, gPortRouteMenu.slot, now);
            SetKeys(1);
            sPhase = 3;
            sWait = 0;
            return 0;
        }
        if (sWait % 6 == 1) {
            m = gPortRouteMenu;
            m.saveSlot = m.bagSlot;
            m.key = m.bagKey;
            sDir = MenuDir(&m, sDir);
        }
        SetKeys(FlyPulse(sWait) ? sDir : 0);
        return 0;
    case 3:   // A held a second frame, then the Bag's list takes keys
        SetKeys(sWait == 1 ? 1u : 0);
        if (bagLive && bag->phase == 1) {
            fprintf(stderr, "pilot: %s: the Bag at V-blank %u (pocket %d, cell %d, %d items)\n", name, now, bag->pocket, bag->cell, bag->count);
            sPhase = 4;
            sWait = 0;
        } else if (sWait > 60 && menuInput) {
            if (++sTries > 3) {
                End(st, "stuck: F:teach: the field menu takes no A on the Bag entry");
            }
            sPhase = 2;
            sWait = 0;
        } else if (sWait > 600) {
            End(st, "stuck: F:teach: the Bag does not open");
        }
        return 0;
    case 4: {   // the TMs and HMs pocket (POCKET_TMHMS 3), the cursor to ITEM, A
        int t = -1, pages, cur, want, d;

        if (!bagLive || bag->phase != 1) {
            SetKeys(0);
            if (sWait > 300) {
                End(st, "stuck: F:teach: the Bag's list stopped taking keys");
            }
            return 0;
        }
        if (sWait > 3000) {
            End(st, "stuck: F:teach: the Bag's cursor does not reach the item");
        }
        if (bag->pocket != 3) {   // R: the next pocket
            SetKeys(sStable >= 3 && sWait % 12 >= 1 && sWait % 12 <= 2 ? 0x100u : 0);
            return 0;
        }
        for (i = 0; i < bag->count && i < 128; i++) {
            if (bag->items[i] == sItem) {
                t = i;
            }
        }
        if (t < 0) {
            End(st, "stuck: F:teach: the TMs and HMs pocket has no such item");
        }
        if (sWait % 6 != 1) {
            SetKeys(FlyPulse(sWait) ? sDir : 0);
            return 0;
        }
        sDir = 0;
        if (sStable < 3) {   // the last key's move is not over
            SetKeys(0);
            return 0;
        }
        pages = (bag->count + 5) / 6;
        cur = bag->scroll / 6;
        want = t / 6;
        if (bag->cell >= 0 && bag->index == t) {
            fprintf(stderr, "pilot: %s: A on the item (index %d) at V-blank %u\n", name, t, now);
            SetKeys(1);
            sPhase = 5;
            sWait = 0;
            return 0;
        }
        if (bag->cell < 0) {
            sDir = 0x80u;   // down from the pocket row to the first cells
        } else if (cur != want) {   // the page arrows: right from a right-hand cell, left from a left-hand one (the pages wrap)
            d = (want - cur + pages) % pages;
            sDir = d * 2 <= pages ? 0x10u : 0x20u;
        } else {
            int c = bag->cell, w = t % 6;

            sDir = c / 2 < w / 2 ? 0x80u : c / 2 > w / 2 ? 0x40u : c % 2 < w % 2 ? 0x10u : 0x20u;
        }
        SetKeys(FlyPulse(sWait) ? sDir : 0);
        return 0;
    }
    case 5:   // A held a second frame, then the item's menu: Use (its first entry), A
        if (sWait == 1) {
            SetKeys(0);
            return 0;
        }
        if (bagLive && bag->phase == 2) {
            if (bag->menuCursor != 0) {
                SetKeys(FlyPulse(sWait) ? 0x40u : 0);
            } else if (sWait % 6 == 1) {
                fprintf(stderr, "pilot: %s: A on Use at V-blank %u\n", name, now);
                SetKeys(1);
                sPhase = 6;
                sWait = 0;
                sSaw = 0;
            } else {
                SetKeys(0);
            }
            return 0;
        }
        SetKeys(0);
        if (sWait > 300) {
            End(st, "stuck: F:teach: the item's menu does not open");
        }
        return 0;
    case 6:   // the party list: the cursor to SLOT, A; then A through the messages until the Bag takes keys
        if (listReady) {
            sSaw = 1;
            sFree = 0;
            if (sWait % 6 == 1 && gPortRoutePList.cursorPos == sSlot) {
                if (++sTries > 8) {
                    End(st, "stuck: F:teach: the list does not teach it (it cannot learn the move?)");
                }
                fprintf(stderr, "pilot: %s: A on party slot %d at V-blank %u\n", name, sSlot, now);
                SetKeys(1);
                return 0;
            }
            if (sWait % 6 == 1) {
                memset(&m, 0, sizeof m);
                m.grid = 1;
                m.slot = gPortRoutePList.cursorPos;
                m.saveSlot = sSlot;
                sDir = MenuDir(&m, sDir);
            }
            SetKeys(FlyPulse(sWait) && gPortRoutePList.cursorPos != sSlot ? sDir : 0);
            return 0;
        }
        if (bagLive && bag->phase == 1 && sSaw) {
            fprintf(stderr, "pilot: %s: the Bag again at V-blank %u\n", name, now);
            sPhase = 9;
            sWait = 0;
            sFree = 0;
            return 0;
        }
        if (!bagLive && !menuInput && !st->event) {   // the field again without the Bag
            sFree++;
        } else {
            sFree = 0;
        }
        if (sSaw && sFree >= 30) {
            sPhase = 9;
            sWait = 0;
            return 0;
        }
        // a message (the Bag's TM texts and its yes/no, then the list's): A, one frame (a held A would answer a question that follows)
        SetKeys((bagLive || sSaw) && sWait > 20 && sWait % 8 == 1 ? 1u : 0);
        if (sWait > 3000) {
            End(st, "stuck: F:teach: the learning does not end");
        }
        return 0;
    case 9:   // B out of the Bag and the field menu, the field free 30 frames, the move in its slots
        if (bagLive || menuInput) {
            sFree = 0;
            SetKeys(FlyPulse(sWait) && sWait % 12 < 3 ? 2u : 0);
        } else if (!st->event) {
            SetKeys(0);
            sFree++;
        } else {
            SetKeys(0);
            sFree = 0;
        }
        if (sFree >= 30) {
            int gained = 0;

            for (i = 0; i < 4; i++) {
                int j, known = 0;

                for (j = 0; j < 4; j++) {
                    known |= gPortRouteParty[sSlot][1 + i] == sOld[j];
                }
                gained |= gPortRouteParty[sSlot][1 + i] != 0 && !known;
            }
            fprintf(stderr, "pilot: %s: slot %d moves %d %d %d %d (V-blank %u)\n", name, sSlot, gPortRouteParty[sSlot][1],
                    gPortRouteParty[sSlot][2], gPortRouteParty[sSlot][3], gPortRouteParty[sSlot][4], now);
            if (!gained) {
                End(st, "stuck: F:teach: the slot has no new move after the list");
            }
            fprintf(stderr, "pilot: %s done: slot %d learned a move\n", name, sSlot);
            return 1;
        }
        if (sWait > 1200) {
            End(st, "stuck: F:teach: the Bag or the field menu does not close");
        }
        return 0;
    }
    return 0;
}
