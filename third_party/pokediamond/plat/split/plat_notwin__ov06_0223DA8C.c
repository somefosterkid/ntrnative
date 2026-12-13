/* Shop_SetBgPriorities: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "gx_layers.h"
#include "wifi_battle_tower/http.h"

#include "../notwin/ov06_0223D9E8.h"

s32 GfGfx_EngineAGetPlanes(void);

void Shop_SetBgPriorities(UnkStruct_ov06_0223DA8C *arg0) {
    arg0->unk_238 = GfGfx_EngineAGetPlanes();
    arg0->unk_234 = Bg_GetPriority(arg0->unk_00, 0U);
    arg0->unk_235 = Bg_GetPriority(arg0->unk_00, 1U);
    arg0->unk_236 = Bg_GetPriority(arg0->unk_00, 2U);
    arg0->unk_237 = Bg_GetPriority(arg0->unk_00, 3U);
    Bg_SetPriority(0U, 3U);
    Bg_SetPriority(1U, 2U);
    Bg_SetPriority(2U, 1U);
    Bg_SetPriority(3U, 0U);
    GXLayers_EngineAToggleLayers(0U, 1U);
    GXLayers_EngineAToggleLayers(1U, 1U);
    GXLayers_EngineAToggleLayers(2U, 1U);
    GXLayers_EngineAToggleLayers(3U, 1U);
}
