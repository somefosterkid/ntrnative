#include "global.h"

#include "error_handling.h"
#include "overlay_96_app_02210C98.h"
#include "overlay_96_ov96_course_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"
#include "pokeathlon/pokeathlon.h"
#include "unk_02005D10.h"

// Asm-only on the DS (asm/overlay_96_02211AF0.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_02211F38(PokeathlonCourseData *course);
void ov96_02214418(Ov96App_02210C98 *work);
void ov96_022144C0(Ov96App_02210C98_Unit *units, u8 *keys);
void ov96_0221457C(Ov96App_02210C98 *work, Ov96App_02210C98_Packet *packet, s32 self);
void ov96_021EB06C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY);
void ov96_021EAC5C(Ov96SpriteSetElem *elem, int animId);
void ov96_021EB01C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 arg3);
void ov96_022123B0(Ov96App_02210C98 *work, s32 idx, s32 flag, u32 x, u8 state, u8 self);
s32 ov96_02213F5C(s32 arg0);
void ov96_02213FF4(Ov96App_02210C98 *work, s32 idx, s32 flag, s32 arg3);
void ov96_0221236C(PokeathlonCourseData *course);
PokeathlonMonPerf *ov96_021E60C0(PokeathlonCourseData *data, s32 arg1, s32 arg2);
void ov96_02214490(Ov96App_02210C98 *work);

void ov96_02211F38(PokeathlonCourseData *course) {
    Ov96App_02210C98 *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    u8 self = ov96_021E5F24(course);
    Ov96App_02210C98_Packet *pkt = ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(course) + 0xF0);
    Ov96App_02210C98_Mover *mover;
    s32 i;
    s32 k;

    ov96_02214418(work);
    for (i = 0; i < 12; i++) {
        Ov96App_02210C98_Unit *unit = &work->unk_5C[i / 3][i % 3];
        u8 state;
        u8 x;
        u8 y;
        u8 sel;
        VecFx32 pos;
        Ov96SpriteSetElem *elem;

        ov96_021E8BAC(ov96_021EAA20(unit->unk_0));
        state = (pkt->unk_20 >> (i * 2)) & 3;
        if (state == 3) {
            ov96_021EB52C(unit->unk_4[0], 1, 1);
            ov96_021EB570(unit->unk_4[0], 0xC);
        } else if (state == 2) {
            ov96_021EB52C(unit->unk_4[0], 1, 1);
            ov96_021EB570(unit->unk_4[0], 0x10);
            if (!IsSEPlaying(0x890)) {
                PlaySE(0x890);
            }
        } else {
            ov96_021EB52C(unit->unk_4[0], 1, 0);
        }
        x = pkt->unitX[i];
        y = pkt->unitY[i];
        sel = (pkt->unk_1C >> (i * 2)) & 3;
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        pos.x = x << 12;
        pos.y = y << 12;
        switch (ov96_021E60C0(course, i / 3, i % 3)->unk_7) {
        case 1:
            pos.y -= 2 << 14;
            break;
        case 2:
            pos.y -= 2 << 14;
            break;
        case 3:
            pos.y -= 1 << 16;
            break;
        default:
            GF_AssertFail();
            break;
        }
        ov96_021EB588(unit->unk_4[0], &pos);
        if (state == 1) {
            if (unit->unk_63 == 0) {
                VecFx32 trail;
                s32 tx;
                s32 ty;
                u8 slot;

                trail.x = 0;
                trail.y = 0;
                trail.z = 0;
                elem = ov96_021EAA04(work->unk_748, (u8)i);
                slot = unit->unk_62;
                ov96_021EB06C(elem, pkt->unitX[i], pkt->unitY[i], &tx, &ty);
                trail.x = tx << 12;
                trail.y = ty << 12;
                ov96_021EB588(unit->unk_4[slot + 1], &trail);
                ov96_021EB52C(unit->unk_4[slot + 1], 1, 1);
                ov96_021EB564(unit->unk_4[slot + 1], 0xE);
                unit->unk_62 = (unit->unk_62 + 1) % 3;
                unit->unk_63 = 5;
                if (i / 3 == self) {
                    PlaySE(0x8CC);
                }
            } else {
                unit->unk_63--;
            }
        }
        elem = ov96_021EAA04(work->unk_748, (u8)i);
        if (state == 2) {
            ov96_021EAC5C(elem, 0x14);
        } else {
            ov96_021EAC0C(elem, (u8)(sel + 1));
        }
        ov96_021EB01C(elem, x, y, 1);
    }
    ov96_022144C0(work->unk_5C[self], &pkt->unitY[self * 3]);
    ov96_0221457C(work, pkt, self);
    {
        u8 hit0 = (pkt->unk_1C >> 30) & 1;
        u8 hit1 = (pkt->unk_1C >> 31) & 1;

        mover = work->unk_62C;
        for (k = 0; k < 2; k++, mover++) {
            VecFx32 mpos;
            u8 mstate;

            mpos.x = 0;
            mpos.y = 0;
            mpos.z = 0;
            mstate = ((u8)(pkt->unk_1C >> 24) >> (k * 2)) & 3;
            if (mstate == 1) {
                ov96_021EB52C(mover->unk_0[0], 1, 0);
                ov96_021EB52C(mover->unk_0[1], 1, 0);
                ov96_022123B0(work, (u8)k, (k == 0 && hit0) ? 1 : 0, pkt->moverX[k], pkt->moverState[k], self);
            } else {
                mover->unk_3F = 0;
                if (k == 1) {
                    if (hit1) {
                        ov96_021EB52C(mover->unk_0[0], 1, 1);
                    } else {
                        ov96_021EB52C(mover->unk_0[0], 1, 0);
                    }
                } else {
                    ov96_021EB52C(mover->unk_0[0], 1, 1);
                }
                if (mstate == 2) {
                    ov96_021EB52C(mover->unk_0[1], 1, 1);
                    if (mover->unk_44 != 2) {
                        PlaySE(0x8C7);
                    }
                } else {
                    ov96_021EB52C(mover->unk_0[1], 1, 0);
                }
                if (k == 0 && hit0) {
                    ov96_021EB570(mover->unk_0[0], 0xB);
                } else {
                    ov96_021EB570(mover->unk_0[0], 0xA);
                }
            }
            mover->unk_44 = mstate;
            mpos.x = pkt->moverX[k] << 12;
            mpos.y = ov96_02213F5C(pkt->moverState[k]);
            ov96_02213FF4(work, (u8)k, hit0, pkt->moverState[k]);
            ov96_021EB588(mover->unk_0[0], &mpos);
            ov96_021EB588(mover->unk_0[1], &mpos);
            if (pkt->moverState[k] >= 0xC0) {
                ov96_021EB630(mover->unk_0[0], 4);
            } else {
                ov96_021EB630(mover->unk_0[0], 0x2E);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (ov96_021EB57C(work->unk_6D4[i]) == 0) {
            ov96_021EB52C(work->unk_6E4[i], 1, 0);
        }
    }
    ov96_0221236C(course);
    ov96_0221497C(work->unk_750, ov96_02214904(work->unk_750));
    ov96_0221490C(work->unk_750, work->unk_738);
    ov96_02214490(work);
}
#endif
