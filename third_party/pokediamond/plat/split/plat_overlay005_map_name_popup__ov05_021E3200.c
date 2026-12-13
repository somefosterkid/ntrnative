#include "overlay005/map_name_popup.h"

#include <nitro.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "map_header.h"
#include "map_header_util.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#define POPUP_WIDTH_TILES  17
#define POPUP_HEIGHT_TILES 5
#define POPUP_SIZE_TILES   (POPUP_WIDTH_TILES * POPUP_HEIGHT_TILES)

enum MapNamePopUpState {
    MAP_NAME_POPUP_STATE_END,
    MAP_NAME_POPUP_STATE_SLIDE_IN,
    MAP_NAME_POPUP_STATE_SLIDE_OUT,
    MAP_NAME_POPUP_STATE_WAIT
};

void MapNamePopUp_CreateWindow(MapNamePopUp *mapPopUp);
void MapNamePopUp_LoadAreaGfx(MapNamePopUp *mapPopUp, u8 bgLayer, u16 tileStart, u8 plttOffset, u8 unused);
void MapNamePopUp_Reset(MapNamePopUp *mapPopUp);
void MapNamePopUp_SetBgConfig(MapNamePopUp *mapPopUp, BgConfig *bgConfig);
void SysTask_MapNamePopUpWindow(SysTask *task, void *data);
void MapNamePopUp_DrawWindowFrame(MapNamePopUp *mapPopUp, s32 strWidth);
void MapNamePopUp_StartSlideOut(MapNamePopUp *mapPopUp);
void MapNamePopUp_PrintMapName(MapNamePopUp *mapPopUp, const String *string);

void MapNamePopUp_LoadPalette(void *src, u16 size, u16 offset);

void MapNamePopUp_CreateWindow(MapNamePopUp *mapPopUp);

void MapNamePopUp_LoadAreaGfx(MapNamePopUp *mapPopUp, u8 bgLayer, u16 tileStart, u8 plttOffset, u8 unused);

void MapNamePopUp_DrawWindowFrame(MapNamePopUp *mapPopUp, s32 strWidth);

void MapNamePopUp_Reset(MapNamePopUp *mapPopUp);

void MapNamePopUp_SetBgConfig(MapNamePopUp *mapPopUp, BgConfig *bgConfig);

void SysTask_MapNamePopUpWindow(SysTask *task, void *data);

void MapNamePopUp_PrintMapName(MapNamePopUp *mapPopUp, const String *string);

void MapNamePopUp_StartSlideOut(MapNamePopUp *mapPopUp)
{
    mapPopUp->state = MAP_NAME_POPUP_STATE_SLIDE_OUT;
    mapPopUp->timer = 0;
}

MapNamePopUp *MapNamePopUp_Create(BgConfig *bgConfig)
{
    MapNamePopUp *mapPopUp = Heap_Alloc(HEAP_ID_FIELD1, sizeof(MapNamePopUp));
    mapPopUp->string = String_Init(22, HEAP_ID_FIELD1);

    MapNamePopUp_SetBgConfig(mapPopUp, bgConfig);
    MapNamePopUp_CreateWindow(mapPopUp);

    mapPopUp->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x17e, HEAP_ID_FIELD1);
    return mapPopUp;
}

void MapNamePopUp_Destroy(MapNamePopUp *mapPopUp);


void MapNamePopUp_Hide(MapNamePopUp *mapPopUp);

void FieldSystem_RequestLocationName(FieldSystem *fieldSystem);
