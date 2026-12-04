#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "unk_02005D10.h"
#include "overlay_96_ov96_mon_icon_work.h"
#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"

// Asm-only on the DS (asm/overlay_96_021FD128_021FDE7C_021FE550.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021FE550(PokeathlonCourseData *course, s32 self, Ov96Rower *rowers, u8 *area);
void ov96_021FEECC(Ov96MonIconWork *icons, Ov96Rower *rower, VecFx32 *pos, PokeathlonTally *tally, s32 idx, s32 sub, PokeathlonTally *input, s32 isFirst, s32 isSelf, s32 isCpu);
void ov96_021FFAEC(PokeathlonMonPerf *perf, fx32 *pos, void *obj);
void ov96_021FFE38(s32 x, u32 sfx, s32 self);
void ov96_021EAC5C(Ov96SpriteSetElem *elem, s32 animId);
void ov96_02200950(Ov96MonIconWork *work, s32 idx, s8 sub, s32 a, s32 b);
void ov96_02200A18(Ov96MonIconWork *work, s32 a, s32 b);
u8 ov96_02200BC8(Ov96MonIconWork *work, s32 idx);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 a, s32 b);
int sub_02006190(int playerID);
void sub_0200606C(u32 param_1, s32 param_2);

void ov96_021FE550(PokeathlonCourseData *course, s32 self, Ov96Rower *rowers, u8 *area) {
    Ov96RowerWork *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    PokeathlonTally *tally = ov96_021E8A20(area + 0xF0);
    s32 base = tally->u16s[self];
    s32 i;
    s32 j;
    s32 word1;

    if ((u8)(1 & (tally->pairs[2].word1 >> 0x19)) != 0) {
        s32 d = base - tally->u16s[0xD];
        s32 x;
        VecFx32 v = { 0, 0, 0 };

        if ((double)d >= 768.0) {
            x = (s32)(80.0 + (1024.0 - (double)d));
        } else {
            x = 0x50 - d;
        }
        v.x = x << 0xC;
        v.y = tally->u8s[0x1C] << 0xC;
        ov96_021EB588(work->unk3CC[work->unk3C3], &v);
        ov96_021EB52C(work->unk3CC[work->unk3C3], 1, 1);
        ov96_021EB564(work->unk3CC[work->unk3C3], 9);
        work->unk3C3 = (work->unk3C3 + 1) % 4;
        if (x >= 0 && x < 0x100) {
            sub_0200606C(0x8A3, 5);
        }
    }
    for (i = 0; i < 4; i++) {
        Ov96Rower *rower = &rowers[i];
        s32 isSelf = self == i;
        s32 isFirst = self == 0;
        u8 flags = tally->u8s[i + 0xC];
        s32 sub = (u8)(flags & 3);
        s32 pos = tally->u16s[i];
        s32 diff = pos - base;
        s32 sx;
        s32 flagA;
        s32 flagB;
        s32 flagC;
        Ov96SpriteSetElem *elem;
        PokeathlonTally *input;
        s32 isCpu;
        VecFx32 v;
        VecFx32 v2;

        if ((double)base > 724.0) {
            if ((u32)pos < 0x12CU) {
                diff = (s32)((1024.0 - (double)base) + (double)pos);
            }
        } else if (base < 0x64 && (double)pos > 924.0) {
            diff = (s32)(0.0 - ((double)base + (1024.0 - (double)pos)));
        }
        sx = diff + 0x50;
        flagA = (u8)(1 & (tally->u8s[i + 0x10] >> 7));
        flagB = (tally->pairs[2].word1 >> ((u8)(sub + i * 3) * 2)) & 3;
        flagC = (u8)((flags >> 2) & 3);
        elem = rower->unk00[sub];
        v.x = sx << 0xC;
        v.y = tally->u8s[i + 8] << 0xC;
        v.z = 0;
        if ((s32)PokeathlonCourse_GetParticipantCount(course) <= i) {
            isCpu = 1;
            input = ov96_021E8A20(area + 0x50 + i * 0x28);
        } else {
            isCpu = 0;
            input = ov96_021E8A20(area);
        }
        if (self == i) {
            ov96_021FEECC(work->unk3E0, rower, &v, tally, (u8)i, sub, input, isFirst, 1, 0);
        } else {
            ov96_021FEECC(work->unk3E0, rower, &v, tally, (u8)i, sub, input, isFirst, 0, isCpu);
        }
        ov96_02200950(work->unk3E0, (u8)i, sub, flagA, flagB);
        if (rower->unkC8 == 0 && sx >= -0x20 && sx <= 0x120) {
            ov96_021EAB38(elem, 1);
        } else {
            ov96_021EAB38(elem, 0);
        }
        for (j = 0; j < 3; j++) {
            ov96_021EAF94(rower->unk00[j], sx, tally->u8s[i + 8]);
        }
        ov96_021FFB7C(rower, tally->u8s[i + 8], i == ov96_021E5F24(course));
        ov96_021FFAEC(ov96_021E60C0(course, i, sub), (fx32 *)&v, rower->unk6C);
        v2 = v;
        v2.x -= 0x18000;
        ov96_021EB588(rower->unk78, &v2);
        if (flagA == 0) {
            s32 hasA = 0;
            s32 hasB = 0;

            switch (flagC) {
            case 2:
                if (flagC != rower->unkA6[1]) {
                    ov96_021EB52C(rower->unk78, 1, 1);
                    ov96_021EB564(rower->unk78, 4);
                }
                ov96_021EAC5C(elem, 8);
                hasA = 1;
                if ((u32)rower->unkD2[0] <= 1U && rower->unkD2[1] == 0) {
                    ov96_021FFE38(sx, 0x8A7, isSelf);
                    rower->unkD2[0] = 2;
                    rower->unkD2[1] = 1;
                }
                break;
            case 3:
                if (flagC != rower->unkA6[1]) {
                    ov96_021EB52C(rower->unk78, 1, 1);
                    ov96_021EB564(rower->unk78, 5);
                }
                ov96_021EAC5C(elem, 8);
                hasA = 1;
                if ((u32)rower->unkD2[0] <= 1U && rower->unkD2[1] == 0) {
                    ov96_021FFE38(sx, 0x8A7, isSelf);
                    rower->unkD2[0] = 3;
                    rower->unkD2[1] = 1;
                }
                break;
            default:
                ov96_021EB52C(rower->unk78, 1, 0);
                rower->unkD2[0] = flagC;
                rower->unkD2[1] = 0;
                break;
            }
            switch (flagB) {
            case 1:
                ov96_021EB52C(rower->unk6C, 1, 1);
                ov96_021EB570(rower->unk6C, 6);
                break;
            case 2:
                if (flagB != rower->unkA6[0]) {
                    ov96_021EB52C(rower->unk6C, 1, 1);
                    ov96_021EB564(rower->unk6C, 7);
                }
                ov96_021EAC5C(elem, 0x15);
                hasB = 1;
                if (isSelf != 0) {
                    if (sub_02006190(3) == 0) {
                        ov96_021FFE38(sx, 0x890, isSelf);
                    }
                } else if (sub_02006190(4) == 0) {
                    ov96_021FFE38(sx, 0x890, isSelf);
                }
                break;
            default:
                ov96_021EB52C(rower->unk6C, 1, 0);
                break;
            }
            if (hasA == 0 && hasB == 0) {
                ov96_021EAC5C(elem, 0);
            }
        } else {
            ov96_021EB52C(rower->unk78, 1, 0);
            ov96_021EB52C(rower->unk6C, 1, 0);
        }
        rower->unkA6[1] = flagC;
        rower->unkA6[0] = flagB;
    }
    word1 = tally->pairs[2].word1;
    {
        s32 k = ov96_02200BC8(work->unk3E0, 0);
        s32 m = self * 3;
        ov96_02200A18(work->unk3E0, (u8)((word1 >> ((u8)(k + m) * 2)) & 3),
                      (u8)(3 & (word1 >> ((u8)(ov96_02200BC8(work->unk3E0, 1) + m) * 2))));
    }
}
#endif
