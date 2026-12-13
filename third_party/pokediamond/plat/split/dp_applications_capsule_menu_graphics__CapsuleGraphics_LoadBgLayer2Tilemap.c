#include "applications/capsule_menu/graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/manager.h"

#include "ball_seal_info.h"
#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "text.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define SEAL_COUNT_TEXT_XOFFSET 7
void CapsuleGraphics_LoadBgLayer2Tilemap(CapsuleAppManager *appMan)
{
    enum NarcID narcID = NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA;
    int narcTileIdx = 268;
    int narcTilemapIdx = 284;
    int narcMemberIdx = 288;
    int bgLayer = 2;

    Graphics_LoadTilesToBgLayer(narcID, narcTileIdx, appMan->graphicsMan.bgConfig, bgLayer, 0, 0, TRUE, HEAP_ID_53);
    GfGfxLoader_LoadScrnData(narcID, narcTilemapIdx, appMan->graphicsMan.bgConfig, bgLayer, 0, 0, TRUE, HEAP_ID_53);
    PaletteData_LoadBufferFromFileStart(appMan->graphicsMan.paletteData, narcID, narcMemberIdx, HEAP_ID_53, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 2, 0);

    narcTileIdx = 269;
    narcTilemapIdx = 285;
    bgLayer = 3;

    Graphics_LoadTilesToBgLayer(narcID, narcTileIdx, appMan->graphicsMan.bgConfig, bgLayer, 0, 0, TRUE, HEAP_ID_53);
    GfGfxLoader_LoadScrnData(narcID, narcTilemapIdx, appMan->graphicsMan.bgConfig, bgLayer, 0, 0, TRUE, HEAP_ID_53);
}
