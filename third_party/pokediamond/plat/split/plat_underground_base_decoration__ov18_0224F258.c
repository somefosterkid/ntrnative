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

static BOOL BaseDecoration_MenuTask(FieldTask *task);
BOOL BaseDecoration_DecorateTask(FieldTask *task);
BOOL BaseDecoration_PutAwayTask(FieldTask *task);
BOOL BaseDecoration_SelectGoodToMoveTask(FieldTask *task);
BOOL BaseDecoration_MoveSelectedGoodTask(FieldTask *task);
BOOL BaseDecoration_CanPlaceGood(const DecorationGood *good, const BaseGoodSlot goodSlots[]);
BOOL BaseDecoration_FindGoodOccupyingCoordinates(int x, int z, const BaseGoodSlot goodSlots[], int *outIndex);
static int BaseDecoration_PlaceGood(const DecorationGood *good, BaseGoodSlot goodSlots[]);
void BaseDecoration_SetGoodAtIndex(const DecorationGood *good, int index, BaseGoodSlot goodSlots[]);
void BaseDecoration_RemoveGood(int index, BaseGoodSlot goodSlots[]);
BOOL BaseDecoration_AreGoodsOverlapping(const PositionRect *good1Position, const PositionRect *good2Position);
static BOOL BaseDecoration_AreCoordinatesInsideGood(const PositionRect *goodPosition, int x, int z);
BOOL BaseDecoration_IsPositionOutOfBounds(const PositionRect *position);
static void BaseDecoration_LoadBaseGoods(FieldSystem *fieldSystem, BaseDecorationContext *ctx, BaseGoodSlot goodSlots[]);
static void BaseDecoration_AddGoodAtIndex(int index, enum Good goodID, int x, int z, BaseGoodSlot goodSlots[]);
static void BaseDecoration_LoadGoodMapProp(FieldSystem *fieldSystem, BaseGoodSlot goodSlots[]);
static void BaseDecoration_SaveBaseGoods(FieldSystem *fieldSystem, const BaseGoodSlot goodSlots[]);
static int BaseDecoration_GetGoodMapPropModelID(FieldSystem *fieldSystem, enum Good goodID);
void BaseDecoration_SetMovedGood(int index, BaseDecorationContext *ctx);
void BaseDecoration_UpdateMovedGoodProp(BaseDecorationContext *ctx);
void BaseDecoration_UpdateState(int newState, BaseDecorationContext *ctx);
void DecorateCursor_Show(DecorateCursor *cursor);
void DecorateCursor_SetPosition(int x, int z, DecorateCursor *cursor);
void DecorateCursor_Hide(DecorateCursor *cursor);
static BOOL BaseDecoration_HandleDecorateTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
static BOOL BaseDecoration_HandlePutAwayTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
BOOL BaseDecoration_HandleSelectGoodToMoveTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
BOOL BaseDecoration_HandleMoveSelectedGoodTouchInput(BaseDecorationContext *ctx, FieldSystem *fieldSystem, BOOL *outSelectionMade);
void PropBlinkContext_Clear(PropBlinkContext *ctx);
void PropBlinkContext_Init(int propIndex, int interval, PropBlinkContext *ctx);
void BaseDecoration_HandlePropBlink(FieldSystem *fieldSystem, PropBlinkContext *ctx);
void PropBlinkContext_ShowProp(FieldSystem *fieldSystem, PropBlinkContext *ctx);
int PropBlinkContext_GetPropIndex(PropBlinkContext *ctx);
static void ov23_022562AC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
static void ov23_022562B8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
static void ov23_022562BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);
static void ov23_022562C8(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

extern const UnkStruct_ov6_0223E6EC Unk_ov23_02256B88;

void BaseDecoration_CreateHeldGood(FieldSystem *fieldSystem, enum Good goodID, BaseDecorationContext *ctx);

void BaseDecoration_ClearGoodProp(FieldSystem *fieldSystem, int propIndex);

void BaseDecoration_SetHeldGood(int index, BaseDecorationContext *ctx);

BOOL BaseDecoration_DecorationMenuTask(FieldTask *task);

BOOL BaseDecoration_MenuTask(FieldTask *task);

void BaseDecoration_StartDecorationMenuTask(FieldSystem *fieldSystem, FieldTask *task);

BOOL BaseDecoration_DecorateTask(FieldTask *task);

BOOL BaseDecoration_PutAwayTask(FieldTask *task);

BOOL BaseDecoration_SelectGoodToMoveTask(FieldTask *task)
{
    fx32 cursorModelX, cursorModelZ;
    BOOL touchInput;
    BOOL selectionMade;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BaseDecorationContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->subState) {
    case SELECT_MOVE_GOOD_SUBSTATE_INIT:
        PropBlinkContext_Clear(&ctx->propBlinkCtx);
        DecorateCursor_Show(ctx->cursor);

        int index;
        BOOL found = BaseDecoration_FindGoodOccupyingCoordinates(ctx->cursor->x, ctx->cursor->z, ctx->goodSlots, &index);

        if (found) {
            PropBlinkContext_Init(ctx->goodSlots[index].good.propIndex, 8, &ctx->propBlinkCtx);
        }

        ctx->subState = SELECT_MOVE_GOOD_SUBSTATE_MAIN;
        break;
    case SELECT_MOVE_GOOD_SUBSTATE_MAIN:
        BOOL hasMoved = TRUE;

        BaseDecoration_HandlePropBlink(fieldSystem, &ctx->propBlinkCtx);

        touchInput = BaseDecoration_HandleSelectGoodToMoveTouchInput(ctx, fieldSystem, &selectionMade);

        PositionRect cursorPosition;
        cursorPosition.minX = ctx->cursor->x;
        cursorPosition.maxX = ctx->cursor->x;
        cursorPosition.minZ = ctx->cursor->z;
        cursorPosition.maxZ = ctx->cursor->z;
        cursorModelX = ctx->cursor->modelPosition.x;
        cursorModelZ = ctx->cursor->modelPosition.z;

        if (!touchInput) {
            if (JOY_REPEAT(PAD_KEY_LEFT)) {
                Sound_PlayEffect(SEQ_SE_DP_BUTTON3_sseq);
                cursorModelX -= MAP_OBJECT_TILE_SIZE;
                cursorPosition.minX--;
                cursorPosition.maxX--;
            } else if (JOY_REPEAT(PAD_KEY_RIGHT)) {
                Sound_PlayEffect(SEQ_SE_DP_BUTTON3_sseq);
                cursorModelX += MAP_OBJECT_TILE_SIZE;
                cursorPosition.minX++;
                cursorPosition.maxX++;
            } else if (JOY_REPEAT(PAD_KEY_UP)) {
                Sound_PlayEffect(SEQ_SE_DP_BUTTON3_sseq);
                cursorModelZ -= MAP_OBJECT_TILE_SIZE;
                cursorPosition.minZ--;
                cursorPosition.maxZ--;
            } else if (JOY_REPEAT(PAD_KEY_DOWN)) {
                Sound_PlayEffect(SEQ_SE_DP_BUTTON3_sseq);
                cursorModelZ += MAP_OBJECT_TILE_SIZE;
                cursorPosition.minZ++;
                cursorPosition.maxZ++;
            } else {
                hasMoved = FALSE;
            }

            if (JOY_NEW(PAD_BUTTON_A)) {
                selectionMade = TRUE;
            } else if (JOY_NEW(PAD_BUTTON_B)) {
                DecorateCursor_Hide(ctx->cursor);
                PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);
                BaseDecoration_UpdateState(0x1, ctx);
                return TRUE;
            }
        }

        if (hasMoved) {
            if (!BaseDecoration_IsPositionOutOfBounds(&cursorPosition)) {
                ctx->cursor->modelPosition.x = cursorModelX;
                ctx->cursor->modelPosition.z = cursorModelZ;
                ctx->cursor->x = cursorPosition.minX;
                ctx->cursor->z = cursorPosition.minZ;

                int index;
                BOOL found = BaseDecoration_FindGoodOccupyingCoordinates(ctx->cursor->x, ctx->cursor->z, ctx->goodSlots, &index);

                if (found) {
                    int propIndex = PropBlinkContext_GetPropIndex(&ctx->propBlinkCtx);

                    if (ctx->goodSlots[index].good.propIndex != propIndex) {
                        PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);
                        PropBlinkContext_Init(ctx->goodSlots[index].good.propIndex, 8, &ctx->propBlinkCtx);
                    }
                } else {
                    PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);
                    PropBlinkContext_Clear(&ctx->propBlinkCtx);
                }
            }
        }

        if (selectionMade) {
            GF_ASSERT(ctx->cursor->x < SECRET_BASE_WIDTH);
            GF_ASSERT(ctx->cursor->z < SECRET_BASE_DEPTH);

            int x = ctx->cursor->x;
            int z = ctx->cursor->z;
            int index;
            BOOL found = BaseDecoration_FindGoodOccupyingCoordinates(x, z, ctx->goodSlots, &index);

            if (found) {
                if (index != 0) {
                    if (ctx->goodSlots[index].good.goodID == UG_GOOD_BIG_BOULDER) {
                        ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantMoveBigBoulder);
                        ctx->timer = 0;
                        ctx->subState = SELECT_MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT;
                    } else {
                        BaseDecoration_SetHeldGood(index, ctx);
                        BaseDecoration_SetMovedGood(index, ctx);
                        BaseDecoration_RemoveGood(index, ctx->goodSlots);
                        Sound_PlayEffect(SEQ_SE_DP_BOX02_sseq);
                        DecorateCursor_Hide(ctx->cursor);
                        BaseDecoration_UpdateState(0x5, ctx);
                        return TRUE;
                    }
                } else {
                    ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantMovePC);
                    ctx->timer = 0;
                    ctx->subState = SELECT_MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT;
                }
            }
        }
        break;
    case SELECT_MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = SELECT_MOVE_GOOD_SUBSTATE_MAIN;
            }
        }
        break;
    }

    return FALSE;
}

BOOL BaseDecoration_MoveSelectedGoodTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BaseDecorationContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->subState) {
    case MOVE_GOOD_SUBSTATE_INIT:
        PropBlinkContext_Clear(&ctx->propBlinkCtx);
        PropBlinkContext_Init(ctx->heldGood.propIndex, 4, &ctx->propBlinkCtx);
        ctx->subState = MOVE_GOOD_SUBSTATE_MAIN;
        break;
    case MOVE_GOOD_SUBSTATE_MAIN:
        BaseDecoration_HandlePropBlink(fieldSystem, &ctx->propBlinkCtx);
        BOOL selectionMade;
        BOOL touchInput = BaseDecoration_HandleMoveSelectedGoodTouchInput(ctx, fieldSystem, &selectionMade);

        if (!touchInput) {
            fx32 dX, dZ;
            BOOL hasMoved = TRUE;
            PositionRect goodPosition = ctx->heldGood.position;

            if (JOY_REPEAT(PAD_KEY_LEFT)) {
                dX = -MAP_OBJECT_TILE_SIZE;
                dZ = 0;
                goodPosition.minX--;
                goodPosition.maxX--;
            } else if (JOY_REPEAT(PAD_KEY_RIGHT)) {
                dX = MAP_OBJECT_TILE_SIZE;
                dZ = 0;
                goodPosition.minX++;
                goodPosition.maxX++;
            } else if (JOY_REPEAT(PAD_KEY_UP)) {
                dX = 0;
                dZ = -MAP_OBJECT_TILE_SIZE;
                goodPosition.minZ--;
                goodPosition.maxZ--;
            } else if (JOY_REPEAT(PAD_KEY_DOWN)) {
                dX = 0;
                dZ = MAP_OBJECT_TILE_SIZE;
                goodPosition.minZ++;
                goodPosition.maxZ++;
            } else {
                hasMoved = FALSE;
            }

            if (hasMoved) {
                if (!BaseDecoration_IsPositionOutOfBounds(&goodPosition)) {
                    VecFx32 propPosition;

                    ctx->heldGood.position = goodPosition;
                    MapProp *mapProp = MapPropManager_GetLoadedPropSafely(fieldSystem->mapPropManager, ctx->heldGood.propIndex);
                    propPosition = MapProp_GetPosition(mapProp);
                    propPosition.x += dX;
                    propPosition.z += dZ;
                    propPosition.y = FX32_ONE;

                    MapProp_SetPosition(mapProp, &propPosition);
                }
            }

            if (JOY_NEW(PAD_BUTTON_A)) {
                selectionMade = TRUE;
            } else if (JOY_NEW(PAD_BUTTON_B)) {
                BaseDecoration_SetGoodAtIndex(&ctx->movedGood.data, ctx->movedGood.index, ctx->goodSlots);
                BaseDecoration_UpdateMovedGoodProp(ctx);
                PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);
                BaseDecoration_UpdateState(0x4, ctx);
                return TRUE;
            }
        }

        if (selectionMade) {
            if (BaseDecoration_CanPlaceGood(&ctx->heldGood, ctx->goodSlots)) {
                BaseDecoration_SetGoodAtIndex(&ctx->heldGood, ctx->movedGood.index, ctx->goodSlots);
                Sound_PlayEffect(SEQ_SE_DP_BOWA_sseq);
                DecorateCursor_SetPosition(ctx->heldGood.position.minX, ctx->heldGood.position.minZ, ctx->cursor);
                PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);
                ctx->timer = 0;
                ctx->subState = MOVE_GOOD_SUBSTATE_EXIT_AFTER_TEXT;
                break;
            } else {
                Sound_PlayEffect(SEQ_SE_DP_WALL_HIT2_sseq);

                ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantPlaceHere);
                ctx->timer = 0;
                ctx->subState = MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT;
            }
        }
        break;
    case MOVE_GOOD_SUBSTATE_WAIT_FOR_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = MOVE_GOOD_SUBSTATE_MAIN;
            }
        }
        break;
    case MOVE_GOOD_SUBSTATE_EXIT_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                BaseDecoration_UpdateState(0x4, ctx);
                return TRUE;
            }
        }
        break;
    }

    return FALSE;
}

BOOL BaseDecoration_CanPlaceGood(const DecorationGood *good, const BaseGoodSlot goodSlots[]);

BOOL BaseDecoration_FindGoodOccupyingCoordinates(int x, int z, const BaseGoodSlot goodSlots[], int *outIndex);

BOOL BaseDecoration_IsPositionOutOfBounds(const PositionRect *position);

int BaseDecoration_PlaceGood(const DecorationGood *good, BaseGoodSlot goodSlots[]);

void BaseDecoration_SetGoodAtIndex(const DecorationGood *good, int index, BaseGoodSlot goodSlots[]);

void BaseDecoration_RemoveGood(int index, BaseGoodSlot goodSlots[]);

BOOL BaseDecoration_AreGoodsOverlapping(const PositionRect *good1Position, const PositionRect *good2Position);

BOOL BaseDecoration_AreCoordinatesInsideGood(const PositionRect *goodPosition, int x, int z);

void BaseDecoration_LoadBaseGoods(FieldSystem *fieldSystem, BaseDecorationContext *ctx, BaseGoodSlot goodSlots[]);

void BaseDecoration_AddGoodAtIndex(int index, enum Good goodID, int x, int z, BaseGoodSlot goodSlots[]);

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
