/* ov73_021D7C9C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum ov83 source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "bg_window.h"
#include "constants/colors.h"
#include "error_handling.h"
#include "generated/fade_types.h"
#include "gx_layers.h"
#include "inlines.h"
#include "nitro/gx/gx.h"
#include "nitro/pad/common/pad.h"
#include "poffin.h"
#include "savedata.h"
#include "screen_fade.h"
#include "software_sprite.h"
#include "sound_playback.h"
#include "system.h"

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

int ov73_021D7C9C(UnkStruct_ov73_021D7AAC_2 *param0, UnkStruct_ov73_021D7AAC_1 *param1, int *param2)
{
    u32 v0;
    BOOL v1;

    switch (*param2) {
    case 0:
        ov73_021DA730(param1->unk_63C, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);

        param1->unk_2B8 = 0;

        ov73_021DB20C(param1->unk_1410, 128, 144, param1->unk_1490, param1->unk_00);
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, param1->unk_00);
        (*param2)++;
        break;
    case 1:
        if (IsScreenFadeDone()) {
            (*param2)++;
            param1->unk_1C = (30 * 1);
        }
        break;
    case 2:
        param1->unk_1C--;

        if (param1->unk_1C < 0) {
            ov73_021DA730(param1->unk_63C, 1);
            Sound_PlayEffect(1731);
            (*param2)++;
            param1->unk_1C = (30 * 1);
        }
        break;
    case 3:
        param1->unk_1C--;

        if (param1->unk_1C < 0) {
            ov73_021DA730(param1->unk_63C, 2);
            ov73_021DB260(param1->unk_1410);
            Sound_PlayEffect(1731);
            (*param2)++;
            param1->unk_1C = (30 * 20);
        }
        break;
    case 4:
        param1->unk_1C--;

        if ((param1->unk_1C < 0) || (gSystem.touchPressed) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            (*param2)++;
            break;
        }

        ov73_021DB260(param1->unk_1410);
        break;
    case 5:
        ov73_021DB24C(param1->unk_1410);
        ov73_021DA754(param1->unk_63C);
        ov73_021D8590(param0, param1->unk_152C, param1->unk_1420);
        ov73_021DA770(param1->unk_63C, 0);
        param1->unk_1C = (30 * 5);
        (*param2)++;
        break;
    case 6:
        param1->unk_1C--;

        if ((gSystem.touchPressed) || (param1->unk_1C < 0) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            (*param2)++;
        }
        break;
    case 7:
        ov73_021DA770(param1->unk_63C, 1);
        ov73_021DB28C(param1->unk_1418);
        (*param2)++;
        break;
    case 8:
        v0 = ov73_021DB2B8(param1->unk_1418);

        if (v0 == 1 || v0 == 2) {
            if (v0 == 1) {
                if (PoffinCase_CountFilledSlots(param0->unk_10->unk_08) >= 100) {
                    ov73_021DA770(param1->unk_63C, 2);
                    (*param2) = 10;
                    param1->unk_1C = (30 * 5);
                    break;
                }

                if (Bag_HasItemsInPocket(param0->unk_10->unk_14, 4) == FALSE) {
                    ov73_021DA770(param1->unk_63C, 5);
                    (*param2) = 10;
                    param1->unk_1C = (30 * 5);
                    break;
                }

                (*param2) = 9;
            } else {
                (*param2) = 11;
            }

            if (param1->unk_1420 > 1) {
                ov73_021DA770(param1->unk_63C, 6);
            }
        }
        break;
    case 9:
        param1->unk_350 = 1;
        v1 = ov73_021D90D0(30, &param1->unk_350, ov73_021D9080(), param1->unk_1424);

        if (v1 == 0) {
            ErrorHandling_AssertFail();
        }

        return param1->unk_0C + 1;
    case 10:
        param1->unk_1C--;

        if ((gSystem.touchPressed) || (param1->unk_1C < 0) || (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            if (param1->unk_1420 > 1) {
                ov73_021DA770(param1->unk_63C, 6);
            }
            (*param2) = 11;
        }
        break;
    case 11:
        param1->unk_350 = 0;
        v1 = ov73_021D90D0(30, &param1->unk_350, ov73_021D9080(), param1->unk_1424);

        if (v1 == 0) {
            ErrorHandling_AssertFail();
        }

        return param1->unk_0C + 1;
    default:
        ErrorHandling_AssertFail();
        break;
    }

    return param1->unk_0C;
}
