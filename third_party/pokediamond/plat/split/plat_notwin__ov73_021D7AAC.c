/* ov73_021D7AAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum ov83 source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "bg_window.h"
#include "constants/colors.h"
#include "error_handling.h"
#include "game_records.h"
#include "generated/fade_types.h"
#include "heap.h"
#include "inlines.h"
#include "poffin.h"
#include "savedata.h"
#include "screen_fade.h"
#include "software_sprite.h"
#include "sound_playback.h"

#include "../notwin/ov73_021D7AAC.h"

void ov73_021DA884(void *, void *);
void ov73_021DA4AC(void *);
void ov73_021DAEAC(void *, int);
void ov73_021D9E24(void *);
BOOL ov73_021D9E6C(void *);
void ov73_021D9FC0(void *, int, int);
void ov73_021DA730(void *, int);
void ov73_021DA754(void *);
void ov73_021DA770(void *, int);
void ov73_021D8590(UnkStruct_ov73_021D7AAC_2 *, s32, s32);
void ov73_021DB20C(void *, int, int, u8, s32);
void ov73_021DB24C(void *);
void ov73_021DB260(void *);
void ov73_021DB28C(void *);
u32 ov73_021DB2B8(void *);
BOOL ov73_021D910C(s32);
BOOL ov73_021D90D0(int, void *, u32, s32);
u32 ov73_021D9080(void);
u32 ov73_021D9090(void);
void ov73_021DBA24(void *, Poffin *, void *, s32, s32);
void ov73_021DBBFC(void *, void *, s32);

int ov73_021D7AAC(UnkStruct_ov73_021D7AAC_2 *param0, UnkStruct_ov73_021D7AAC_1 *param1, int *param2)
{
    Poffin *v0;
    BOOL v1;

    ov73_021DA884(param1->unk_670, param1->unk_142C);

    switch (*param2) {
    case 0:
        ov73_021DA4AC(param1->unk_63C);
        ov73_021DAEAC(param1->unk_A84, 0);
        ov73_021DAEAC(param1->unk_A84, 1);
        ov73_021DAEAC(param1->unk_A84, 2);
        ov73_021DAEAC(param1->unk_A84, 3);
        ov73_021D9E24(param1->unk_58C);

        Sound_StopEffect(1722, 0);
        Sound_StopEffect(1723, 0);
        Sound_StopEffect(1727, 0);
        Sound_StopEffect(1729, 0);
        Sound_PlayEffect(1730);

        ov73_021D9FC0(param1->unk_5A4, 0, 0);
        ov73_021D9FC0(param1->unk_5A4, 1, 0);
        ov73_021D9FC0(param1->unk_5A4, 2, 0);
        (*param2)++;
        break;
    case 1:
        if (ov73_021D9E6C(param1->unk_58C) == 0) {
            break;
        }

        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, param1->unk_00);
        (*param2)++;
        break;
    case 2:
        if (IsScreenFadeDone()) {
            (*param2)++;
        }
        break;
    case 3: {
        GameRecords *v2 = SaveData_GetGameRecords(param0->unk_10->unk_0C);

        if (param1->unk_1428 == 0) {
            GameRecords_IncrementTrainerScore(v2, 12);
        } else {
            GameRecords_IncrementTrainerScore(v2, 18);
        }
    }

        if (ov73_021D910C(param1->unk_1424) == 0) {
            v0 = Poffin_New(param1->unk_00);
            ov73_021DBA24(param1->unk_2E8, v0, param1->unk_142C, param1->unk_1420, param1->unk_00);
            v1 = ov73_021D90D0(28, v0, Poffin_SizeOf(), param1->unk_1424);

            if (v1 == 0) {
                ErrorHandling_AssertFail();
            }

            Heap_Free(v0);
        }

        (*param2)++;
        break;
    case 4:
        if (ov73_021D910C(param1->unk_1424) == 0) {
            ov73_021DBBFC(param1->unk_2E8, param1->unk_142C, param1->unk_1420);
            v1 = ov73_021D90D0(27, param1->unk_144C, ov73_021D9090(), param1->unk_1424);

            if (v1 == 0) {
                ErrorHandling_AssertFail();
            }
        }

        return param1->unk_0C + 1;
    default:
        ErrorHandling_AssertFail();
        break;
    }

    return param1->unk_0C;
}
