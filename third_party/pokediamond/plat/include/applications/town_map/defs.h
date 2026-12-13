#ifndef POKEPLATINUM_APPLICATIONS_TOWN_MAP_DEFS_H
#define POKEPLATINUM_APPLICATIONS_TOWN_MAP_DEFS_H

#include "applications/town_map/main.h"

#include "bg_window.h"
#include "map_matrix.h"
#include "message.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "sys_task_manager.h"

#define TOWN_MAP_GRID_SPACING  7
#define TOWN_MAP_GRID_X_OFFSET (+25)
#define TOWN_MAP_GRID_Y_OFFSET (-34)
#define TOWN_MAP_GRID_X(x)     (TOWN_MAP_GRID_SPACING * (x) + TOWN_MAP_GRID_X_OFFSET)
#define TOWN_MAP_GRID_Y(y)     (TOWN_MAP_GRID_SPACING * (y) + TOWN_MAP_GRID_Y_OFFSET)

enum TownMapWindow {
    TOWN_MAP_WINDOW_LOCATION_NAME,
    TOWN_MAP_WINDOW_SIGNPOST_NAME_1,
    TOWN_MAP_WINDOW_SIGNPOST_NAME_2,
    TOWN_MAP_WINDOW_LOCATION_DESCRIPTION,
    TOWN_MAP_WINDOW_BOTTOM_SCREEN_HEADER,
    NUM_TOWN_MAP_WINDOWS,
};

typedef struct TownMapBlock {
    u16 x;
    u16 z;
    u16 signpostType;
    u16 signpostNARCMemberIdx;
    u16 areaDescString;
    u16 landmarkDescString;
    u16 areaDescX;
    u16 areaDescY;
    u16 landmarkDescX;
    u16 landmarkDescY;
    u16 hiddenLocationFlags;
    u16 index;
} TownMapBlock;

typedef struct TownMapBlockList {
    int count;
    TownMapBlock *entries;
} TownMapBlockList;

typedef struct TownMapFlyLocationDescriptor {
    int mapHeader;
    int unusedUnlockFirstArrivalFlag;
    u8 blockShape;
    u8 palette;
    u16 specialFlyLocationID;
    u32 spriteX;
    u32 spriteY;
} TownMapFlyLocationDescriptor;

typedef struct TownMapAppFlyLocation {
    TownMapFlyLocationDescriptor descriptor;
    BOOL isUnlocked;
    Sprite *sprite;
} TownMapAppFlyLocation;

typedef struct TownMapAppFlyLocationsManager {
    u16 count;
    u8 blinkTimer;
    u8 blinkState;
    TownMapAppFlyLocation *hovered;
    TownMapAppFlyLocation *flyLocationsList;
} TownMapAppFlyLocationsManager;

typedef struct TownMapLocationHistoryEntryWithSprite {
    int x;
    int y;
    u16 faceDirection;
    u8 index;
    u8 isSet;
    Sprite *sprite;
} TownMapLocationHistoryEntryWithSprite;

typedef struct TownMapLocationHistory {
    int entryCount;
    SysTask *sysTask;
    u16 frameCount;
    u8 currentShownIdx;
    u8 previousShownIdx;
    TownMapLocationHistoryEntryWithSprite entries[TOWN_MAP_HISTORY_LENGTH];
} TownMapLocationHistory;

typedef struct TownMapScreenScroll {
    int x;
    int y;
    int unused_08;
    int unused_0C;
} TownMapScreenScroll;

typedef struct TownMapGraphicsManager {
    int graphicsLoadStage;
    int taskState;
    int taskFrameCount;
    int unused_0C;
    u8 showingZoomedInMap;
    u8 queuedMovement;
    u8 zoomedInMapMvtDone;
    u8 zoomedMapMvtStage;
    u8 zoomedInMapTransitionStage;
    u8 unk_15_0 : 4;
    u8 signpostType : 4;
    u16 zoomedInMapMvtFrame;
    int cursorX;
    int cursorZ;
    int hoveredLocationMapHeader;
    int prevLocationMapHeader;
    Window windows[NUM_TOWN_MAP_WINDOWS];
    Window *signpostWindow;
    TownMapScreenScroll unused_7C;
    TownMapScreenScroll zoomedInMapCoords;
    TownMapAppFlyLocationsManager *flyLocations;
    TownMapBlock *hoveredBlock;
    TownMapLocationHistory locationHistory;
    Sprite *zoomBtnShockwave;
    Sprite *cursorSprite;
    Sprite *playerSprite;
    SysTask *sysTask;
} TownMapGraphicsManager;

typedef struct TownMapAppData TownMapAppData;

typedef BOOL (*TownMapAppFunc)(TownMapAppData *);

#include "../../../../layer/town_map_app_data.h"
#if defined(__MWERKS__) && !defined(__LP64__)
typedef char LAYER_CHK_TownMapAppData[(sizeof(struct TownMapAppData) == 0xE4) ? 1 : -1];   /* cl5: D/P size (ov66_021D74E0 allocs 0xE4) */
#endif

#endif // POKEPLATINUM_APPLICATIONS_TOWN_MAP_DEFS_H
