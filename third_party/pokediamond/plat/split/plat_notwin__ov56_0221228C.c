#include <nitro.h>

#include "bg_window.h"
#include "render_oam.h"
#include "vram_transfer.h"

typedef struct UnkStruct_ov56_0221228C {
    u8 unk_00[0xC0];
    BgConfig *unk_C0;
} UnkStruct_ov56_0221228C;

void ov56_0221228C(void *data)
{
    UnkStruct_ov56_0221228C *arg0 = data;

    Bg_RunScheduledUpdates(arg0->unk_C0);
    VramTransfer_Process();
    RenderOam_Transfer();
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
