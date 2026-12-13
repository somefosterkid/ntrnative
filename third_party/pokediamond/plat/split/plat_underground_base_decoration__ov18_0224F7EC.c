#include "underground/base_decoration.h"

#include <nitro.h>
#include <string.h>

#include "generated/goods.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/ov5_021EAFA4.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/struct_ov6_0223E6EC.h"
#include "underground/decoration_menu.h"
#include "underground/secret_bases.h"

#include "easy3d.h"
#include "field_task.h"
#include "goods.h"
#include "heap.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "text.h"
#include "underground.h"

#include "res/text/bank/underground_base_decoration.h"

typedef struct PropBlinkContext {
    int propIndex;
    int timer;
    int interval;
    BOOL hidden;
    BOOL active;
} PropBlinkContext;

typedef struct PositionRect {
    int minX;
    int minZ;
    int maxX;
    int maxZ;
} PositionRect;

typedef struct DecorationGood {
    PositionRect position;
    int propIndex;
    enum Good goodID;
    int width;
    int depth;
} DecorationGood;

typedef struct MovedGood {
    int index;
    VecFx32 propPosition;
    DecorationGood data;
} MovedGood;

typedef struct BaseGoodSlot {
    BOOL active;
    DecorationGood good;
} BaseGoodSlot;

typedef struct DecorateCursor {
    NNSG3dRenderObj renderObj;
    NNSG3dResFileHeader *modelFile;
    VecFx32 modelPosition;
    int x;
    int z;
    BOOL visible;
} DecorateCursor;

typedef struct DecorationTouchInput {
    int x;
    int y;
    BOOL active;
} DecorationTouchInput;

typedef struct BaseDecorationContext {
    int state;
    int subState;
    int printerID;
    MovedGood movedGood;
    DecorationGood heldGood;
    BaseGoodSlot goodSlots[MAX_SECRET_BASE_GOODS];
    PropBlinkContext propBlinkCtx;
    DecorationTouchInput touchInput;
    DecorateCursor *cursor;
    FieldSystem *fieldSystem;
    DecorationMenu *decorationMenu;
    DecorationGoodsMenu *decorationGoodsMenu;
    UnkStruct_ov5_021D1BEC *unk_50C;
    u8 padding[8];
    u16 menuListPos;
    u16 goodsMenuListPos;
    u16 menuCursorPos;
    u16 goodsMenuCursorPos;
    u8 timer;
    u8 placedGoodCount;
    u8 boulderCount;
    u8 unremovableBoulderCount;
    u8 maxPlacedGoods;
} BaseDecorationContext;

#define DEFAULT_GOOD_POSITION_X 16
#define DEFAULT_GOOD_POSITION_Z 13

enum DecorationState {
    DECORATION_STATE_INIT = 0,
    DECORATION_STATE_FADE_IN,
    DECORATION_STATE_WAIT_FOR_FADE,
    DECORATION_STATE_MAIN_MENU,
    DECORATION_STATE_DECORATE,
    DECORATION_STATE_PUT_AWAY,
    DECORATION_STATE_SELECT_GOOD_TO_MOVE,
    DECORATION_STATE_MOVE_SELECTED_GOOD,
    DECORATION_STATE_RETURN_AFTER_TEXT,
    DECORATION_STATE_FADE_OUT,
    DECORATION_STATE_EXIT,
};

enum DecorateSubState {
    DECORATE_SUBSTATE_SELECT_GOOD = 0,
    DECORATE_SUBSTATE_INIT_BLINK,
    DECORATE_SUBSTATE_PLACE_GOOD,
    DECORATE_SUBSTATE_PLACE_GOOD_AFTER_TEXT,
    DECORATE_SUBSTATE_EXIT_AFTER_TEXT,
    DECORATE_SUBSTATE_SELECT_GOOD_AFTER_TEXT,
};

enum PutAwaySubState {
    PUT_AWAY_SUBSTATE_INIT = 0,
    PUT_AWAY_SUBSTATE_PICK_GOOD,
    PUT_AWAY_SUBSTATE_REMOVED_BOULDER,
    PUT_AWAY_SUBSTATE_REINIT_AFTER_TEXT,
    PUT_AWAY_SUBSTATE_PICK_GOOD_AFTER_TEXT,
    PUT_AWAY_SUBSTATE_PRINT_REMAINING_BOULDERS,
    PUT_AWAY_SUBSTATE_EXIT_AFTER_TEXT,
};

enum SelectMoveGoodSubState {
    SELECT_MOVE_GOOD_SUBSTATE_INIT = 0,
    SELECT_MOVE_GOOD_SUBSTATE_MAIN,
    SELECT_MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT,
};

enum MoveGoodSubState {
    MOVE_GOOD_SUBSTATE_INIT = 0,
    MOVE_GOOD_SUBSTATE_MAIN,
    MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT,
    MOVE_GOOD_SUBSTATE_EXIT_AFTER_TEXT,
};

BOOL BaseDecoration_MenuTask(FieldTask *task);
BOOL BaseDecoration_DecorateTask(FieldTask *task);
BOOL BaseDecoration_PutAwayTask(FieldTask *task);
BOOL BaseDecoration_SelectGoodToMoveTask(FieldTask *task);
BOOL BaseDecoration_MoveSelectedGoodTask(FieldTask *task);
BOOL BaseDecoration_CanPlaceGood(const DecorationGood *good, const BaseGoodSlot goodSlots[]);
BOOL BaseDecoration_FindGoodOccupyingCoordinates(int x, int z, const BaseGoodSlot goodSlots[], int *outIndex);
int BaseDecoration_PlaceGood(const DecorationGood *good, BaseGoodSlot goodSlots[]);
void BaseDecoration_SetGoodAtIndex(const DecorationGood *good, int index, BaseGoodSlot goodSlots[]);
void BaseDecoration_RemoveGood(int index, BaseGoodSlot goodSlots[]);
BOOL BaseDecoration_AreGoodsOverlapping(const PositionRect *good1Position, const PositionRect *good2Position);
BOOL BaseDecoration_AreCoordinatesInsideGood(const PositionRect *goodPosition, int x, int z);
BOOL BaseDecoration_IsPositionOutOfBounds(const PositionRect *position);
void BaseDecoration_LoadBaseGoods(FieldSystem *fieldSystem, BaseDecorationContext *ctx, BaseGoodSlot goodSlots[]);
void BaseDecoration_AddGoodAtIndex(int index, enum Good goodID, int x, int z, BaseGoodSlot goodSlots[]);
void BaseDecoration_LoadGoodMapProp(FieldSystem *fieldSystem, BaseGoodSlot goodSlots[]);
void BaseDecoration_SaveBaseGoods(FieldSystem *fieldSystem, const BaseGoodSlot goodSlots[]);
int BaseDecoration_GetGoodMapPropModelID(FieldSystem *fieldSystem, enum Good goodID);
void BaseDecoration_SetMovedGood(int index, BaseDecorationContext *ctx);
void BaseDecoration_UpdateMovedGoodProp(BaseDecorationContext *ctx);
void BaseDecoration_UpdateState(int newState, BaseDecorationContext *ctx);
void DecorateCursor_Show(DecorateCursor *cursor);
void DecorateCursor_SetPosition(int x, int z, DecorateCursor *cursor);
void DecorateCursor_Hide(DecorateCursor *cursor);
BOOL BaseDecoration_HandleDecorateTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
BOOL BaseDecoration_HandlePutAwayTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
BOOL BaseDecoration_HandleSelectGoodToMoveTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
BOOL BaseDecoration_HandleMoveSelectedGoodTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
void PropBlinkContext_Clear(PropBlinkContext *ctx);
void PropBlinkContext_Init(int propIndex, int interval, PropBlinkContext *ctx);
void BaseDecoration_HandlePropBlink(FieldSystem *fieldSystem, PropBlinkContext *ctx);
void PropBlinkContext_ShowProp(FieldSystem *fieldSystem, PropBlinkContext *ctx);
int PropBlinkContext_GetPropIndex(PropBlinkContext *ctx);
void ov23_022562AC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
void ov23_022562B8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
void ov23_022562BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
void ov23_022562C8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

extern const UnkStruct_ov6_0223E6EC Unk_ov23_02256B88;

void BaseDecoration_CreateHeldGood(FieldSystem *fieldSystem, enum Good goodID, BaseDecorationContext *ctx);

void BaseDecoration_ClearGoodProp(FieldSystem *fieldSystem, int propIndex);

void BaseDecoration_SetHeldGood(int index, BaseDecorationContext *ctx);

BOOL BaseDecoration_DecorationMenuTask(FieldTask *task);

BOOL BaseDecoration_MenuTask(FieldTask *task);

void BaseDecoration_StartDecorationMenuTask(FieldSystem *fieldSystem, FieldTask *task);

BOOL BaseDecoration_DecorateTask(FieldTask *task);

BOOL BaseDecoration_PutAwayTask(FieldTask *task);

BOOL BaseDecoration_SelectGoodToMoveTask(FieldTask *task);

BOOL BaseDecoration_MoveSelectedGoodTask(FieldTask *task);

BOOL BaseDecoration_CanPlaceGood(const DecorationGood *good, const BaseGoodSlot goodSlots[]);

BOOL BaseDecoration_FindGoodOccupyingCoordinates(int x, int z, const BaseGoodSlot goodSlots[], int *outIndex)
{
    for (int i = 0; i < MAX_SECRET_BASE_GOODS; i++) {
        if (goodSlots[i].active == TRUE) {
            if (BaseDecoration_AreCoordinatesInsideGood(&goodSlots[i].good.position, x, z)) {
                *outIndex = i;
                return TRUE;
            }
        }
    }

    *outIndex = MAX_SECRET_BASE_GOODS;
    return FALSE;
}

BOOL BaseDecoration_IsPositionOutOfBounds(const PositionRect *position)
{
    if (SECRET_BASE_PLAYABLE_AREA_START_X <= position->minX && position->maxX <= SECRET_BASE_PLAYABLE_AREA_MAX_X
        && SECRET_BASE_PLAYABLE_AREA_START_Z <= position->minZ && position->maxZ <= SECRET_BASE_PLAYABLE_AREA_MAX_Z) {
        return FALSE;
    } else {
        return TRUE;
    }
}

int BaseDecoration_PlaceGood(const DecorationGood *good, BaseGoodSlot goodSlots[])
{
    for (int i = 0; i < MAX_SECRET_BASE_GOODS; i++) {
        if (!goodSlots[i].active) {
            goodSlots[i].active = TRUE;
            goodSlots[i].good = *good;

            return i;
        }
    }

    GF_ASSERT(FALSE);
    return 0;
}

void BaseDecoration_SetGoodAtIndex(const DecorationGood *good, int index, BaseGoodSlot goodSlots[])
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);
    GF_ASSERT(!goodSlots[index].active);

    goodSlots[index].active = TRUE;
    goodSlots[index].good = *good;
}

void BaseDecoration_RemoveGood(int index, BaseGoodSlot goodSlots[])
{
    GF_ASSERT(index < MAX_SECRET_BASE_GOODS);
    GF_ASSERT(index != 0);
    GF_ASSERT(goodSlots[index].active);

    goodSlots[index].good.propIndex = 0;
    goodSlots[index].good.position.minX = 0;
    goodSlots[index].good.position.minZ = 0;
    goodSlots[index].good.position.maxX = 0;
    goodSlots[index].good.position.maxZ = 0;
    goodSlots[index].good.goodID = UG_GOOD_NONE;
    goodSlots[index].active = FALSE;
}

BOOL BaseDecoration_AreGoodsOverlapping(const PositionRect *good1Position, const PositionRect *good2Position)
{
    return good1Position->minX <= good2Position->maxX && good2Position->minX <= good1Position->maxX && good1Position->minZ <= good2Position->maxZ && good2Position->minZ <= good1Position->maxZ;
}

BOOL BaseDecoration_AreCoordinatesInsideGood(const PositionRect *goodPosition, int x, int z)
{
    return goodPosition->minX <= x && x <= goodPosition->maxX && goodPosition->minZ <= z && z <= goodPosition->maxZ;
}

void BaseDecoration_LoadBaseGoods(FieldSystem *fieldSystem, BaseDecorationContext *ctx, BaseGoodSlot goodSlots[])
{
    SecretBase *secretBase = SaveData_GetSecretBase(fieldSystem->saveData);

    ctx->placedGoodCount = 0;
    ctx->boulderCount = 0;
    ctx->unremovableBoulderCount = SecretBase_GetUnremovableBoulderCount(secretBase);
    ctx->maxPlacedGoods = SecretBase_GetPlacedGoodsLimit(secretBase);

    for (int i = 0; i < MAX_SECRET_BASE_GOODS; i++) {
        enum Good goodID = SecretBase_GetGoodIDAtIndex(secretBase, i);

        if (goodID != UG_GOOD_NONE) {
            if (goodID == UG_GOOD_BIG_BOULDER) {
                ctx->boulderCount++;
            } else if (goodID != UG_GOOD_PC_NORMAL_FLAG && goodID != UG_GOOD_PC_BRONZE_FLAG && goodID != UG_GOOD_PC_SILVER_FLAG && goodID != UG_GOOD_PC_GOLD_FLAG && goodID != UG_GOOD_PC_PLATINUM_FLAG) {
                ctx->placedGoodCount++;
            }

            int x = SecretBase_GetGoodXCoordAtIndex(secretBase, i);
            int z = SecretBase_GetGoodZCoordAtIndex(secretBase, i);

            BaseDecoration_AddGoodAtIndex(i, goodID, x, z, goodSlots);
        }
    }
}

void BaseDecoration_AddGoodAtIndex(int index, enum Good goodID, int x, int z, BaseGoodSlot goodSlots[])
{
    DecorationGood good;

    good.propIndex = 0;
    good.goodID = goodID;
    good.position.minX = x;
    good.position.minZ = z;

    good.width = Good_GetWidth(goodID);
    good.depth = Good_GetDepth(goodID);

    good.position.maxX = x + (good.width - 1);
    good.position.maxZ = z + (good.depth - 1);

    goodSlots[index].good = good;
    goodSlots[index].active = TRUE;
}

void BaseDecoration_LoadGoodMapProp(FieldSystem *fieldSystem, BaseGoodSlot goodSlots[]);

void BaseDecoration_SaveBaseGoods(FieldSystem *fieldSystem, const BaseGoodSlot goodSlots[]);

int BaseDecoration_GetGoodMapPropModelID(FieldSystem *fieldSystem, enum Good goodID);

void BaseDecoration_SetMovedGood(int index, BaseDecorationContext *ctx);

void BaseDecoration_UpdateMovedGoodProp(BaseDecorationContext *ctx);

void BaseDecoration_UpdateState(int newState, BaseDecorationContext *ctx);

void DecorateCursor_Init(DecorateCursor *cursor);

void DecorateCursor_FreeModelFile(DecorateCursor *cursor);

void DecorateCursor_Show(DecorateCursor *cursor);

void DecorateCursor_SetPosition(int x, int z, DecorateCursor *cursor);

void DecorateCursor_Hide(DecorateCursor *cursor);

void BaseDecoration_StoreTouchCoordinates(int touchX, int touchY, DecorationTouchInput *touchInput);

void BaseDecoration_UpdatePropPositionFromTouchInput(FieldSystem *fieldSystem, DecorationGood *good, DecorationTouchInput *touchInput);

void BaseDecoration_UpdateCursorPositionFromTouchInput(FieldSystem *fieldSystem, DecorationTouchInput *touchInput, DecorateCursor *cursor);

BOOL BaseDecoration_HandleDecorateTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);

BOOL BaseDecoration_HandlePutAwayTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);

BOOL BaseDecoration_HandleSelectGoodToMoveTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);

BOOL BaseDecoration_HandleMoveSelectedGoodTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);

void PropBlinkContext_Clear(PropBlinkContext *ctx);

void PropBlinkContext_Init(int propIndex, int interval, PropBlinkContext *ctx);

void BaseDecoration_HandlePropBlink(FieldSystem *fieldSystem, PropBlinkContext *ctx);

void PropBlinkContext_ShowProp(FieldSystem *fieldSystem, PropBlinkContext *ctx);

int PropBlinkContext_GetPropIndex(PropBlinkContext *ctx);

void ov23_022562AC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov23_022562B8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov23_022562BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov23_022562C8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
