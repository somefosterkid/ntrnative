#include "overlay005/save_info_window.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/window.h"
#include "constants/fieldmap.h"
#include "constants/narc.h"

#include "applications/poketch/poketch_system.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay005/save_info_window.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "field_overworld_state.h"
#include "font.h"
#include "location.h"
#include "map_header.h"
#include "message_util.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "text.h"
#include "trainer_info.h"

static void FieldSystem_SaveObjectsAndLocation(FieldSystem *fieldSystem);

extern const int sSaveInfoLabels[5];

extern const int sSaveInfoValues[4];

void SaveInfo_SetValues(SaveInfo *saveInfo, const FieldSystem *fieldSystem);

void SaveInfoWindow_SetStrings(StringTemplate *strTemplate, const SaveInfo *saveInfo);

int SaveInfoWindow_Height(const SaveInfo *saveInfo);

void SaveInfoWindow_PrintText(const SaveInfoWindow *saveInfoWin);

void SaveInfoWindow_Draw(SaveInfoWindow *saveInfoWin)
{
    saveInfoWin->window = Heap_Alloc(saveInfoWin->heapID, sizeof(Window));

    Window_Add(saveInfoWin->bgConfig, saveInfoWin->window, saveInfoWin->bgLayer, 1, 1, saveInfoWin->width, saveInfoWin->height, FIELD_MESSAGE_PALETTE_INDEX, 0x27f);
    LoadStandardWindowGraphics(saveInfoWin->bgConfig, saveInfoWin->bgLayer, SAVE_INFO_WINDOW_BASE_TILE, FIELD_WINDOW_PALETTE_INDEX, STANDARD_WINDOW_SYSTEM, saveInfoWin->heapID);
    Window_FillTilemap(saveInfoWin->window, Font_GetAttribute(FONT_SYSTEM, FONTATTR_BG_COLOR));

    SaveInfoWindow_PrintText(saveInfoWin);
    Window_DrawStandardFrame(saveInfoWin->window, FALSE, SAVE_INFO_WINDOW_BASE_TILE, FIELD_WINDOW_PALETTE_INDEX);
}

void SaveInfoWindow_Erase(SaveInfoWindow *saveInfoWin)
{
    Window_EraseStandardFrame(saveInfoWin->window, FALSE);
    Window_Remove(saveInfoWin->window);
    Heap_Free(saveInfoWin->window);
}

SaveInfoWindow *SaveInfoWindow_New(FieldSystem *fieldSystem, enum HeapID heapID, u8 bgLayer)
{
    SaveInfoWindow *saveInfoWin = Heap_Alloc(heapID, sizeof(SaveInfoWindow));

    saveInfoWin->fieldSystem = fieldSystem;
    saveInfoWin->heapID = heapID;
    saveInfoWin->bgLayer = bgLayer;
    saveInfoWin->bgConfig = fieldSystem->bgConfig;
    saveInfoWin->strTemplate = StringTemplate_Default(heapID);
    saveInfoWin->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x1e3, heapID);

    SaveInfo_SetValues(&saveInfoWin->saveInfo, saveInfoWin->fieldSystem);
    SaveInfoWindow_SetStrings(saveInfoWin->strTemplate, &saveInfoWin->saveInfo);

    saveInfoWin->width = SAVE_INFO_WINDOW_WIDTH;
    saveInfoWin->height = SaveInfoWindow_Height(&saveInfoWin->saveInfo);

    return saveInfoWin;
}

void SaveInfoWindow_Free(SaveInfoWindow *saveInfoWin)
{
    MessageLoader_Free(saveInfoWin->msgLoader);
    StringTemplate_Free(saveInfoWin->strTemplate);
    Heap_Free(saveInfoWin);
}

BOOL FieldSystem_Save(FieldSystem *fieldSystem);

void FieldSystem_SaveObjectsAndLocation(FieldSystem *fieldSystem);

void FieldSystem_SaveStateIfCommunicationOff(FieldSystem *fieldSystem);
