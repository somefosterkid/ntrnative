#include "global.h"

#include "constants/heap.h"

#include "link_battle_comm_state.h"
#include "overlay_12_field_battle_dto.h"
#include "save_palpad.h"
#include "unk_02035900.h"

void sub_020755B4(s32 param0, s32 param1, void *param2, LinkBattleCommState *commState);

int sub_020755E4(void);

void sub_020755B4(s32 param0, s32 param1, void *param2, LinkBattleCommState *commState) {
    if (param0 != sub_0203769C()) {
        SavePalPad_Merge(commState->dto->palPad, (SavePalPad *)param2, 1, HEAP_ID_BATTLE);
    }
    commState->recvCount = (u8)(commState->recvCount + 1);
}

int sub_020755E4(void) {
    return 136;
}
