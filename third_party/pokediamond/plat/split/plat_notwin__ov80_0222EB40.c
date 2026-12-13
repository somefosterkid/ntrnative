/* GTSMainMenu_HideLayersAndCursor: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gx_layers.h"
#include "sprite.h"

#include "../notwin/ov80_0222EB40.h"

void GTSMainMenu_HideLayersAndCursor(UnkStruct_ov80_0222EB40 *arg0) {
    GXLayers_EngineAToggleLayers(1U, 0U);
    GXLayers_EngineAToggleLayers(2U, 0U);
    GXLayers_EngineAToggleLayers(4U, 0U);
    Sprite_SetDrawFlag(arg0->unk_D5C, 0);
}
