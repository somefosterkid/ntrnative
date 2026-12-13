/* ov55_021D8370: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/naming_screen.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "string_gf.h"

#include "../notwin/ov55_021D7C20.h"

void OverlayManager_Delete(ApplicationManager *appMan);

s32 ov55_021D7504(void *);
s32 ov55_021D7EE4(void *);
s32 ov55_021D8044(void *);
s32 ov55_021DA27C(s32);

s32 ov55_021D8370(UnkStruct_ov55_021D8370 *arg0, s32 arg1) {
    NamingScreenArgs *temp_r1;
    s32 var_r1;

    if (ApplicationManager_Exec(arg0->unk_3D0) != 0) {
        OverlayManager_Delete(arg0->unk_3D0);
        temp_r1 = arg0->unk_00;
        if (temp_r1->returnCode == NAMING_SCREEN_CODE_OK) {
            String_Copy(arg0->unk_D4, temp_r1->textInputStr);
            var_r1 = 0xA;
        } else {
            SetScreenColorBrightness(DS_SCREEN_MAIN, 0U);
            SetScreenColorBrightness(DS_SCREEN_SUB, 0U);
            ov55_021DA27C(0);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, 0U, 6, 1, HEAP_ID_52);
            ov55_021D7504(arg0);
            ov55_021D7EE4(arg0);
            ov55_021D8044(arg0);
            ov55_021DA27C(1);
            var_r1 = 6;
        }
        arg0->unk_3B0 = var_r1;
        NamingScreenArgs_Free(arg0->unk_00);
    }
    return arg1;
}
