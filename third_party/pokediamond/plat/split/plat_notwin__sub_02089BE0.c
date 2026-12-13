/* sub_02089BE0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (Platinum sub_0209A544 (unk_0209A2C4.c, struct UnkStruct_0209A3D0) with the D/P save-status switch; dpjob MATCH draft), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "inlines.h"
#include "menu.h"
#include "message.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"

#include "../notwin/sub_02089BE0.h"

#include "bg_window.h"
#include "menu.h"
#include "message.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"
int sub_02022800(SaveData *saveData);
BOOL sub_02089CCC(UnkStruct_0209A3D0 *param0, u32 param1, int param2, int param3);

BOOL sub_02089BE0(UnkStruct_0209A3D0 *param0)
{
    BOOL v0 = FALSE;

    switch (param0->unk_04) {
    case 0:
        switch (sub_02022800(param0->saveData)) {
        case 0:
        case 1:
            param0->unk_04 = 5;
            break;
        case 2:
            param0->unk_08 = 0;
            param0->unk_04 = 1;
            break;
        case 3:
            param0->unk_08 = 1;
            param0->unk_04 = 1;
            break;
        }
        break;
    case 1:
        BG_SetMaskColor(BG_LAYER_MAIN_0, 0x6C21);
        BG_SetMaskColor(BG_LAYER_SUB_0, 0x6C21);
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, 0, 6, 1, param0->heapID);
        param0->unk_04 = 2;
        break;
    case 2:
        if (IsPaletteFadeFinished() == TRUE) {
            param0->unk_04 = 3;
        }
        break;
    case 3:
        if (sub_02089CCC(param0, param0->unk_08, 0, 4) == TRUE) {
            BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, 0, 6, 1, param0->heapID);
            param0->unk_04 = 4;
        }
        break;
    case 4:
        if (IsPaletteFadeFinished() == TRUE) {
            BG_SetMaskColor(BG_LAYER_MAIN_0, 0);
            BG_SetMaskColor(BG_LAYER_SUB_0, 0);
            param0->unk_04 = 5;
        }
        break;
    case 5:
        v0 = TRUE;
        break;
    }

    return v0;
}
