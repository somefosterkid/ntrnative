#include "global.h"

#include "pokeathlon/pokeathlon.h"
#include "pokeathlon/pokeathlon_save.h"

#include "error_handling.h"
#include "heap.h"
#include "message_format.h"
#include "sound.h"
#include "sound_02004A44.h"
#include "sprite_system.h"
#include "sys_task_api.h"
#include "unk_02005D10.h"
#include "overlay_96_app_021ed1d0.h"
#include "overlay_96_text_box.h"

BOOL ov96_021EBB64(PokeathlonCourseData *course, u8 *unused);

// Asm-only on the DS (asm/overlay_96_021EB6A8_021EBB64.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021ECBFC(Ov96PlayerSlot *slots);
s32 ov96_021ECC14(Ov96PlayerSlot *slots);
void ov96_021ED0C8(struct Ov96FallSprites *fall);
s32 ov96_021EE440(PokeathlonCourseData *course);
u32 ov96_021EE580(PokeathlonCourseData *course);
u32 ov96_021EE830(Ov96TextBox *box);
u32 ov96_021EEA80(Ov96TextBox *box);
MessageFormat *ov96_021EE97C(Ov96TextBox *box);
void ov96_021EE8CC(Ov96TextBox *box, s32 msg);
void ov96_021EE944(Ov96TextBox *box);
void ov96_021ECC38(Ov96PlayerSlot *slots, s32 idx, s32 value);
u8 ov96_021ED6F8(PokeathlonCourseData *course, s32 idx);
void ov96_021ED578(PokeathlonCourseData *course, s32 idx, s32 value);
s32 ov96_021ED728(PokeathlonCourseData *course, s32 idx, u8 round);
u32 ov96_021ED5E0(PokeathlonCourseData *course);
u32 ov96_021ED754(PokeathlonCourseData *course);
u32 ov96_021ED78C(PokeathlonCourseData *course);
u32 ov96_021ED7C4(PokeathlonCourseData *course);
int ov96_021ED748(void);
int ov96_021ED74C(void);
int ov96_021ED750(void);
s32 ov96_021ED618(PokeathlonCourseData *course, s32 a, s32 b);
s32 ov96_021ED660(PokeathlonCourseData *course, s32 a, s32 b);
s32 ov96_021ED6A8(PokeathlonCourseData *course, s32 a, s32 b);
s32 ov96_021EDDA4(PokeathlonCourseData *course, s32 (*check)(PokeathlonCourseData *, s32, s32), u32 arg2);
u8 ov96_021EDCB4(PokeathlonCourseData *course);
void ov96_021ED7FC(PokeathlonCourseData *course, u8 *counts);
void ov96_021ECC7C(Ov96PlayerSlot *slots, Ov96RankEntry *rank, u8 *counts);
s32 ov96_021ECC4C(Ov96PlayerSlot *slots, s32 idx);
void ov96_021EDF3C(MessageFormat *fmt, s32 num, u32 numDigits, u32 idx);
void ov96_021EDE64(PokeathlonCourseData *course, Ov96PlayerSlot *slots);
void ov96_021EC458(BgConfig *bgConfig, enum HeapID heapID);
void ov96_021ECA70(PokeathlonCourseData *course, s32 idx);
void ov96_021ECB38(ManagedSprite **sprites, PokeathlonCourseData *course, u32 idx, s32 anim, s32 heapID);
void ov96_021EE290(Ov96RankEntry *rank);
u32 ov96_021EDC38(u32 courseId, s32 which);
s32 ov96_021EC2E0(Ov96App_021ED1D0 *work);
void ov96_021ED158(struct Ov96FallSprites *fall, s32 flag);

BOOL ov96_021EBB64(PokeathlonCourseData *course, u8 *unused) {
    Ov96App_021ED1D0 *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    MessageFormat *msg;
    s32 action;
    s32 busy;
    s32 i;
    u8 counts[4];
    u32 top;
    PokeathlonSave *save;
    u32 courseId;

    busy = 0;
    ov96_021ECBFC(work->playerSlots);
    ov96_021ED0C8(work->unk_90);
    if (PokeathlonCourse_GetMode(course) == 1) {
        busy = ov96_021EE440(course);
    }
    ov96_021EE830(work->textBox);
    if (ov96_021EEA80(work->textBox) != 0 || busy != 0) {
        return FALSE;
    }
    msg = ov96_021EE97C(work->textBox);
    action = -1;
    switch (work->state) {
    case 0:
        action = 3;
        work->state = 1;
        break;
    case 1:
        action = 4;
        work->state = 2;
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            ov96_021ECC38(work->playerSlots, i, ov96_021ED6F8(course, i));
        }
        work->state = 3;
        // fallthrough
    case 3:
        if (work->playerIdx >= 4) {
            work->playerIdx = 0;
            action = 6;
            work->state = 4;
        } else {
            action = 5;
            ov96_021ED578(course, work->playerIdx, ov96_021ED6F8(course, work->playerIdx));
            work->playerIdx = work->playerIdx + 1;
        }
        break;
    case 4:
        if (ov96_021ED5E0(course) != 0) {
            action = 7;
            work->state = 5;
        } else {
            action = 9;
            work->state = 6;
        }
        break;
    case 5:
        if (ov96_021EC2E0(work) == 0) {
            if (work->counter >= ov96_021ED754(course)) {
                work->playerIdx = 0;
                work->monIdx = 0;
                work->counter = 0;
                action = 0xA;
                work->state = 6;
            } else if (ov96_021EDDA4(course, ov96_021ED618, ov96_021ED748()) != 0) {
                action = 8;
            }
        }
        break;
    case 6:
        action = 0xB;
        work->state = 7;
        break;
    case 7:
        if (ov96_021EC2E0(work) == 0) {
            if (work->counter >= ov96_021ED78C(course)) {
                work->playerIdx = 0;
                work->monIdx = 0;
                work->counter = 0;
                action = 0xA;
                work->state = 8;
            } else if (ov96_021EDDA4(course, ov96_021ED660, ov96_021ED74C()) != 0) {
                action = 0xC;
            }
        }
        break;
    case 8:
        if (ov96_021EDCB4(course) != 4) {
            action = 0xE;
            work->state = 9;
        } else {
            work->state = 0xB;
        }
        break;
    case 9:
        action = ov96_021EDCB4(course);
        action += 0xF;
        work->state = 0xA;
        break;
    case 10:
        if (ov96_021EC2E0(work) == 0) {
            if (work->counter >= ov96_021ED7C4(course)) {
                work->playerIdx = 0;
                work->monIdx = 0;
                work->counter = 0;
                action = 0x15;
                work->state = 0xB;
            } else if (ov96_021EDDA4(course, ov96_021ED6A8, ov96_021ED750()) != 0) {
                action = 0x14;
            }
        }
        break;
    case 11:
        action = 0x16;
        work->state = 0xC;
        StopBGM(GF_GetCurrentPlayingBGM(), 0x10);
        PlaySE(0x6EEU);
        break;
    case 12:
        if (ov96_021ECC14(work->playerSlots) != 0) {
            if (work->timer++ > 0x1E) {
                u32 maxRounds = (PokeathlonCourse_GetMode(course) == 0) ? 3 : 4;

                work->timer = 0;
                if (work->counter >= maxRounds) {
                    work->counter = 0;
                    work->state = 0xD;
                } else {
                    action = 0x17;
                    ov96_021EDF3C(msg, work->counter + 1, 1, 0);
                    for (i = 0; i < 4; i++) {
                        ov96_021ECC38(work->playerSlots, i, ov96_021ED728(course, i, work->counter));
                    }
                    work->counter = work->counter + 1;
                }
            }
        }
        break;
    case 13:
        ov96_021ED7FC(course, counts);
        ov96_021ECC7C(work->playerSlots, work->rank, counts);
        if (work->rank[0].rank == work->rank[1].rank) {
            work->state = 0xE;
        } else {
            work->state = 0xF;
        }
        break;
    case 14:
        ov96_021EE290(work->rank);
        work->state = 0xF;
        break;
    case 15:
        action = 0x19;
        ov96_021EDF3C(msg, ov96_021ECC4C(work->playerSlots, (u8)work->rank[0].idx), 3, 0);
        ov96_021EDE64(course, work->playerSlots);
        work->state = 0x10;
        break;
    case 16:
        ov96_021EC458(work->bgConfig, work->heapId);
        work->state = 0x11;
        // fallthrough
    case 17:
        action = 0x1A;
        top = work->rank[0].idx;
        BufferPlayersName(msg, 0U, PokeathlonCourse_GetPlayerProfileFromData(course, top));
        ov96_021ECA70(course, (u8)top);
        ov96_021ED158(work->unk_90, 1);
        ov96_021ECB38(work->sprites, course, top, 2, work->heapId);
        ManagedSprite_SetAnim(work->sprites[top], 1);
        StopSE(0x6EEU, 0);
        PlaySE(0x8E2U);
        PlaySE(0x8E0U);
        PlayBGM(0x476U);
        if (work->courseId == 0xA) {
            work->state = 0x16;
        } else {
            work->state = 0x12;
        }
        break;
    case 22:
        action = 0x1E;
        BufferPokeathlonCourseName(msg, 0U, work->courseId);
        work->state = 0x14;
        break;
    case 18:
        action = 0x1B;
        BufferPlayersName(msg, 0U, PokeathlonCourse_GetPlayerProfileFromData(course, work->rank[0].idx));
        ManagedSprite_SetDrawFlag(work->sprites[24], 1);
        BufferPokeathlonMedalName(msg, 1U, ov96_021EDC38(work->courseId, 0));
        if (work->courseId >= 5U) {
            action = 0x1C;
            ManagedSprite_SetDrawFlag(work->sprites[25], 1);
            BufferPokeathlonMedalName(msg, 2U, ov96_021EDC38(work->courseId, 1));
        }
        work->state = 0x13;
        break;
    case 19:
        courseId = work->courseId;
        if (PokeathlonCourse_GetMode(course) == 0) {
            top = work->rank[0].idx;
            if (top == ov96_021E5F24(course)) {
                if (top != 0) {
                    GF_AssertFail();
                }
                save = PokeathlonSave_dummy2(Save_Pokeathlon_Get(PokeathlonCourse_GetSaveData(course)));
                if (*(u16 *)&save->unk_0[0x2C * courseId + 6] < ov96_021ECC4C(work->playerSlots, (u8)work->rank[0].idx)) {
                    action = 0x1D;
                    BufferPlayersName(msg, 0U, PokeathlonCourse_GetPlayerProfileFromData(course, work->rank[0].idx));
                    BufferPokeathlonCourseName(msg, 1U, courseId);
                }
                work->state = 0x14;
                break;
            }
        }
        action = 0x1E;
        BufferPokeathlonCourseName(msg, 0U, courseId);
        work->state = 0x14;
        break;
    case 20:
        action = 0x1F;
        StopSE(0x8E2U, 0x78);
        work->unk_B8 = 1;
        work->state = 0x15;
        break;
    case 21:
        if (PokeathlonCourse_GetMode(course) == 0 || ov96_021EE580(course) != 0) {
            if (ov96_021EC2E0(work) != 0) {
                Heap_Free(work->cryTaskData);
                SysTask_Destroy(work->cryTask);
            }
            ov96_021EE944(work->textBox);
            PokeathlonCourse_SetStateField07(course, 2U);
            return FALSE;
        }
        break;
    default:
        GF_AssertFail();
        break;
    }
    if (action != -1) {
        ov96_021EE8CC(work->textBox, action);
        work->step = work->step + 1;
    }
    return FALSE;
}
#endif
