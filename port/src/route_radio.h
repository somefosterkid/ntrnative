// The F:radio:flute token of the route pilot (rd2, 2026-11-30): the Pokegear's Poke Flute radio channel tuned the way the player does it,
// HeartGold / SoulSilver only. Test-only; included by port/src/route_test.c after route_teach4.h (FieldMoveStep calls RadioStep).
//
//   F:radio:flute   X (the field menu), the POKEGEAR entry (gearKey: the game's own move table), A; the Pokegear (pokegear_main.c's
//                   hook PortRoute4_Gear): the cursor on the app buttons goes to the radio button and A takes it (the Pokegear opens
//                   on the last app used; the radio card must be registered); the radio app (pokegear_radio.c's hook PortRoute4_Radio):
//                   the D-pad takes the tuning cursor to the Poke Flute channel (the Expansion Card's extra spot on the dial, 128,48)
//                   until the game's own Radio_GetTunedStationID says station 4 with a clear signal, then the station plays
//                   (SndRadio_GetSeqNo != 0); B, B leave the radio and the Pokegear, B closes the field menu; done when the field
//                   has been free 30 frames. The radio keeps playing (the Snorlax script asks RadioMusicIsPlaying 5): stay on the
//                   map you tuned in (a map change restarts the field music over it) and talk to him next.
//
// Ends the leg, "stuck: F:radio: ...", when: the game is not HG / SS; the field menu has no Pokegear; the Pokegear does not open or
// has no radio button (card not registered); the dial has no Poke Flute channel (it exists only in Kanto, with the Power Plant
// restored and the Expansion Card: the published selection says which dial the game shows); the station does not play.
// The logs: "pilot: F:radio:flute: <phase> at V-blank N" at each phase.

static int RadioStep(const PortRouteState *st, const char *tok, int age) {
    static int sPhase, sWait, sTries, sFree, sMoves, sLastBtn;
    static unsigned sDir;
    static const char *sFor;
    unsigned now = OS_GetVBlankCount();
    PortRouteMenu m;
    const PortRouteGear *g = &gPortRouteGear;
    int menuInput = TeachFresh(gPortRouteMenu.vblank, now) && gPortRouteMenu.input;
    int gearLive = TeachFresh(g->vblank, now);
    int radioLive = gearLive && TeachFresh(g->radioVblank, now);
    unsigned keys = 0;
    int dx, dy;

    if (tok != sFor || age == 1) {
        sFor = tok;
        sPhase = sWait = sTries = sFree = sMoves = 0;
        sLastBtn = -2;
        sMenuSlot = -1;
        sMenuBlocked = 0;
        sDir = 0;
        gPortRouteGear.vblank = 0;
        gPortRouteGear.radioVblank = 0;
    }
    sWait++;
    if (strncmp(tok, "F:radio:flute", 13) != 0) {
        End(st, "stuck: F:radio: only F:radio:flute exists");
    }
    if (sWait % 120 == 0) {
        fprintf(stderr, "pilot: F:radio:flute: phase %d wait %d: menu %d gear %d app %d zone %d btn %d radio %d cursor %d,%d station %d signal %d active %d sel %d seq %d\n",
                sPhase, sWait, menuInput, gearLive, g->app, g->inZone, g->button, radioLive, g->cx, g->cy, g->station, g->signal, g->active,
                g->selection, g->seq);
    }
    switch (sPhase) {
    case 0:   // the checks, the field free for 8 frames, then X
        if (strcmp(st->game, "HG") != 0 && strcmp(st->game, "SS") != 0) {
            End(st, "stuck: F:radio: written for HeartGold and SoulSilver only");
        }
        if (st->event) {
            sWait = 0;
            PressEvent(st);
            return 0;
        }
        SetKeys(sWait >= 8 ? 0x400u : 0);
        if (sWait >= 8) {
            fprintf(stderr, "pilot: F:radio:flute: X at V-blank %u\n", now);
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
                End(st, "stuck: F:radio: the field menu does not open");
            }
            sPhase = 0;
            sWait = 0;
        }
        return 0;
    case 2:   // to the Pokegear entry, then A
        if (!menuInput) {
            SetKeys(0);
            if (sWait > 300) {
                End(st, "stuck: F:radio: the field menu stopped taking input");
            }
            return 0;
        }
        if (gPortRouteMenu.gearSlot < 0) {
            End(st, "stuck: F:radio: the field menu has no Pokegear entry (the player has none yet)");
        }
        if (sWait % 6 == 1 && sWait > 6 && gPortRouteMenu.slot == gPortRouteMenu.gearSlot) {
            fprintf(stderr, "pilot: F:radio:flute: A on the Pokegear entry (slot %d) at V-blank %u\n", gPortRouteMenu.slot, now);
            SetKeys(1);
            sPhase = 3;
            sWait = 0;
            return 0;
        }
        if (sWait % 6 == 1) {
            m = gPortRouteMenu;
            m.saveSlot = m.gearSlot;
            m.key = m.gearKey;
            sDir = MenuDir(&m, sDir);
        }
        SetKeys(FlyPulse(sWait) ? sDir : 0);
        return 0;
    case 3:   // A held a second frame, then the Pokegear runs
        SetKeys(sWait == 1 ? 1u : 0);
        if (gearLive) {
            fprintf(stderr, "pilot: F:radio:flute: the Pokegear at V-blank %u (app %d, zone %d, button %d)\n", now, g->app, g->inZone, g->button);
            sPhase = 4;
            sWait = 0;
            sMoves = 0;
        } else if (sWait > 60 && menuInput) {
            if (++sTries > 3) {
                End(st, "stuck: F:radio: the field menu takes no A on the Pokegear entry");
            }
            sPhase = 2;
            sWait = 0;
        } else if (sWait > 600) {
            End(st, "stuck: F:radio: the Pokegear does not open");
        }
        return 0;
    case 4:   // the radio button (cursor on the app buttons: left / right to it, A), then the radio takes input
        if (radioLive && !g->inZone) {
            fprintf(stderr, "pilot: F:radio:flute: the radio at V-blank %u (cursor %d,%d, dial %d, station %d)\n", now, g->cx, g->cy, g->selection, g->station);
            sPhase = 5;
            sWait = 0;
            SetKeys(0);
            return 0;
        }
        if (!gearLive) {
            SetKeys(0);
            if (sWait > 600) {
                End(st, "stuck: F:radio: the Pokegear closed before the radio");
            }
            return 0;
        }
        if (sWait % 12 == 1 && sWait > 12 && g->inZone) {   // one key pulse per 12 frames, once the Pokegear has settled
            if (g->button == 1) {
                keys = 1;   // A on the radio button (from the radio app it only hands the cursor to the dial)
            } else if (g->button >= 0 && g->button < 4) {
                if (g->button == sLastBtn && ++sMoves > 3) {
                    End(st, "stuck: F:radio: the Pokegear has no radio button to move to (the radio card is not registered?)");
                }
                keys = g->button < 1 ? 0x10u : 0x20u;
                sLastBtn = g->button;
            } else if (g->button == 4) {
                keys = 0x20u;
            }
        } else if (sWait % 12 == 1 && sWait > 12 && !g->inZone && g->app != 1 && !radioLive) {
            keys = 2;   // another app's page with the cursor in it: B to the app buttons
        }
        SetKeys(sWait % 12 == 1 ? keys : 0);
        if (sWait > 1800) {
            End(st, "stuck: F:radio: the radio app does not open");
        }
        return 0;
    case 5:   // the D-pad takes the cursor to the Poke Flute spot of the dial (128,48), then it plays
        if (!radioLive) {
            SetKeys(0);
            if (sWait > 300) {
                End(st, "stuck: F:radio: the radio app stopped taking input");
            }
            return 0;
        }
        if (g->selection != 2) {
            fprintf(stderr, "pilot: F:radio:flute: dial %d\n", g->selection);
            End(st, "stuck: F:radio: this dial has no Poke Flute channel (Kanto only, with the Power Plant restored and the Expansion Card)");
        }
        if (g->station == 4 && g->signal == 2) {
            SetKeys(0);
            if (g->active && g->seq != 0) {
                fprintf(stderr, "pilot: F:radio:flute: the Poke Flute plays (sequence %d) at V-blank %u, cursor %d,%d\n", g->seq, now, g->cx, g->cy);
                sPhase = 6;
                sWait = 0;
                sFree = 0;
            } else if (sWait > 600) {
                End(st, "stuck: F:radio: the Poke Flute channel is tuned but plays nothing");
            }
            return 0;
        }
        dx = 128 - g->cx;
        dy = 48 - g->cy;
        keys |= dx > 1 ? 0x10u : dx < -1 ? 0x20u : 0;
        keys |= dy > 1 ? 0x80u : dy < -1 ? 0x40u : 0;
        SetKeys(keys);
        if (sWait > 600) {
            End(st, "stuck: F:radio: the cursor does not reach the Poke Flute channel");
        }
        return 0;
    case 6:   // B (to the app buttons), B (leave the Pokegear), B (the field menu), the field free 30 frames
        if (gearLive || menuInput) {
            sFree = 0;
            SetKeys(sWait % 12 == 1 ? 2u : 0);
        } else if (!st->event) {
            SetKeys(0);
            sFree++;
        } else {
            SetKeys(0);
            sFree = 0;
        }
        if (sFree >= 30) {
            fprintf(stderr, "pilot: F:radio:flute done at V-blank %u (last sequence %d)\n", now, g->seq);
            return 1;
        }
        if (sWait > 1200) {
            End(st, "stuck: F:radio: the Pokegear or the field menu does not close");
        }
        return 0;
    }
    return 0;
}
