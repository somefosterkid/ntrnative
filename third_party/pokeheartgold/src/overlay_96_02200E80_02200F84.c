#include "global.h"

#include "error_handling.h"
#include "math_util.h"
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_rower_ai.h"
#include "overlay_96_ov96_rower_work.h"

// Asm-only on the DS (asm/overlay_96_02200E80_02200F84.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E8228(PokeathlonCourseData *, u32, u32, s32, s32);
void ov96_021EB03C(struct Ov96SpriteSetElem *, s32, s32, s32 *, s32 *);
void ov96_021EB0A4(struct Ov96SpriteSetElem *, s32, s32, s32 *, s32 *);
void ov96_0220144C(s32 *, s32);
Ov96AiCell *ov96_0220146C(Ov96RowerAi *ai);
extern s32 ov96_0221C770[];

void ov96_02200F84(PokeathlonCourseData *course, Ov96RowerAi *ai, u32 idx, s32 arg3);

void ov96_02200F84(PokeathlonCourseData *course, Ov96RowerAi *ai, u32 idx, s32 arg3) {
    Ov96AiObstacle ws[30];
    Ov96AiRef vs[4];
    // The DS code indexes this by obstacle (0..29) in the obstacle loop and so writes past the four lane
    // slots into neighbouring stack; only slots 0..3 are ever read back, so the port keeps the extra slots.
    s32 pen[30];
    s32 sp48, sp44, sp40, sp3C, sp38, sp34;
    s32 score;
    Ov96AiRef *cur;
    s32 i, j, k, y;
    Ov96Rower *obj;
    Ov96AiCell *r;

    obj = ai->refs[idx].rower;
    if (obj->unk9D != 0 || obj->subs[obj->subIdx].unk18 == 2 || obj->unkA9 != 0) {
        return;
    }
    score = 0;
    for (i = 0; i < 30; i++) {
        pen[i] = score;
    }
    for (i = 0; i < 4; i++) {
        vs[i] = ai->refs[i];
        obj = vs[i].rower;
        ov96_021EB0A4(obj->unk00[obj->subIdx], obj->pos.x / 0x1000, obj->pos.y / 0x1000, &sp48, &sp44);
        ov96_021EB03C(obj->unk00[obj->subIdx], sp48 << 12, sp44 << 12, &sp40, &sp3C);
        vs[i].x = sp40 / 0x1000;
        vs[i].y = sp3C / 0x1000;
        ai->lane[i] = (vs[i].y - 0x20) / 40;
        if (ai->lane[i] > 4) {
            GF_AssertFail();
        }
    }
    cur = &vs[idx];
    for (i = 0; i < 30; i++) {
        ws[i] = ai->obst[i];
    }
    if (cur->x >= 0x360) {
        for (i = 0; i < 4; i++) {
            ov96_0220144C(&vs[i].x, -0xA0);
        }
        for (i = 0; i < 30; i++) {
            ov96_0220144C(&ws[i].x, 0x50);
        }
    }
    for (i = 0; i < 16; i++) {
        s32 m, q;
        ai->cells[i].index = i;
        m = (i % 4) * 0x28;
        ai->cells[i].centerX = cur->x + 0x14 + m;
        q = (i / 4) * 0x28;
        ai->cells[i].centerY = q + 0x34;
        ai->cells[i].targetX = cur->x + m + LCRandom() % 40;
        ai->cells[i].targetY = q + 0x20 + LCRandom() % 40;
    }
    for (i = 0; i < 16; i++) {
        ai->cells[i].score = ov96_0221C770[i];
    }
    y = 0x20;
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (j != idx) {
                s32 d;
                if (cur->x + 0xA0 >= vs[j].x) {
                    d = vs[j].x - cur->x;
                    if (d >= 0 && d < 0xA0) {
                        u8 t;
                        if (k == ai->lane[j]) {
                            if (k == ai->lane[idx]) {
                                pen[k] -= 4;
                            } else {
                                pen[k] -= 2;
                            }
                        }
                        t = d / 40;
                        if (t >= 4) {
                            GF_AssertFail();
                        } else {
                            ai->cells[k * 4 + t].score -= 3;
                        }
                    } else if (d >= -0x50 && k == ai->lane[j] && k == ai->lane[idx]) {
                        pen[k] += 2;
                    }
                }
            }
        }
        for (j = 0; j < 30; j++) {
            if (ws[j].active == 0) {
                break;
            }
            if (cur->x + 0xA0 >= ws[j].x) {
                s32 d = ws[j].x - cur->x;
                if (d > 0 && d <= 0xA0) {
                    s32 oy = ws[j].y;
                    if (y < oy + ws[j].size && oy < y + 0x28) {
                        if (ws[j].kind == 3) {
                            pen[j] -= 1;
                        } else {
                            pen[j] -= 6;
                        }
                    }
                }
            }
        }
        y += 0x28;
    }
    for (i = 0; i < 16; i++) {
        ai->cells[i].score += pen[i / 4];
    }
    if (arg3 < 0xA8C) {
        for (j = 0; j < 16; j += 4) {
            ai->cells[j + 2].score += 3;
            ai->cells[j + 3].score += 3;
        }
    }
    obj = cur->rower;
    if (obj->subs[obj->subIdx].unk0C <= 20.0f) {
        for (j = 0; j < 16; j += 4) {
            ai->cells[j + 2].score -= 2;
            ai->cells[j + 3].score -= 2;
        }
        score += 8;
    }
    obj = cur->rower;
    if (obj->subs[(u8)((obj->subIdx + 1) % 3)].unk18 == 1) {
        score -= 5;
    }
    r = ov96_0220146C(ai);
    if (r->score >= score) {
        if (idx >= ai->unk3E5) {
            obj = cur->rower;
            ov96_021EB0A4(obj->unk00[obj->subIdx], cur->x, cur->y, &sp38, &sp34);
            obj->unkB0.x = sp38 << 12;
            obj->unkB0.y = sp34 << 12;
            obj->unkB0.z = 0;
            obj->unkBC.x = r->targetX << 12;
            obj->unkBC.y = r->targetY << 12;
            obj->unkBC.z = 0;
            obj->unkAA = 1;
        }
    } else if (idx >= ai->unk3E5) {
        obj = cur->rower;
        obj->unk9D = 1;
        obj->unk9E = 1;
        ov96_021E8228(course, obj->unkD0, obj->subIdx, 7, 1);
    }
}
#endif
