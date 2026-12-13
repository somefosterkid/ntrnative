#include "pch/global_pch.h"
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

BOOL BaseDecoration_DecorateTask(FieldTask *task)
{
    fx32 dX, dZ;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BaseDecorationContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->subState) {
    case DECORATE_SUBSTATE_SELECT_GOOD:
        BOOL optionSelected = DecorationGoodsMenu_Main(ctx->decorationGoodsMenu);

        if (optionSelected) {
            Underground *underground = SaveData_GetUnderground(ctx->fieldSystem->saveData);
            u32 input = DecorationGoodsMenu_GetLastInput(ctx->decorationGoodsMenu);

            if (input == MENU_CANCEL) {
                BaseDecoration_UpdateState(DECORATION_STATE_FADE_IN, ctx);
                return TRUE;
            }

            enum Good goodID = Underground_GetGoodAtSlotPC(underground, input);

            if (goodID != UG_GOOD_NONE) {
                if (!Underground_IsGoodAtSlotPlacedInBase(underground, input)) {
                    BaseDecoration_CreateHeldGood(fieldSystem, goodID, ctx);
                    ctx->subState = DECORATE_SUBSTATE_INIT_BLINK;
                } else {
                    ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_GoodAlreadyDisplayed);
                    ctx->timer = 0;
                    ctx->subState = DECORATE_SUBSTATE_SELECT_GOOD_AFTER_TEXT;
                }
            } else {
                GF_ASSERT(FALSE);
            }
        }
        break;
    case DECORATE_SUBSTATE_INIT_BLINK:
        PropBlinkContext_Clear(&ctx->propBlinkCtx);
        PropBlinkContext_Init(ctx->heldGood.propIndex, 4, &ctx->propBlinkCtx);
        ctx->subState = DECORATE_SUBSTATE_PLACE_GOOD;
        break;
    case DECORATE_SUBSTATE_PLACE_GOOD:
        BaseDecoration_HandlePropBlink(fieldSystem, &ctx->propBlinkCtx);

        BOOL selectionMade;
        BOOL touchInput = BaseDecoration_HandleDecorateTouchInput(ctx, fieldSystem, &selectionMade);

        if (!touchInput) {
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

            if (hasMoved && !BaseDecoration_IsPositionOutOfBounds(&goodPosition)) {
                ctx->heldGood.position = goodPosition;

                VecFx32 propPosition;
                MapProp *mapProp = MapPropManager_GetLoadedPropSafely(fieldSystem->mapPropManager, ctx->heldGood.propIndex);
                propPosition = MapProp_GetPosition(mapProp);
                propPosition.x += dX;
                propPosition.z += dZ;
                propPosition.y = FX32_ONE;

                MapProp_SetPosition(mapProp, &propPosition);
            }

            if (JOY_NEW(PAD_BUTTON_A)) {
                selectionMade = TRUE;
            } else if (JOY_NEW(PAD_BUTTON_B)) {
                BaseDecoration_ClearGoodProp(fieldSystem, ctx->heldGood.propIndex);
                ctx->subState = DECORATE_SUBSTATE_SELECT_GOOD;
                return FALSE;
            }
        }

        if (selectionMade) {
            if (BaseDecoration_CanPlaceGood(&ctx->heldGood, ctx->goodSlots)) {
                Underground *underground = SaveData_GetUnderground(ctx->fieldSystem->saveData);
                int index = BaseDecoration_PlaceGood(&ctx->heldGood, ctx->goodSlots);
                u32 slot = DecorationGoodsMenu_GetLastInput(ctx->decorationGoodsMenu);

                Underground_AddPlacedGood(underground, slot, index);
                Sound_PlayEffect(SEQ_SE_DP_BOWA_sseq);

                SecretBases_SetGoodNameForPrinter(ctx->heldGood.goodID);
                ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_GoodWasPlaced);
                PropBlinkContext_ShowProp(fieldSystem, &ctx->propBlinkCtx);

                ctx->placedGoodCount++;
                ctx->timer = 0;
                ctx->subState = DECORATE_SUBSTATE_EXIT_AFTER_TEXT;
                break;
            } else {
                Sound_PlayEffect(SEQ_SE_DP_WALL_HIT2_sseq);

                ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantPlaceHere);
                ctx->timer = 0;
                ctx->subState = DECORATE_SUBSTATE_PLACE_GOOD_AFTER_TEXT;
            }
        }
        break;
    case DECORATE_SUBSTATE_PLACE_GOOD_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = DECORATE_SUBSTATE_PLACE_GOOD;
            }
        }
        break;
    case DECORATE_SUBSTATE_EXIT_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                BaseDecoration_UpdateState(DECORATION_STATE_FADE_IN, ctx);
                return TRUE;
            }
        }
        break;
    case DECORATE_SUBSTATE_SELECT_GOOD_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = DECORATE_SUBSTATE_SELECT_GOOD;
            }
        }
        break;
    }

    return FALSE;
}

BOOL BaseDecoration_PutAwayTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    BaseDecorationContext *ctx = FieldTask_GetEnv(task);
    BOOL touchInput;
    BOOL selectionMade;

    switch (ctx->subState) {
    case PUT_AWAY_SUBSTATE_INIT:
        PropBlinkContext_Clear(&ctx->propBlinkCtx);
        DecorateCursor_Show(ctx->cursor);

        int index;
        BOOL found = BaseDecoration_FindGoodOccupyingCoordinates(ctx->cursor->x, ctx->cursor->z, ctx->goodSlots, &index);

        if (found) {
            PropBlinkContext_Init(ctx->goodSlots[index].good.propIndex, 8, &ctx->propBlinkCtx);
        }

        ctx->subState = PUT_AWAY_SUBSTATE_PICK_GOOD;
        break;
    case PUT_AWAY_SUBSTATE_PICK_GOOD:
        BOOL hasMoved = TRUE;

        BaseDecoration_HandlePropBlink(fieldSystem, &ctx->propBlinkCtx);

        touchInput = BaseDecoration_HandlePutAwayTouchInput(ctx, fieldSystem, &selectionMade);

        PositionRect cursorPosition;
        cursorPosition.minX = ctx->cursor->x;
        cursorPosition.maxX = ctx->cursor->x;
        cursorPosition.minZ = ctx->cursor->z;
        cursorPosition.maxZ = ctx->cursor->z;

        fx32 cursorModelX = ctx->cursor->modelPosition.x;
        fx32 cursorModelZ = ctx->cursor->modelPosition.z;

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
                BaseDecoration_UpdateState(DECORATION_STATE_FADE_IN, ctx);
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
                    SecretBases_SetGoodNameForPrinter(ctx->goodSlots[index].good.goodID);

                    if (ctx->goodSlots[index].good.goodID == UG_GOOD_BIG_BOULDER) {
                        if (ctx->unremovableBoulderCount == MAX_BASE_BOULDERS) {
                            ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantRemoveBigBoulder);
                            ctx->timer = 0;
                            ctx->subState = PUT_AWAY_SUBSTATE_PICK_GOOD_AFTER_TEXT;
                            break;
                        } else if (ctx->boulderCount - 1 < ctx->unremovableBoulderCount) {
                            ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantRemoveMoreBoulders);
                            ctx->timer = 0;
                            ctx->subState = PUT_AWAY_SUBSTATE_PICK_GOOD_AFTER_TEXT;
                            break;
                        } else {
                            Sound_PlayEffect(SEQ_SE_DP_F017_sseq);

                            ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_BigBoulderRemoved);
                            GF_ASSERT(ctx->boulderCount > 0);
                            ctx->boulderCount--;
                            ctx->timer = 0;
                            ctx->subState = PUT_AWAY_SUBSTATE_REMOVED_BOULDER;
                        }
                    } else {
                        Underground *underground = SaveData_GetUnderground(ctx->fieldSystem->saveData);

                        Sound_PlayEffect(SEQ_SE_DP_BOX02_sseq);
                        Underground_RemovePlacedGood(underground, index);

                        ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_GoodReturnedToPC);
                        GF_ASSERT(ctx->placedGoodCount > 0);
                        ctx->placedGoodCount--;
                        ctx->timer = 0;
                        ctx->subState = PUT_AWAY_SUBSTATE_REINIT_AFTER_TEXT;
                    }

                    BaseDecoration_ClearGoodProp(fieldSystem, ctx->goodSlots[index].good.propIndex);
                    BaseDecoration_RemoveGood(index, ctx->goodSlots);
                    DecorateCursor_Hide(ctx->cursor);
                    ctx->timer = 0;
                } else {
                    ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CantPutAwayPC);
                    ctx->timer = 0;
                    ctx->subState = PUT_AWAY_SUBSTATE_PICK_GOOD_AFTER_TEXT;
                }
            }
        }
        break;
    case PUT_AWAY_SUBSTATE_REMOVED_BOULDER:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                int removableBoulderCount = ctx->boulderCount - ctx->unremovableBoulderCount;
                GF_ASSERT(removableBoulderCount >= 0);

                if (removableBoulderCount == 0) {
                    BaseDecoration_UpdateState(DECORATION_STATE_FADE_IN, ctx);
                    return TRUE;
                } else {
                    ctx->timer = 0;
                    ctx->subState = PUT_AWAY_SUBSTATE_PRINT_REMAINING_BOULDERS;
                }
            }
        }
        break;
    case PUT_AWAY_SUBSTATE_REINIT_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = PUT_AWAY_SUBSTATE_INIT;
                return TRUE;
            }
        }
        break;
    case PUT_AWAY_SUBSTATE_PICK_GOOD_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                ctx->subState = PUT_AWAY_SUBSTATE_PICK_GOOD;
            }
        }
        break;
    case PUT_AWAY_SUBSTATE_PRINT_REMAINING_BOULDERS:
        if (ctx->timer++ >= 10) {
            int removableBoulderCount = ctx->boulderCount - ctx->unremovableBoulderCount;
            SecretBases_SetTwoDigitNumberWithIndexForPrinter(removableBoulderCount, 0);

            if (removableBoulderCount == 1) {
                ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CanRemove1MoreBoulder);
            } else {
                ctx->printerID = SecretBases_PrintBaseDecorationMessage(UndergroundBaseDecoration_Text_CanRemoveXMoreBoulders);
            }

            ctx->timer = 0;
            ctx->subState = PUT_AWAY_SUBSTATE_EXIT_AFTER_TEXT;
        }
        break;
    case PUT_AWAY_SUBSTATE_EXIT_AFTER_TEXT:
        if (!Text_IsPrinterActive(ctx->printerID)) {
            if (ctx->timer++ >= 30) {
                SecretBases_EraseBaseDecorationMessageBox();
                BaseDecoration_UpdateState(DECORATION_STATE_FADE_IN, ctx);
                return TRUE;
            }
        }
        break;
    }

    return FALSE;
}
