#include "global.h"

#include "fx_util.h"
#include "overlay_96_app_02210C98.h"
#include "pokeathlon/pokeathlon.h"

// Asm-only on the DS (asm/overlay_96_02211AF0_022123B0.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_022127F4(PokeathlonCourseData *course);
void ov96_021E8228(PokeathlonCourseData *data, u32 player, u32 slot, s32 kind, s32 value);
void ov96_021EAF78(struct Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY, s32 *outR);
u32 ov96_0221341C(VecFx32 *a, s32 ra, VecFx32 *b, s32 rb);
void ov96_022134D4(Ov96App_02210C98 *work, Ov96App_02210C98_Mover *mover, VecFx32 *dir);
u32 ov96_02213534(VecFx32 *a, VecFx32 *b, u8 angle);
extern const u8 ov96_0221D514[];
extern const u8 ov96_0221D5AA[];
extern VecFx32 ov96_0221D4B4[8];

void ov96_022127F4(PokeathlonCourseData *course) {
    Ov96App_02210C98 *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    Ov96App_02210C98_Mover *mover;
    Ov96App_02210C98_Unit *unit;
    s32 m;
    s32 radius = 0;
    s32 k;
    s32 q;
    s32 r;
    s32 fy;
    s32 rr;
    s32 hit;
    s32 d;
    fx32 dot;
    u32 angle;
    u8 v;

    for (m = 0; m < 2; m++) {
        mover = &work->unk_62C[m];
        if (mover->unk_38 == 0) {
            continue;
        }
        if (mover->unk_39 != 0 && mover->unk_39 != 2) {
            continue;
        }
        if (mover->unk_38 == 1) {
            radius = 8;
        } else if (mover->unk_38 == 2) {
            radius = 0xC;
        }
        for (k = 0; k < 12; k++) {
            VecFx32 p = { 0, 0, 0 };
            VecFx32 n;

            r = k % 3;
            q = k / 3;
            unit = &work->unk_5C[q][r];
            ov96_021EAF78(unit->unk_0, unit->unk_30.x, unit->unk_30.y, &p.x, &p.y, &rr);
            hit = ov96_0221341C(&p, rr << 12, &mover->unk_8, radius << 12);
            if (hit != 0) {
                if ((mover->unk_2C[k] == 0 || mover->unk_48 == 0) && unit->unk_48 != 3 && unit->unk_48 != 2) {
                    VEC_Subtract(&mover->unk_8, &p, &n);
                    VEC_Normalize(&n, &n);
                    if (mover->unk_39 == 2) {
                        if (mover->unk_3B == k) {
                            continue;
                        }
                        d = unit->unk_71 - mover->unk_45;
                        if (d <= 0) {
                            unit->unk_71 = 0;
                            unit->unk_78 = 2;
                            unit->unk_60 = 0x5A;
                            unit->unk_48 = 3;
                            unit->unk_5A = 0x1E;
                            unit->unk_4C = n;
                            unit->unk_4C.x *= -1;
                            unit->unk_4C.y *= -1;
                            unit->unk_58 = 7;
                            ov96_021E8228(course, q & 0xFF, r & 0xFF, 1, 1);
                        } else {
                            unit->unk_71 = d;
                            unit->unk_48 = 3;
                            unit->unk_5A = 0x1E;
                            unit->unk_58 = 7;
                            unit->unk_4C = n;
                            unit->unk_4C.x *= -1;
                            unit->unk_4C.y *= -1;
                        }
                    } else {
                        dot = VEC_Mag(&unit->unk_3C);
                        if (dot != 0) {
                            fy = (unit->unk_6C << 0x10) / 360;
                            hit = ov96_02213534(&unit->unk_3C, &n, fy & 0xFFFF);
                            if (unit->unk_78 == 1 && hit != 0) {
                                mover->unk_39 = 2;
                                mover->unk_3E = 2;
                                mover->unk_41 = unit->unk_73;
                                mover->unk_45 = unit->unk_72;
                                mover->unk_46 = unit->unk_75;
                                v = ov96_0221D514[mover->unk_41 * 0x1E];
                                unit->unk_48 = 1;
                                unit->unk_4C = n;
                                unit->unk_4C.x *= -1;
                                unit->unk_4C.y *= -1;
                                unit->unk_58 = 3;
                                unit->unk_78 = 0;
                                mover->unk_3C = 1;
                                mover->unk_3D = 0x1E;
                                ov96_021E8228(course, q & 0xFF, r & 0xFF, 4, 1);
                            } else {
                                mover->unk_3E = 1;
                                mover->unk_41 = unit->unk_73;
                                v = ov96_0221D5AA[mover->unk_41 * 0x1E];
                                mover->unk_3C = 1;
                                mover->unk_3D = 0x1E;
                            }
                            mover->unk_40 = v;
                        }
                        ov96_022134D4(work, mover, &n);
                        mover->unk_3B = k;
                    }
                    mover->unk_2C[k] = 1;
                }
            } else {
                mover->unk_2C[k] = 0;
            }
        }
        for (k = 0; k < 8; k++) {
            VecFx32 *wall = &ov96_0221D4B4[(k % 4) * 2 + k / 4];

            hit = ov96_0221341C(wall, 0x8000, &mover->unk_8, radius << 12);
            if (hit != 0) {
                VecFx32 n;

                VEC_Subtract(wall, &mover->unk_8, &n);
                VEC_Normalize(&n, &n);
                dot = VEC_DotProduct(&mover->unk_14, &n);
                if (dot > 0) {
                    VEC_MultAdd(dot * -2, &n, &mover->unk_14, &mover->unk_14);
                    VEC_Normalize(&mover->unk_14, &mover->unk_20);
                }
                break;
            }
        }
    }
}
#endif
