/* ov55_021D7504: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "catching_show.h"
#include "constants/heap.h"
#include "field/field_system_decl.h"
#include "gx_layers.h"
#include "system.h"

#include "../notwin/overlay_55.h"

s32 ov55_021D74E0(void *);
void ov55_021D77D0(void *);
s32 ov55_021D781C(BgConfig *);
s32 ov55_021D7AE0(void *);

void ov55_021D7504(UnkStruct_ov55_021D7504 *arg0) {
    BgConfig *temp_r0;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    *(s32 *)0x04000000 &= 0xFFFFE0FF;
    *(s32 *)0x04001000 &= 0xFFFFE0FF;
    SetAutorepeat(4, 8);
    temp_r0 = BgConfig_New(HEAP_ID_52);
    arg0->unk_04 = temp_r0;
    CatchingShow_CalcCatchingPoints((FieldSystem *) temp_r0);
    ov55_021D781C(arg0->unk_04);
    ov55_021D7AE0(arg0);
    SetVBlankCallback(ov55_021D77D0, arg0);
    ov55_021D74E0(arg0);
}
