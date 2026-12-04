#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96hurdle_hud.h"
#include "overlay_96_ov96hurdle_work.h"
#include "overlay_96_sprite_res_man.h"

void ov96_02206380(PokeathlonCourseData *course, s32 playerIdx, Ov96HurdleRunner *runners, u8 *course2);

// Asm-only on the DS (asm/overlay_96_02204F20_02205DD4_02206380.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_02208374(Ov96HurdleHud *hud, s32 value);
void ov96_02206DEC(Ov96HurdleHud *hud, Ov96HurdleRunner *runner, Ov96HurdleRace *race, s32 idx, s32 slot, PokeathlonTally *data, s32 first, s32 isSelf, s32 flag);
void ov96_022076E4(Ov96HurdleWork *work);
void ov96_02207718(Ov96HurdleRunner *runner, s32 y);
void ov96_02207C38(s32 x, s32 y, u32 seq, s32 flag);
void ov96_02208658(Ov96HurdleHud *hud, s32 idx, u8 slot, s32 state, s32 hidden);
void ov96_02208840(Ov96HurdleHud *hud, s32 idx, u32 lv);
void ov96_02208864(Ov96HurdleHud *hud, s32 idx);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 a, s32 b);
void ov96_021EAC5C(Ov96SpriteSetElem *elem, int animId);
BOOL sub_0200606C(u32 seqID, int playerID);
int sub_02006190(int playerID);

void ov96_02206380(PokeathlonCourseData *course, s32 playerIdx, Ov96HurdleRunner *runners, u8 *course2) {
    s32 baseX;
    s32 baseY;
    Ov96HurdleWork *work;
    Ov96HurdleRace *race;
    s32 me;
    s32 first;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    u32 w;

    me = (u8)ov96_021E5F24(course);
    race = ov96_021E8A20(course2 + 0xF0);
    work = PokeathlonCourse_GetHeapAllocPtr4(course);
    w = race->pos[playerIdx];
    baseX = w & 0x1FF;
    baseY = (w >> 9) & 0x1FF;
    w = race->flagsB;
    if ((u8)((w >> 18) & 1) != 0) {
        x = w & 0x1FF;
        y = (w >> 9) & 0x1FF;
        work->xA[work->cursorA] = x;
        work->yA[work->cursorA] = y;
        ov96_021EB52C(work->unk_34C[work->cursorA], 1, 1);
        ov96_021EB564(work->unk_34C[work->cursorA], 7);
        work->cursorA = (work->cursorA + 1) % 4;
        ov96_02207C38(x + 0x80 - baseX, y + 0x60 - baseY, 0x8A3, 1);
    }
    if ((u8)(1 & ((u8)((race->flagsB >> 19) & 0xF) >> me)) != 0) {
        sub_0200606C(0x8CE, 3);
    }
    w = race->flagsA;
    if ((u8)((w >> 18) & 1) != 0) {
        x = w & 0x1FF;
        y = (w >> 9) & 0x1FF;
        work->xB[work->cursorB] = x;
        work->yB[work->cursorB] = y;
        ov96_021EB52C(work->unk_35C[work->cursorB], 1, 1);
        ov96_021EB564(work->unk_35C[work->cursorB], 4);
        work->cursorB = (work->cursorB + 1) % 4;
        ov96_02207C38(x + 0x80 - baseX, y + 0x60 - baseY, 0x8CD, 1);
    }
    for (j = 0; j < 4; j++) {
        VecFx32 v = { 0, 0, 0 };
        y = (work->yA[j] + 0x60 - baseY) << 12;
        x = (work->xA[j] + 0x80 - baseX) << 12;
        v.x = x;
        v.y = y;
        ov96_021EB588(work->unk_34C[j], &v);
    }
    for (j = 0; j < 4; j++) {
        VecFx32 v = { 0, 0, 0 };
        y = (work->yB[j] + 0x60 - baseY) << 12;
        x = (work->xB[j] + 0x80 - baseX) << 12;
        v.x = x;
        v.y = y;
        ov96_021EB588(work->unk_35C[j], &v);
    }
    ov96_022076E4(work);
    if (playerIdx == 0) {
        first = 1;
    } else {
        first = 0;
    }
    for (i = 0; i < 4; i++, runners++) {
        VecFx32 v78;
        VecFx32 v6c = { 0, 0, 0 };
        u32 pw = race->pos[i];
        u16 cnt;
        s32 slot;
        s32 anim;
        s32 hidden;
        s32 state;
        s32 flag;
        s32 sx;
        s32 sy;
        s32 x12;
        s32 y12;
        u8 lv;
        u8 k;
        PokeathlonTally *d;
        Ov96SpriteSetElem *sprite;

        x = pw & 0x1FF;
        y = (pw >> 9) & 0x1FF;
        cnt = race->cnt[i];
        slot = (u8)((cnt >> 5) & 3);
        anim = (u8)((u8)((cnt >> 7) & 3) + 1);
        hidden = (u8)((cnt >> 9) & 1);
        state = (u8)(1 & ((u8)((race->flagsA >> 19) & 0xF) >> i));
        sprite = runners->unk_00[slot];
        if (PokeathlonCourse_GetParticipantCount(course) <= i) {
            flag = 1;
            d = ov96_021E8A20(course2 + 0x50 + i * 0x28);
        } else {
            flag = 0;
            d = ov96_021E8A20(course2);
        }
        if (playerIdx == i) {
            ov96_02206DEC(work->hud, runners, race, (u8)i, slot, d, first, 1, 0);
        } else {
            ov96_02206DEC(work->hud, runners, race, (u8)i, slot, d, first, 0, flag);
        }
        sx = x - baseX + 0x80;
        sy = y - baseY + 0x60 + runners->unk_70;
        x12 = sx << 12;
        v78.x = x12;
        y12 = sy << 12;
        v78.y = y12;
        v78.z = 0;
        ov96_02208658(work->hud, (u8)i, slot, state, hidden);
        if (state == 0) {
            if ((sx >= -0x20 && sx <= 0x120) || (sy >= -0x20 && sy <= 0xE0)) {
                ov96_021EAB38(sprite, 1);
            } else {
                ov96_021EAB38(sprite, 0);
            }
        }
        for (j = 0; j < 3; j++) {
            ov96_021EAF94(runners->unk_00[j], sx, sy);
        }
        v6c.x = x12;
        v6c.y = y12;
        if (ov96_021E60C0(course, i, slot)->unk_5 != 0) {
            v6c.y -= 0x18000;
        } else {
            v6c.y -= 0x10000;
        }
        ov96_021EB588(runners->unk_48, &v6c);
        ov96_02207718(runners, sy);
        if (state == 0) {
            flag = 0;
            if (hidden == 1) {
                if (hidden != runners->unk_A3) {
                    ov96_021EB52C(runners->unk_48, 1, 1);
                }
                ov96_021EAC5C(sprite, 0x15);
                runners->unk_72 = 0;
                flag = 1;
                if (me == i) {
                    if (sub_02006190(3) == 0) {
                        ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x890, flag);
                    }
                } else if (sub_02006190(4) == 0) {
                    ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x890, 0);
                }
            } else {
                ov96_021EB52C(runners->unk_48, 1, flag);
            }
            if (flag == 0) {
                ov96_021EAC08(sprite, anim);
                if (runners->unk_72 != 0) {
                    ov96_021EAC5C(sprite, 0x1A);
                    runners->unk_72--;
                } else {
                    ov96_021EAC5C(sprite, 0);
                }
            }
        } else {
            ov96_021EB52C(runners->unk_48, 1, 0);
            ov96_021EAC0C(sprite, anim);
        }
        runners->unk_A3 = hidden;
        lv = (u8)((pw >> 28) & 0xF);
        ov96_02208840(work->hud, i, lv);
        if (runners->unk_73 < lv) {
            runners->unk_72 = 10;
            ov96_021EB564(runners->unk_54, 8);
            ov96_021EB52C(runners->unk_54, 1, 1);
            if (me == i) {
                ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x5E2, 1);
            } else {
                ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x5EB, 0);
            }
        } else if (state == 0 && runners->unk_73 > lv) {
            ov96_021EB564(runners->unk_54, 9);
            ov96_021EB52C(runners->unk_54, 1, 1);
        }
        runners->unk_73 = lv;
        ov96_021EB588(runners->unk_54, &v78);
        cnt = (pw >> 18) & 0x3FF;
        if (playerIdx == i) {
            ov96_02208374(work->hud, cnt);
        }
        if (runners->unk_AE < cnt) {
            ov96_021EB564(runners->unk_4C[runners->unk_78], 3);
            ov96_021EB52C(runners->unk_4C[runners->unk_78], 1, 1);
            runners->unk_78 = (runners->unk_78 + 1) % 2;
            ov96_02208864(work->hud, i);
            if (me == i) {
                ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x88F, 1);
            } else {
                ov96_02207C38(v78.x / 4096, v78.y / 4096, 0x88F, 0);
            }
        }
        for (k = 0; k < 2; k++) {
            ov96_021EB588(runners->unk_4C[k], &v78);
        }
        runners->unk_AE = cnt;
    }
}
#endif
