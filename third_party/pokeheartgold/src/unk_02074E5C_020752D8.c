#include "global.h"
#include "link_battle_comm_state.h"

#include "unk_020379A0.h"
#include "bg_window.h"
#include "palette.h"
#include "overlay_12_field_battle_dto.h"
#include "save_palpad.h"
#include "unk_proto_wide.h"


s32 sub_02037190(void);

s32 sub_020752D8(LinkBattleCommState *arg0);

struct FieldBattleDTO;
struct SavePalPad;
void sub_0207530C(int param0, int param1, void *param2, void *commState);

s32 sub_020752D8(LinkBattleCommState *arg0) {
    if (sub_02037190() != 0x108) {
        return 0;
    }
    if (sub_02037B38(0x38U) == 0) {
        return 0;
    }
    return sub_02036FD8(0x21, arg0->sendBuffer, 0x3E8);
}

void sub_0207530C(int param0, int param1, void *param2, void *commState) {
    LinkBattleCommState *linkBattleCommState = (LinkBattleCommState *)commState;
    linkBattleCommState->recvCount++;
}
