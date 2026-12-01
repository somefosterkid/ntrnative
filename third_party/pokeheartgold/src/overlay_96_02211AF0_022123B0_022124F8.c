#include "global.h"

#include "fx_util.h"
#include "overlay_96_app_02210C98.h"
#include "pokeathlon/pokeathlon.h"

// Asm-only on the DS (asm/overlay_96_02211AF0_022123B0.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_022124F8(PokeathlonCourseData *course);
void ov96_02213558(Ov96App_02210C98_Unit *unit);
void ov96_02213FB4(Ov96App_02210C98_Unit *unit);
s32 ov96_02213728(VecFx32 *a, VecFx32 *b, s32 c, s32 d, VecFx32 *out);
extern const VecFx32 ov96_0221D25C;

void ov96_022124F8(PokeathlonCourseData *course) {
    Ov96App_02210C98 *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    Ov96App_02210C98_Unit *unit;
    s32 i;
    fx32 mag;
    fx32 speed;
    u32 angle;
    VecFx32 saved[12];
    VecFx32 zero;
    VecFx32 diff;
    VecFx32 dir;
    VecFx32 pos;
    VecFx32 zero2;
    VecFx32 upCopy;
    VecFx32 flat;
    VecFx32 out;
    VecFx32 up;

    zero.x = 0;
    zero.y = 0;
    zero.z = 0;
    up = ov96_0221D25C;
    for (i = 0; i < 12; i++) {
        unit = &work->unk_5C[i / 3][i % 3];
        unit->unk_3C = zero;
        saved[i] = unit->unk_30;
        pos = unit->unk_30;
        if (unit->unk_48 != 0) {
            if ((u32)(unit->unk_48 - 2) <= 1 && unit->unk_5A > 0) {
                unit->unk_5A--;
            }
            if (unit->unk_58 == 0 && unit->unk_5A <= 0) {
                unit->unk_48 = 0;
                unit->unk_5A = 0;
            } else {
                VEC_MultAdd(unit->unk_58 << 12, &unit->unk_4C, &pos, &pos);
                unit->unk_30 = pos;
                unit->unk_24 = unit->unk_30;
                if (unit->unk_58 > 0) {
                    unit->unk_58--;
                }
                if (unit->unk_78 != 2 && unit->unk_48 == 3) {
                    ov96_02213FB4(unit);
                }
            }
        }
        if (unit->unk_78 == 2 || unit->unk_60 != 0) {
            unit->unk_60--;
            if (unit->unk_60 == 0) {
                unit->unk_78 = 0;
                unit->unk_71 = unit->unk_70;
            }
        } else if (unit->unk_48 == 0) {
            VEC_Subtract(&unit->unk_24, &pos, &diff);
            mag = VEC_Mag(&diff);
            if (mag <= 0) {
                ov96_02213558(unit);
            } else {
                VEC_Normalize(&diff, &dir);
                unit->unk_3C = dir;
                if (unit->unk_78 == 1) {
                    speed = unit->unk_68;
                } else if (unit->unk_78 == 3) {
                    speed = 0x2000;
                } else {
                    speed = unit->unk_64;
                }
                if (mag <= speed) {
                    pos = unit->unk_24;
                } else {
                    zero2.x = 0;
                    zero2.y = 0;
                    zero2.z = 0;
                    VEC_MultAdd(speed, &dir, &zero2, &diff);
                    VEC_Add(&diff, &pos, &pos);
                }
                if (mag != 0) {
                    upCopy = up;
                    flat.x = dir.y;
                    flat.z = dir.x;
                    flat.y = 0;
                    angle = VEC_AngleBetween(&upCopy, &flat);
                    if (angle <= 0x2000 || angle >= 0xE000) {
                        unit->unk_5C = 4;
                    } else if (angle > 0x2000 && angle < 0x6000) {
                        unit->unk_5C = 2;
                    } else if (angle >= 0x6000 && angle <= 0xA000) {
                        unit->unk_5C = 3;
                    } else {
                        unit->unk_5C = 1;
                    }
                }
                unit->unk_30 = pos;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        unit = &work->unk_5C[i / 3][i % 3];
        if (unit->unk_30.x != saved[i].x || unit->unk_30.y != saved[i].y) {
            if (ov96_02213728(&unit->unk_30, &saved[i], unit->unk_20, 1, &out)) {
                unit->unk_30 = out;
                unit->unk_24 = unit->unk_30;
            }
        }
        if (unit->unk_30.x == unit->unk_24.x && unit->unk_30.y == unit->unk_24.y && unit->unk_78 != 3 && unit->unk_78 != 2) {
            unit->unk_78 = 0;
        }
    }
}
#endif
