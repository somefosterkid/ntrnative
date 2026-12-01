#include "global.h"

#include "bg_window.h"
#include "error_handling.h"
#include "fx_util.h"
#include "sprite.h"
#include "unk_02005D10.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_arena_cpu.h"
#include "overlay_96_ov96_arena_work.h"
#include "overlay_96_ov96_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

// Asm-only on the DS (asm/overlay_96_021F0F04_021F1170.s); these bodies are for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E8228(PokeathlonCourseData *data, u32 index, u32 sub, u32 kind, u32 value);
void ov96_021F0F04(Ov96ArenaWork *work, u8 *rec);
void ov96_021F1CC0(PokeathlonCourseData *data);
void ov96_021F208C(s32 x, s32 y, VecFx32 *pos, s32 limit, VecFx32 *target);
u8 ov96_021F20C4(Ov96ArenaWork *work, u8 player, u8 x, u8 y);
void ov96_021F21EC(Ov96ArenaWork *work);
s32 ov96_021F218C(Ov96ArenaMon *a, Ov96ArenaMon *b);
u32 ov96_021F22FC(Ov96ArenaWork *work, Ov96ArenaMon *mon, s32 index, VecFx32 *out);
void ov96_021F234C(Ov96ArenaWork *work);
void ov96_021F2834(Ov96ArenaWork *work);
void ov96_021F2A00(Ov96ArenaWork *work);
u32 ov96_021F2A84(Ov96ArenaWork *work, s32 index);
s32 ov96_021F2F7C(void *spr, s32 x, s32 y);
s32 ov96_021F32C4(u32 v);
void ov96_021F2AA4(Ov96ArenaMon *mon);
void ov96_021F2B68(Ov96ArenaFx *fx, s16 from, s16 to, PokeathlonCourseData *data);
void ov96_021F2D98(Ov96ArenaFx *fx);
void ov96_021F2E2C(Ov96ArenaFx *fx, s32 idx);
void ov96_021F2E80(PokeathlonCourseData *data, Ov96ArenaFx *fx, void *obj, s32 idx, s32 kind);
void ov96_021F2FEC(Ov96ArenaWork *work, u8 *rec);
void ov96_021F295C(s32 stage, BgConfig *bg);
void ov96_021E658C(PokeathlonCourseData *data, s32 col, s32 flag);
void ov96_021EB06C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 participant, s32 mon);
void ov96_021F4364(Ov96Hud *hud, s32 seq);
void ov96_021F4390(Ov96Hud *hud, s32 row, u32 seq);
void ov96_021F45F4(Ov96Hud *hud, s32 sync, u8 *flags);
void ov96_021F4688(Ov96Hud *hud, u32 a, s32 b);
void ov96_021EB01C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 flag);
extern VecFx32 ov96_0221BC64;
extern const u16 ov96_0221BC8C[8];
extern const f32 ov96_0221BC9C[6];
extern const s32 ov96_0221BCB4[6];

void ov96_021F1CC0(PokeathlonCourseData *data) {
    Ov96ArenaWork *work = PokeathlonCourse_GetHeapAllocPtr4(data);
    Ov96ArenaMon *m;
    Ov96ArenaMon *o;
    s32 j;
    s32 i;
    BOOL free;
    VecFx32 diff;
    VecFx32 dir;
    VecFx32 cur;
    VecFx32 forward;
    VecFx32 angleA;
    VecFx32 cross;
    VecFx32 zero;
    f32 scale;
    f32 distF;
    f32 step;
    s32 dist;
    u32 angle;

    for (i = 0; i < 12; i++) {
        m = &work->mon[i / 3][i % 3];
        if (m->unk_46 != 0) {
            m->unk_47 = m->unk_47 - 1;
            if (m->unk_47 <= 0) {
                m->unk_46 = 0;
            }
        }
        if (m->state != 0) {
            if (ov96_021F2F7C(m->spr, m->pos.x, m->pos.y) != 0) {
                m->state = 0;
                m->unk_45 = 0;
                m->unk_44 = 0;
                ov96_021E8228(data, i / 3, i % 3, 5, 1);
                ov96_021E8228(data, i / 3, i % 3, 1, 1);
                if (work->unk_7E0[i] != 0) {
                    ov96_021E8228(data, i / 3, i % 3, 8, 1);
                }
                work->unk_7E0[i] = 0;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        m = &work->mon[i / 3][i % 3];
        if (m->state == 2) {
            free = TRUE;
            for (j = 0; j < 12; j++) {
                if (i == j) {
                    continue;
                }
                o = &work->mon[j / 3][j % 3];
                if (o->state != 0) {
                    if (ov96_021F218C(m, o) != 0) {
                        free = FALSE;
                        break;
                    }
                }
            }
            if (free) {
                m->state = 1;
            }
        }
    }
    forward = ov96_0221BC64;
    for (j = 0; j < 12; j++) {
        m = &work->mon[j / 3][j % 3];
        if (m->state == 0) {
            continue;
        }
        m->unk_41 = 0;
        m->unk_34.x = 0;
        m->unk_34.y = 0;
        m->unk_34.z = 0;
        cur = m->pos;
        VEC_Subtract(&m->unk_1C, &cur, &diff);
        dist = VEC_Mag(&diff);
        if (dist <= 0) {
            ov96_021F2AA4(m);
            continue;
        }
        VEC_Normalize(&diff, &dir);
        if (m->unk_44 != 0) {
            scale = 0.5f;
        } else {
            scale = (f32)((double)(f32)(u8)m->unk_89 / 10.0);
        }
        distF = (f32)dist;
        step = 4096.0f * scale;
        if (distF <= step) {
            cur = m->unk_1C;
        } else {
            VecFx32 zero50 = { 0, 0, 0 };
            VEC_MultAdd((fx32)(4096.0f * scale), &dir, &zero50, &diff);
            VEC_Add(&diff, &cur, &cur);
        }
        if (dist != 0) {
            angleA = forward;
            cross.x = dir.y;
            cross.z = dir.x;
            cross.y = 0;
            angle = VEC_AngleBetween(&angleA, &cross);
            if (angle <= 0x2000 || angle >= 0xE000) {
                m->unk_40 = 4;
            } else if (angle > 0x2000 && angle < 0x6000) {
                m->unk_40 = 2;
            } else if (angle >= 0x6000 && angle <= 0xA000) {
                m->unk_40 = 3;
            } else {
                m->unk_40 = 1;
            }
        }
        if (m->state == 1) {
            if (ov96_021F22FC(work, m, j, &diff) == 0) {
                zero.x = 0;
                zero.y = 0;
                zero.z = 0;
                if (m->unk_44 != 0) {
                    continue;
                }
                m->unk_41 = 1;
                scale = (f32)((double)(f32)m->unk_8A / 10.0);
                VEC_MultAdd((fx32)(4096.0f * (scale + (f32)m->unk_46)), &dir, &zero, &m->unk_34);
                if (m->unk_8E != 0) {
                    m->unk_8E--;
                } else {
                    GF_AssertFail();
                }
            } else {
                ov96_021F2AA4(m);
                m->pos = cur;
            }
        } else {
            m->unk_8E = 0;
            m->pos = cur;
        }
    }
    ov96_021F234C(work);
}

void ov96_021F1170(PokeathlonCourseData *data) {
    Ov96ArenaWork *work;
    u8 *copy;
    PokeathlonTouchRecord *rec1;
    PokeathlonTouchRecord *rec;
    Ov96ArenaMon *mon;
    s32 i;
    s32 n;
    s32 cnt;
    s32 lim;
    s32 r;

    copy = PokeathlonCourse_GetDataCopyArea(data);
    work = PokeathlonCourse_GetHeapAllocPtr4(data);
    if (ov96_021E5F24(data) != 0) {
        return;
    }
    rec1 = ov96_021E8A20(copy + 0x28);
    if (work->unk_7EC == 1) {
        cnt = 0;
        n = PokeathlonCourse_GetParticipantCount(data);
        for (i = 0; i < n; i++) {
            rec = ov96_021E8A20(copy + 0x50 + i * 0x28);
            if (rec->unk_08 != 0) {
                cnt++;
            }
        }
        if (cnt == n) {
            work->unk_726 = 0;
            work->unk_74A = 0;
            work->unk_7EC = 0;
        }
    } else if (work->unk_728 != 0) {
        work->unk_728--;
        if (work->unk_728 == 0) {
            work->unk_7EC = 1;
        } else if (work->unk_728 == 0x3C) {
            work->unk_72A = 1;
            work->unk_727++;
        }
    } else if (work->unk_74A != 0) {
        work->unk_726 = 0x2C;
        if (work->unk_749 == 0) {
            if (work->unk_74D == 0) {
                if (work->unk_74F >= work->unk_74E) {
                    ov96_021F2A00(work);
                    work->unk_728 = 0x5A;
                } else {
                    work->unk_74B = work->unk_750[work->unk_74F];
                    work->unk_74C = ov96_021F32C4(work->unk_75C[work->unk_74F]);
                    r = (u8)(work->unk_74B / 3);
                    work->unk_6E0[r] += work->unk_75C[work->unk_74F];
                    work->unk_74F++;
                    work->unk_74D = 6;
                    ov96_021E8228(data, r, work->unk_74B % 3, 3, 1);
                }
            } else {
                work->unk_74D--;
            }
        } else {
            work->unk_749--;
        }
    } else {
        if (work->unk_727 < 1) {
            lim = 8;
        } else if (work->unk_727 < 3) {
            lim = 6;
        } else {
            lim = 4;
        }
        work->unk_725++;
        if (work->unk_725 >= lim) {
            work->unk_725 = 0;
            work->unk_726++;
            if (work->unk_726 >= 0x2B) {
                work->unk_72B = 1;
                work->unk_748 = 1;
                work->unk_74A = 1;
                work->unk_749 = 0x14;
                for (i = 0; i < 4; i++) {
                    work->unk_720[i] = 12;
                }
                for (i = 0; i < 12; i++) {
                    mon = &work->mon[i / 3][i % 3];
                    mon->unk_1C = mon->pos;
                    mon->unk_34.x = 0;
                    mon->unk_34.y = 0;
                    mon->unk_8E = mon->unk_8C;
                    mon->unk_44 = 0;
                    mon->unk_45 = 0;
                    mon->unk_46 = 0;
                    mon->unk_47 = 0;
                }
            }
        }
    }
    if (work->unk_727 >= 6) {
        work->unk_729 = 1;
    } else {
        work->unk_729 = 0;
    }
    MI_CpuCopy8(ov96_021E8A20(copy), ov96_021E8A20(copy + 0x50), 0x24);
    if (work->unk_74A == 0) {
        for (i = 0; i < 4; i++) {
            Ov96ArenaTouch *t = &work->touch[i];

            rec = ov96_021E8A20(copy + 0x50 + i * 0x28);
            if (rec->touching != 0) {
                if (t->held != 0 && t->drag != 0) {
                    t->held = 0;
                } else if (t->held == 0 && t->drag == 0) {
                    t->held = 1;
                    t->drag = 1;
                }
            } else {
                t->held = 0;
                t->drag = 0;
            }
            if (t->held != 0) {
                if (ov96_021F2A84(work, i) == 0) {
                    r = ov96_021F20C4(work, i, rec->touchX, rec->touchY);
                    if (r != 12) {
                        mon = &work->mon[i][r % 3];
                        mon->unk_46 = 2;
                        work->unk_720[i] = r;
                        mon->unk_47 = 3;
                    }
                }
            } else if (t->drag != 0) {
                if (work->unk_720[i] != 12) {
                    mon = &work->mon[i][(u8)(work->unk_720[i] % 3)];
                    ov96_021F208C(rec->touchX, rec->touchY, &mon->pos, 0, &mon->unk_1C);
                    if (ov96_021F2F7C(mon->spr, mon->unk_1C.x, mon->unk_1C.y) != 0) {
                        work->unk_7E0[work->unk_720[i]] = 1;
                    } else {
                        work->unk_7E0[work->unk_720[i]] = 0;
                    }
                }
            } else if (work->unk_720[i] != 12) {
                work->unk_720[i] = 12;
            }
        }
        r = ov96_021F342C(work->cpu, (u8)work->unk_732);
        if (r != 12) {
            n = (u8)(r / 3);
            if (n >= PokeathlonCourse_GetParticipantCount(data)) {
                mon = &work->mon[n][r % 3];
                mon->unk_46 = 2;
                mon->unk_47 = 3;
            } else {
                GF_AssertFail();
            }
        }
    }
    ov96_021F1CC0(data);
    ov96_021F21EC(work);
    ov96_021F2834(work);
    ov96_021F0F04(work, (u8 *)rec1);
}

void ov96_021F1614(PokeathlonCourseData *data) {
    Ov96ArenaWork *work;
    PokeathlonTally *t;
    Ov96ArenaMon *mon;
    Ov96SpriteSetElem *obj;
    Sprite *sprite;
    Sprite *sprite2;
    u8 player;
    u8 sync;
    u8 stage;
    u8 playSE;
    u8 seq;
    u8 arg58;
    u8 arg54;
    u8 count;
    u8 oldPage;
    u8 mode;
    u8 blink;
    u8 level;
    u8 kind;
    u8 unk78;
    u32 w;
    s32 hilite;
    s32 page;
    s32 i;
    s32 row;
    s32 col;
    s32 x;
    s32 y;
    s32 extra;
    s32 outX;
    s32 outY;
    s32 posX;
    s32 posY;
    u8 flags[12];
    VecFx32 scale;
    VecFx32 one;
    VecFx32 pos;
    BgConfig *bg;

    work = PokeathlonCourse_GetHeapAllocPtr4(data);
    t = ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0xF0);
    player = ov96_021E5F24(data);
    w = t->u32s[7];
    hilite = (w >> 28) & 0xF;
    page = (w >> 24) & 0xF;
    stage = t->u32s[6] >> 24;
    w = t->u32s[8];
    playSE = (w >> 13) & 1;
    sync = (w >> 14) & 1;
    seq = (w >> 15) & 7;
    arg58 = (w >> 26) & 3;
    arg54 = w >> 18;
    count = (u8)((w >> 28) & 0xF) + 1;
    bg = work->bgConfig;
    if (sync == 0) {
        ((PokeathlonTouchRecord *)ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data)))->unk_08 = 0;
    }
    oldPage = work->unk_730;
    if (oldPage != (u8)page) {
        work->unk_730 = (u8)page;
        for (i = 0; i < 12; i++) {
            work->unk_73C[i] = 0;
        }
        ov96_021F2B68(&work->fx, oldPage, page, data);
    }
    if (stage == 0) {
        BG_LoadScreenTilemapData(bg, 1, work->unk_738->rawData, work->unk_738->szByte);
        ScheduleBgTilemapBufferTransfer(bg, 1);
        work->unk_7A8 = 0;
    } else if (stage < 0x2B) {
        if (work->unk_7A8 == 0) {
            if (count <= 1 && stage >= 0x20) {
                PlaySE(0x6D7);
                work->unk_7A8 = 1;
            } else if (count > 1 && stage >= 0x1C) {
                PlaySE(0x6D7);
                work->unk_7A8 = 1;
            } else if (count > 3 && stage >= 0x15) {
                PlaySE(0x6D7);
                work->unk_7A8 = 1;
            }
        }
        ov96_021F295C(stage, bg);
    } else {
        LoadRectToBgTilemapRect(bg, 1, ov96_0221BC8C, 14, 2, 4, 2);
        ov96_021F295C(0x2A, bg);
    }
    if (playSE != 0) {
        PlaySE(0x8CF);
    }
    ov96_021F4364(work->unk_774, count);
    for (i = 0; i < 12; i++) {
        col = i % 3;
        row = i / 3;
        mon = &work->mon[row][col];
        sprite = ov96_021E8BAC(ov96_021EAA20(mon->spr));
        mode = (t->u32s[7] >> (i * 2)) & 3;
        blink = (t->u32s[8] >> i) & 1;
        if (mode == 0) {
            extra = 0;
            if (work->pop[i].state == 0) {
                work->pop[i].state = 1;
            } else if (work->pop[i].state == 1) {
                scale.x = 4096.0f * ov96_0221BC9C[work->pop[i].step >> 1];
                scale.y = 4096.0f * ov96_0221BC9C[work->pop[i].step >> 1];
                scale.z = 4096.0f * ov96_0221BC9C[work->pop[i].step >> 1];
                ov96_021EB06C(mon->spr, t->u8s[i], t->u8s[i + 0xC], &outX, &outY);
                if (outY >= 0xB0) {
                    extra = ov96_0221BCB4[work->pop[i].step >> 1];
                }
                work->pop[i].step++;
                ov96_021EABE0(mon->spr, 1);
                Sprite_SetAffineScale(sprite, &scale);
                if (work->pop[i].step >= 12) {
                    work->pop[i].state = 2;
                }
            } else {
                ov96_021EAB38(mon->spr, 0);
            }
            ov96_021EB52C(mon->sprBack, 1, 0);
            ov96_021EAB74(mon->spr, 0);
            ov96_021EB01C(mon->spr, t->u8s[i], extra + t->u8s[i + 0xC], 1);
            flags[i] = 1;
        } else {
            work->pop[i].state = 0;
            work->pop[i].step = 0;
            one.x = FX32_ONE;
            one.y = FX32_ONE;
            one.z = FX32_ONE;
            ov96_021EABE0(mon->spr, 0);
            if (blink != 0) {
                ov96_021EB52C(mon->sprBack, 1, 1);
                if (row == player && IsSEPlaying(0x890) == 0) {
                    PlaySE(0x890);
                }
            } else {
                ov96_021EB52C(mon->sprBack, 1, 0);
            }
            Sprite_SetAffineScale(sprite, &one);
            ov96_021EAB38(mon->spr, 1);
            if (mode == 2 && work->unk_73C[i] == 0) {
                work->unk_73C[i] = 1;
                ov96_021EAF60(work->spriteSet, i, 1, mon->plttGray);
            } else if (mode == 1 && work->unk_73C[i] == 1) {
                work->unk_73C[i] = 0;
                ov96_021EAF60(work->spriteSet, i, 1, mon->pltt);
            }
            flags[i] = 0;
            x = t->u8s[i];
            y = t->u8s[i + 0xC];
            level = (t->u32s[6] >> (i * 2)) & 3;
            mon->unk_0C.x = x << 12;
            mon->unk_0C.y = y << 12;
            pos.x = mon->unk_0C.x;
            pos.y = mon->unk_0C.y;
            pos.z = 0;
            Sprite_SetMatrix(ov96_021EB5B8(mon->sprFront), &pos);
            pos.x = mon->unk_0C.x;
            pos.y = mon->unk_0C.y;
            pos.z = 0;
            switch (ov96_021E60C0(data, i / 3, i % 3)->unk_7) {
            case 1:
                pos.y -= 0x8000;
                break;
            case 2:
                pos.y -= 0x8000;
                break;
            case 3:
                pos.y -= 0x10000;
                break;
            default:
                GF_AssertFail();
                break;
            }
            Sprite_SetMatrix(ov96_021EB5B8(mon->sprBack), &pos);
            obj = ov96_021EAA04(work->spriteSet, i);
            kind = level + 1;
            ov96_021EAC0C(obj, kind);
            ov96_021EB01C(obj, x, y, 1);
            if (row == player && ov96_021E60D8(data, player, i % 3)->statIdx[2] != 0) {
                ov96_021EAED4(obj, 0, work->fx.unk_24, kind, 0);
            }
            if (sync != 0) {
                obj = ov96_021EAA04(work->spriteSet, i);
                Sprite_SetAnimActiveFlag(sprite, 0);
                work->fx.unk_03 = 1;
                ov96_021F2E80(data, &work->fx, obj, i, kind);
            } else {
                Sprite_SetAnimActiveFlag(sprite, 1);
            }
            if (hilite == i) {
                if (seq >= 1 && seq <= 4) {
                    sprite2 = ov96_021EB5B8(mon->sprFront);
                    ov96_021EB52C(mon->sprFront, 1, 1);
                    Sprite_SetAnimCtrlSeq(sprite2, seq + 2);
                    if (seq <= 2) {
                        PlaySE(0x88D);
                    } else if (seq == 3) {
                        PlaySE(0x88E);
                    } else {
                        PlaySE(0x88F);
                    }
                    ov96_021F4390(work->unk_774, row, seq);
                    ov96_021F2E2C(&work->fx, i);
                } else {
                    GF_AssertFail();
                }
            }
            if (row == player) {
                ov96_021EB06C(mon->spr, x, y, &posX, &posY);
                if (mode == 1 && ov96_021F3180(work->unk_730, posX, posY, &unk78) != 0) {
                    ov96_021E658C(data, col, 1);
                } else {
                    ov96_021E658C(data, col, 0);
                }
            }
        }
    }
    ov96_021F2FEC(work, t->u8s);
    if (work->fx.unk_03 != 0 && sync == 0) {
        ov96_021F2D98(&work->fx);
    }
    ov96_021F4688(work->unk_774, arg54, arg58);
    ov96_021F45F4(work->unk_774, sync, flags);
}
#endif
