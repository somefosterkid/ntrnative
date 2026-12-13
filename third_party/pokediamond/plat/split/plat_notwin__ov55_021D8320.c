/* ov55_021D8320: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "game_options.h"
#include "overlay_manager.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"

#include "../notwin/ov55_021D7C20.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

s32 ov55_021D778C(void *);
s32 ov55_021DA27C(s32);
void *sub_02077A84(s32, s32, s32, s32, Options *);
extern const ApplicationManagerTemplate gNamingScreenAppTemplate;

s32 ov55_021D8320(UnkStruct_ov55_021D8320 *arg0, s32 arg1) {
    if (IsScreenFadeDone() != 0) {
        ov55_021DA27C(0);
        ov55_021D778C(arg0);
        arg0->unk_00 = sub_02077A84(0x34, 7, 0, 7, Save_PlayerData_GetOptionsAddr(arg0->unk_08));
        arg0->unk_3D0 = ApplicationManager_New(&gNamingScreenAppTemplate, arg0->unk_00, HEAP_ID_52);
        arg0->unk_3B0 = 9;
    }
    return arg1;
}
