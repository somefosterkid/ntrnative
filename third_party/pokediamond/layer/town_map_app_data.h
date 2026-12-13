#ifndef LAYER_TOWN_MAP_APP_DATA_H
#define LAYER_TOWN_MAP_APP_DATA_H

#include <nitro/types.h>
#include "heap_id.h"

/* D/P's Town Map app data: TownMap_Init allocs and clears 0xE4 bytes; the layout (and Platinum's field names, R1) is Platinum's.
 * (The 0x140-byte struct field_move.c / scrcmd.c alloc is TownMapContext, layer/town_map_context.h.) */
struct TownMapAppData {
    /* 0x00 */ u8 mode;
    /* 0x01 */ u8 padding_01;
    /* 0x02 */ u16 unlockedHiddenLocations;
    /* 0x04 */ enum HeapID heapID;
    /* 0x08 */ int mainAppState;
    /* 0x0C */ int appResInitState;
    /* 0x10 */ int unused_10;
    /* 0x14 */ int dummy_14;
    /* 0x18 */ int initialCursorX;
    /* 0x1C */ int initialCursorZ;
    /* 0x20 */ int playerX;
    /* 0x24 */ int playerZ;
    /* 0x28 */ struct BgConfig *bgConfig;
    /* 0x2C */ struct TownMapContext *context;
    /* 0x30 */ struct MainMapMatrixData *mainMapMatrixData;
    /* 0x34 */ struct TownMapGraphicsManager *graphicsMan;
    /* 0x38 */ int (*inputHandler)(struct TownMapAppData *);
    /* 0x3C */ struct TownMapAppFlyLocationsManager *unused_3C;
    /* 0x40 */ struct TownMapBlockList *mapBlockList;
    /* 0x44 */ u8 unused_44[60]; // TownMapLocationHistoryEntry[5]
    /* 0x80 */ struct MessageLoader *locationNames;
    /* 0x84 */ struct MessageLoader *townMapStrings;
    /* 0x88 */ struct String *hoveredMapName;
    /* 0x8C */ int locationChanged;
    /* 0x90 */ int hoveredMapHeader;
    /* 0x94 */ struct TownMapBlock *hoveredMapBlock;
    /* 0x98 */ void *topScreenMapFile;
    /* 0x9C */ void *topScreenBGFile;
    /* 0xA0 */ void *hiddenLocationsBGFile;
    /* 0xA4 */ void *zoomedInBGFile;
    /* 0xA8 */ void *zoomedInMapFile;
    /* 0xAC */ void *zoomButtonStatesFile;
    /* 0xB0 */ void *zoomButtonScreenFile;
    /* 0xB4 */ void *hiddenLocationsMapFile;
    /* 0xB8 */ struct NNSG2dScreenData *fullScreenMap;
    /* 0xBC */ struct NNSG2dScreenData *fullScreenBG;
    /* 0xC0 */ struct NNSG2dScreenData *hiddenLocationsFullScreenMapGraphics;
    /* 0xC4 */ struct NNSG2dScreenData *zoomedInBG;
    /* 0xC8 */ struct NNSG2dScreenData *zoomedInMap;
    /* 0xCC */ struct NNSG2dScreenData *zoomButtonStates;
    /* 0xD0 */ struct NNSG2dScreenData *zoomButtonScreen;
    /* 0xD4 */ struct NNSG2dScreenData *hiddenLocationsZoomedInMapGraphics;
    /* 0xD8 */ struct SpriteSystem *spriteSystem;
    /* 0xDC */ struct SpriteManager *spriteMan;
    /* 0xE0 */ struct ManagedSprite *unused_E0;
};

#endif // LAYER_TOWN_MAP_APP_DATA_H
