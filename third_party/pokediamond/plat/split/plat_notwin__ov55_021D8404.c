/* ov55_021D8404: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "game_options.h"
#include "overlay_manager.h"
#include "save_player.h"
#include "savedata.h"

#include "../notwin/ov55_021D7C20.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

void *sub_02077A84(s32, s32, s32, s32, Options *);
extern const ApplicationManagerTemplate gNamingScreenAppTemplate;

s32 ov55_021D8404(UnkStruct_ov55_021D8404 *arg0, s32 arg1) {
    arg0->unk_00 = sub_02077A84(0x34, 4, 0, 0xC, Save_PlayerData_GetOptionsAddr(arg0->unk_08));
    arg0->unk_3D0 = ApplicationManager_New(&gNamingScreenAppTemplate, arg0->unk_00, HEAP_ID_52);
    arg0->unk_3B0 = 0xB;
    return arg1;
}
