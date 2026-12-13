/* InitDefaultAppResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/town_map/defs.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "inlines.h"
#include "map_matrix.h"
#include "message.h"
#include "nitro/gx/gx.h"
#include "string_gf.h"
#include "system.h"
#include "touch_pad.h"

#include "../notwin/ov66_021D7628.h"

extern const UnkStruct_InitDefaultAppResources_2 ov66_021D95D8[];
extern const u8 ov66_021D9AA0[];
void ov66_021D7608(void);
void InitBGLayers(TownMapAppData *appData, BgConfig *bgConfig);
void LoadBGGraphics(TownMapAppData *appData);
void TownMapAppVBlankCB(void *appData);
void TownMap_InitSpriteSystem(TownMapAppData *appData);
TownMapBlockList *TownMap_ReadBlocks(const u8 *path, enum HeapID heapID);

BOOL InitDefaultAppResources(TownMapAppData *appData)
{
    switch (appData->appResInitState) {
    case 0:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineAPlanes();
        GXLayers_DisableEngineBPlanes();
        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        if (appData->context->playerX == 0 && appData->context->playerZ == 0) {
            appData->playerX = 3;
            appData->playerZ = 27;
        } else {
            appData->playerX = appData->context->playerX / 32;
            appData->playerZ = appData->context->playerZ / 32;
        }

        appData->initialCursorX = appData->playerX;
        appData->initialCursorZ = appData->playerZ;
        appData->locationNames = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 382, appData->heapID);
        appData->townMapStrings = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 556, appData->heapID);
        appData->hoveredMapName = String_Init(22, appData->heapID);
        appData->mainMapMatrixData = MainMapMatrixData_Load(appData->heapID);
        appData->mapBlockList = TownMap_ReadBlocks(ov66_021D9AA0, appData->heapID);
        break;
    case 1:
        ov66_021D7608();
        appData->bgConfig = BgConfig_New(appData->heapID);
        InitBGLayers(appData, appData->bgConfig);
        LoadBGGraphics(appData);
        EnableTouchPad();
        InitializeTouchPad(4);
        TownMap_InitSpriteSystem(appData);
        break;
    case 2:
        SetVBlankCallback(TownMapAppVBlankCB, appData);
        appData->inputHandler = ov66_021D95D8[appData->mode].unk_00;
        appData->appResInitState = 0;
        return TRUE;
    }

    appData->appResInitState++;
    return FALSE;
}
