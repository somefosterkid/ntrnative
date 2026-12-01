#include "global.h"
#include "link_battle_comm_state.h"

#include "bg_window.h"
#include "overlay_12_022378C0.h"
#include "palette.h"
#include "vram_transfer_manager.h"
#include "overlay_12_field_battle_dto.h"
#include "save_palpad.h"

struct FieldBattleDTO;

struct SavePalPad;

void ov12_022397E4(void *commState) {
    LinkBattleCommState *linkBattleCommState = commState;

    PaletteData_PushTransparentBuffers(linkBattleCommState->paletteData);
    GF_RunVramTransferTasks();
    DoScheduledBgGpuUpdates(linkBattleCommState->bgConfig);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
