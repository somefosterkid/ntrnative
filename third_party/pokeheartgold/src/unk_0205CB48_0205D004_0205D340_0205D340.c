#include "global.h"

#include "error_handling.h"
#include "field_types_def.h"
#include "player_avatar.h"
#include "unk_0205CB48.h"




void sub_0205D340(PlayerAvatar *param_1, void *param_2, int param_3, u16 param_4, u16 param_5) {
    s32 sVar1;
    LocalMapObject *pLVar2;

    sVar1 = PlayerAvatar_GetState(param_1);
    pLVar2 = PlayerAvatar_GetMapObject(param_1);
    switch (sVar1) {
    case 0:
    case 2:
    case 3:
        sub_0205D3A8(param_1, pLVar2, param_2, param_3, param_4, param_5);
        return;
    case 1:
        sub_0205D640(param_1, pLVar2, param_2, param_3, param_4, param_5);
        return;
    default:
        GF_AssertFail();
        return;
    }
}
