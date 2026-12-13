#ifndef DP_NOTWIN_POKETCH_MARKING_MAP_DP_H
#define DP_NOTWIN_POKETCH_MARKING_MAP_DP_H

/* D/P Marking Map Poketch app: like Platinum's marking_map, but D/P has 3
 * roaming slots (Platinum's ROAMING_SLOT_MAX is larger), so the map data,
 * graphics and app structs are smaller (app 0x78, graphics 0x74). */

#include "struct_defs/special_encounter.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "poketch.h"
#include "sys_task_manager.h"

#define DP_MARKING_MAP_TASK_SLOTS     4
#define DP_NUM_MARKING_MAP_ICONS      6
#define DP_MARKING_MAP_HIDDEN_LOCS    4
#define DP_MARKING_MAP_ROAMING_SLOTS  3

typedef struct MarkingMapDataDP {
    int playerX;
    int playerY;
    BOOL positionsUpdated;
    struct {
        u8 x;
        u8 y;
        u8 priority;
        u8 isMoving;
    } markers[DP_NUM_MARKING_MAP_ICONS];
    int activeMarker;
    BOOL markerMoving;
    BOOL showHiddenLocation[DP_MARKING_MAP_HIDDEN_LOCS];
    struct {
        BOOL isActive;
        u32 mapID;
    } roamerData[DP_MARKING_MAP_ROAMING_SLOTS];
} MarkingMapDataDP;

typedef struct MarkingMapGraphicsDP {
    const MarkingMapDataDP *mapData;
    BgConfig *bgConfig;
    u32 activeTasks[POKETCH_TASK_SLOT_BASE + DP_MARKING_MAP_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *markerSprites[DP_NUM_MARKING_MAP_ICONS];
    PoketchAnimation_AnimatedSpriteData *hiddenLocationSprites[DP_MARKING_MAP_HIDDEN_LOCS];
    PoketchAnimation_AnimatedSpriteData *roamerSprites[DP_MARKING_MAP_ROAMING_SLOTS];
    PoketchAnimation_AnimatedSpriteData *playerCursorSprite;
    PoketchAnimation_SpriteData animData;
    SysTask *updateTask;
} MarkingMapGraphicsDP;

typedef struct PoketchMarkingMapDP {
    u8 state;
    u8 subState;
    u8 shouldExit;
    MarkingMapDataDP mapData;
    MarkingMapGraphicsDP *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    Roamer *roamers[DP_MARKING_MAP_ROAMING_SLOTS];
    u8 markerOrder[DP_NUM_MARKING_MAP_ICONS];
    u8 roamerLookups;
} PoketchMarkingMapDP;

/* graphics.c (Platinum names; D/P link names come from the names header) */
BOOL PoketchMarkingMapGraphics_New(MarkingMapGraphicsDP **dest, const MarkingMapDataDP *mapData, BgConfig *bgConfig);
void PoketchMarkingMapGraphics_Free(MarkingMapGraphicsDP *graphics);
void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphicsDP *graphics, u32 taskID);
BOOL PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphicsDP *graphics);

#endif /* DP_NOTWIN_POKETCH_MARKING_MAP_DP_H */
