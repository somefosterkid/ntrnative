#include "underground_map_transition.h"

#include <nitro.h>

#include "generated/genders.h"

#include "field/field_system.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_object.h"
#include "player_avatar.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "trainer_info.h"

#include "res/graphics/sprite_templates/underground_map_transition.h"
#include "res/graphics/sprite_templates/underground_map_transition_templates.naix"

typedef struct UGMapTransitionSpriteData {
    SpriteList *spriteList;
    SpriteResourcesHeaderList *resourceHeaders;
    SpriteResourceCollection *spriteResourceCollection[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResourceList *resourceLists[2];
    int dummy[MAX_SPRITE_RESOURCE_GEN4];
    G2dRenderer g2dRenderer;
} UGMapTransitionSpriteData;

struct UGMapTransitionAnimManager;
typedef struct UGMapTransitionAnimManager {
    void *animContext;
    void (*initAnimContextFunc)(UGMapTransitionSpriteData *spriteData, struct UGMapTransitionAnimManager *animManager);
    void (*freeAnimContextFunc)(struct UGMapTransitionAnimManager *animManager);
    int (*animateFunc)(struct UGMapTransitionAnimManager *animManager);
} UGMapTransitionAnimManager;

typedef struct UndergroundMapTransitionContext {
    FieldSystem *fieldSystem;
    UGMapTransitionSpriteData spriteData;
    UGMapTransitionAnimManager animManagers[2];
    int activeAnimCount;
    int state;
    int timer;
    BOOL *isDone;
} UndergroundMapTransitionContext;

typedef struct DescendAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int index;
} DescendAnimContext;

typedef struct AscendAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int state;
    int index;
} AscendAnimContext;

typedef struct HoleAnimContext {
    VecFx32 position;
    Sprite *sprite;
    int frames;
} HoleAnimContext;

enum UGMapTransitionAnim {
    UG_MAP_TRANSITION_ANIM_JUMP_INTO_HOLE = 0,
    UG_MAP_TRANSITION_ANIM_OPEN_HOLE,
    UG_MAP_TRANSITION_ANIM_DESCEND,
    UG_MAP_TRANSITION_ANIM_ASCEND,
    UG_MAP_TRANSITION_ANIM_EMERGE_FROM_HOLE,
    UG_MAP_TRANSITION_ANIM_CLOSE_HOLE,
};

enum UGMapTransitionAnimateResult {
    ANIMATE_RESULT_DONE = 0,
    ANIMATE_RESULT_ONGOING,
    ANIMATE_RESULT_START_FADE,
};

enum UGMapTransitionPlayerAnim {
    PLAYER_ANIM_DESCEND = 0,
    PLAYER_ANIM_ASCEND,
};

enum HoleAnim {
    HOLE_ANIM_OPEN = 0,
    HOLE_ANIM_CLOSE,
};

enum EnterStartTaskState {
    ENTER_START_STATE_INIT = 0,
    ENTER_START_STATE_INIT_ANIMS,
    ENTER_START_STATE_ANIMATE,
    ENTER_START_STATE_WAIT_FOR_FADE,
    ENTER_START_STATE_FREE,
    ENTER_START_STATE_END,
};

enum EnterArriveTaskState {
    ENTER_ARRIVE_STATE_INIT = 0,
    ENTER_ARRIVE_STATE_INIT_ANIM,
    ENTER_ARRIVE_STATE_ANIMATE,
    ENTER_ARRIVE_STATE_WAIT,
    ENTER_ARRIVE_STATE_FREE,
    ENTER_ARRIVE_STATE_END,
};

enum ExitStartTaskState {
    EXIT_START_STATE_INIT = 0,
    EXIT_START_STATE_INIT_ANIM,
    EXIT_START_STATE_WAIT,
    EXIT_START_STATE_ANIMATE,
    EXIT_START_STATE_WAIT_FOR_FADE,
    EXIT_START_STATE_FREE,
    EXIT_START_STATE_END,
};

enum ExitArriveTaskState {
    EXIT_ARRIVE_STATE_INIT = 0,
    EXIT_ARRIVE_STATE_FADE,
    EXIT_ARRIVE_STATE_WAIT_FOR_FADE,
    EXIT_ARRIVE_STATE_ANIMATE_PLAYER,
    EXIT_ARRIVE_STATE_ANIMATE_HOLE,
    EXIT_ARRIVE_STATE_FREE,
    EXIT_ARRIVE_STATE_END,
};

enum AscendState {
    ASCEND_STATE_INIT = 0,
    ASCEND_STATE_BOTTOM_SCREEN,
    ASCEND_STATE_TOP_SCREEN,
    ASCEND_STATE_TOP_SCREEN_FADE,
    ASCEND_STATE_END,
};

enum EmergeFromHoleState {
    EMERGE_FROM_HOLE_INIT = 0,
    EMERGE_FROM_HOLE_JUMP,
    EMERGE_FROM_HOLE_SPIN,
    EMERGE_FROM_HOLE_END,
};

UndergroundMapTransitionContext *UndergroundMapTransition_StartTransitionTask(SysTaskFunc func, FieldSystem *fieldSystem, NNS_G2D_VRAM_TYPE vramType);
void UndergroundMapTransition_EndTransitionTask(SysTask *sysTask, UndergroundMapTransitionContext *ctx);
void UndergroundMapTransition_InitSprites(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
void UndergroundMapTransition_FreeSpriteData(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_InitAnim(UndergroundMapTransitionContext *ctx, UGMapTransitionAnimManager *animManager, int anim);
void UndergroundMapTransition_FreeCurrentAnim(UGMapTransitionAnimManager *animManager);
void UGMapTransitionSpriteData_Init(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_LoadSpriteResources(UGMapTransitionSpriteData *spriteData, enum Gender playerGender, NNS_G2D_VRAM_TYPE vramType);
void UGMapTransitionSpriteData_Free(UGMapTransitionSpriteData *spriteData);
void UndergroundMapTransition_InitJumpIntoHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeJumpIntoHoleAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_JumpIntoHole(UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_InitOpenHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeOpenHoleAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_OpenHole(UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_InitDescendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeDescendAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_Descend(UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_InitAscendAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeAscendAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_Ascend(UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_InitEmergeFromHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeEmergeFromHoleAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_EmergeFromHole(UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_InitCloseHoleAnim(UGMapTransitionSpriteData *spriteData, UGMapTransitionAnimManager *animManager);
void UndergroundMapTransition_FreeCloseHoleAnim(UGMapTransitionAnimManager *animManager);
int UndergroundMapTransition_CloseHole(UGMapTransitionAnimManager *animManager);

extern const u8 sResdatNarcIndices[2][2];

extern const u8 sVRAMTypes[UG_MAP_TRANSITION_COUNT];

void UndergroundMapTransition_EnterStartTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_EnterArriveTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_ExitStartTask(SysTask *sysTask, void *data);

void UndergroundMapTransition_ExitArriveTask(SysTask *sysTask, void *data);

void *AllocAndReadFile(enum HeapID heapID, const char *path);

int UndergroundMapTransition_LoadSpriteResource(SpriteResourceCollection *spriteResources, SpriteResourceList **outList, const char *path)
{
    SpriteResourceTable *table = Heap_AllocAtEnd(HEAP_ID_FIELD1, SpriteResourceTable_Size());
    void *data = AllocAndReadFile(HEAP_ID_FIELD1, path);

    SpriteResourceTable_LoadFromBinary(data, table, HEAP_ID_FIELD1);
    Heap_Free(data);

    SpriteResourceList *list;
    int count;
    if (outList != NULL) {
        count = SpriteResourceTable_GetCount(table);
        *outList = SpriteResourceList_New(count, HEAP_ID_FIELD1);
        list = *outList;
    } else {
        list = NULL;
    }

    count = SpriteResourceCollection_Extend(spriteResources, table, list, HEAP_ID_FIELD1);

    SpriteResourceTable_Clear(table);
    Heap_Free(table);

    return count;
}
