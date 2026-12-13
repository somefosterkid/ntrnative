#include "applications/pc_boxes/dial_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/popup_graphics.h"

#include "bg_window.h"
#include "coordinates.h"
#include "enums.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pc_boxes.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

typedef struct DialRotateAnim DialRotateAnim;

typedef struct DialSpriteMove {
    DialRotateAnim *rotateAnim;
    Sprite *sprite;
    fx32 pathPos;
    fx32 targetPathPos;
    fx32 pathStep;
    u16 framesLeft;
    u16 delayFrames;
    BOOL hasSecondMove;
    fx32 nextPathPos;
    fx32 nextTargetPathPos;
    fx32 nextPathStep;
    u16 nextFramesLeft;
    u16 nextDelayFrames;
} DialSpriteMove;

struct DialRotateAnim {
    BoxDialGraphics *dialGraphics;
    Sprite **sprites;
    DialSpriteMove spriteMoves[10];
    u8 unused_1C0[10];
    u8 appearedCount;
    u8 activeMoveCount;
    u8 state;
    u8 appearDelay;
};

extern const fx32 gSineTable[];

void BoxDialGraphics_InitFadeBlendTables(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_CreateTabSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_LoadSpriteResources(BoxDialGraphics *dialGraphics);
SysTask *BoxDialGraphics_StartAnimTask(BoxDialGraphics *dialGraphics, SysTaskFunc taskFunc, void *taskData);
void BoxDialGraphics_FinishAnimTask(BoxDialGraphics *dialGraphics);
BOOL BoxDialGraphics_IsAnimTaskDone(BoxDialGraphics *dialGraphics);
void DialSwitchAnim_OpenTask(SysTask *task, void *param);
void DialSwitchAnim_SwitchTask(SysTask *task, void *param);
void DialSwitchAnim_CloseTask(SysTask *unused, void *param);
void BoxDialGraphics_UpdateThumbnailRotation(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_UpdateMarkingButtonRotation(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_CreateThumbnailSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_LoadIncomingThumbnails(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_DeleteThumbnailSprites(BoxDialGraphics *dialGraphics);
u32 GetMarkingButtonAnimID(u32 button, u32 mask);
void BoxDialGraphics_CreateMarkingButtonSprites(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_DeleteMarkingButtonSprites(BoxDialGraphics *dialGraphics);
void DialSpriteMove_Task(SysTask *task, void *param);
void DialSpriteMove_MirroredTask(SysTask *task, void *param);
void DialSpriteMove_Finish(SysTask *task, DialSpriteMove *dialSpriteMove);
void DialRotateAnim_StartSpriteMove(DialRotateAnim *dialRotateAnim, Sprite *sprite, DialSpriteMove *dialSpriteMove, u32 startRingPos, u32 endRingPos, u32 frames, u32 delay, BOOL isMirrored);
void DialRotateAnim_QueueSecondMove(DialRotateAnim *unused, DialSpriteMove *dialSpriteMove, u32 delay, u32 startRingPos, u32 endRingPos);
void DialRotateAnim_ThumbnailsAppearTask(SysTask *unused, void *param);
void DialRotateAnim_Free(void *param);
void BoxDialGraphics_StartThumbnailsAppear(BoxDialGraphics *dialGraphics);
void DialRotateAnim_ThumbnailsRotateTask(SysTask *unused, void *param);
void BoxDialGraphics_StartThumbnailsRotate(BoxDialGraphics *dialGraphics);
void DialRotateAnim_MarkingButtonsAppearTask(SysTask *unused, void *param);
void BoxDialGraphics_StartMarkingButtonsAppear(BoxDialGraphics *dialGraphics);
void DialRotateAnim_MarkingButtonsRotateTask(SysTask *unused, void *param);
void BoxDialGraphics_StartMarkingButtonsRotate(BoxDialGraphics *dialGraphics);
void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused);
void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused);
void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);

extern const fx32 sDialPanelXOffsets[3];

extern const int sDialContentXOffsets[3];

extern const CoordinatesS16 sDialArcPath[144];

extern const u16 sDialRingPathPositions[8];

BOOL BoxDialGraphics_Init(BoxDialGraphics **outDialGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList);

void BoxDialGraphics_InitFadeBlendTables(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_Free(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_LoadGraphics(BoxDialGraphics *dialGraphics)
{
    if (dialGraphics != NULL) {
        Graphics_LoadTilesToBgLayer(18, 103, dialGraphics->bgConfig, BG_LAYER_SUB_3, 0, 0, TRUE, HEAP_ID_BOX_GRAPHICS);
        GfGfxLoader_LoadScrnData(18, 100, dialGraphics->bgConfig, BG_LAYER_SUB_3, 0, 0, TRUE, HEAP_ID_BOX_GRAPHICS);
        GfGfxLoader_LoadScrnData(18, 101, dialGraphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_BOX_GRAPHICS);
        GfGfxLoader_LoadScrnData(18, 102, dialGraphics->bgConfig, BG_LAYER_SUB_1, 0, 0, TRUE, HEAP_ID_BOX_GRAPHICS);
        Bg_FillTilesRange(dialGraphics->bgConfig, BG_LAYER_SUB_0, 0, 1, 0);
        Bg_FillTilemapRect(dialGraphics->bgConfig, BG_LAYER_SUB_0, 0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
        Bg_CopyTilemapBufferToVRAM(dialGraphics->bgConfig, BG_LAYER_SUB_0);
        Bg_SetOffset(dialGraphics->bgConfig, BG_LAYER_SUB_1, BG_OFFSET_UPDATE_SET_X, sDialPanelXOffsets[dialGraphics->shownDial]);
        Window_Add(dialGraphics->bgConfig, &dialGraphics->window, BG_LAYER_SUB_0, 0, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES, 2, 0);
        Window_FillTilemap(&dialGraphics->window, 0);
        Window_CopyToVRAM(&dialGraphics->window);
        BoxDialGraphics_HideBoxNames(dialGraphics);
        Graphics_LoadPalette(18, 104, PAL_LOAD_SUB_BG, 0, 3 * PALETTE_SIZE_BYTES, HEAP_ID_BOX_GRAPHICS);
        BoxDialGraphics_CreateTabSprites(dialGraphics);
    }
}

void BoxDialGraphics_CreateTabSprites(BoxDialGraphics *dialGraphics)
{
    SpriteResourcesHeader srHeader;
    NNSG2dImageProxy imageProxy;

    BoxDialGraphics_LoadSpriteResources(dialGraphics);

    NNS_G2dInitImageProxy(&imageProxy);
    Graphics_LoadImageMapping(18, 114, TRUE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DSUB, 0, HEAP_ID_BOX_GRAPHICS, &imageProxy);

    SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, &dialGraphics->plttProxy, dialGraphics->tabCellBank, dialGraphics->tabAnimBank, 3);

    dialGraphics->boxJumpTabSprite = BoxGraphics_CreateSprite(dialGraphics->spriteList, &srHeader, 0, 568, 49, NNS_G2D_VRAM_TYPE_2DSUB);
    dialGraphics->markingsTabSprite = BoxGraphics_CreateSprite(dialGraphics->spriteList, &srHeader, 256, 568, 49, NNS_G2D_VRAM_TYPE_2DSUB);

    Sprite_SetFlipMode(dialGraphics->markingsTabSprite, 1);

    if (BoxApp_GetBoxMode(dialGraphics->boxApp) == PC_MODE_MOVE_ITEMS) {
        Sprite_SetAnim(dialGraphics->markingsTabSprite, 1);
    }
}

void BoxDialGraphics_LoadSpriteResources(BoxDialGraphics *dialGraphics)
{
    dialGraphics->tabCellBankBuffer = Graphics_GetCellBank(18, 115, TRUE, &dialGraphics->tabCellBank, HEAP_ID_BOX_GRAPHICS);
    dialGraphics->tabAnimBankBuffer = Graphics_GetAnimBank(18, 116, TRUE, &dialGraphics->tabAnimBank, HEAP_ID_BOX_GRAPHICS);
    dialGraphics->markingButtonCellBankBuffer = Graphics_GetCellBank(18, 118, TRUE, &dialGraphics->markingButtonCellBank, HEAP_ID_BOX_GRAPHICS);
    dialGraphics->markingButtonAnimBankBuffer = Graphics_GetAnimBank(18, 119, TRUE, &dialGraphics->markingButtonAnimBank, HEAP_ID_BOX_GRAPHICS);

    NNS_G2dInitImagePaletteProxy(&dialGraphics->plttProxy);
    Graphics_LoadPartialPalette(18, 120, NNS_G2D_VRAM_TYPE_2DSUB, 0, 10, &dialGraphics->plttProxy);
}

SysTask *BoxDialGraphics_StartAnimTask(BoxDialGraphics *dialGraphics, SysTaskFunc taskFunc, void *taskData);

void BoxDialGraphics_FinishAnimTask(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsAnimTaskDone(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_SwitchDial(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsSwitchDone(BoxDialGraphics *dialGraphics);

void DialSwitchAnim_OpenTask(SysTask *task, void *param);

void DialSwitchAnim_SwitchTask(SysTask *task, void *param);

void DialSwitchAnim_CloseTask(SysTask *unused, void *param);

void BoxDialGraphics_PopulateDial(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsPopulateDone(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_RotateDial(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateThumbnailRotation(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateMarkingButtonRotation(BoxDialGraphics *dialGraphics);

BOOL BoxDialGraphics_IsRotateDone(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_CreateThumbnailSprites(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_LoadIncomingThumbnails(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_DeleteThumbnailSprites(BoxDialGraphics *dialGraphics);

u32 GetMarkingButtonAnimID(u32 button, u32 mask);

void BoxDialGraphics_CreateMarkingButtonSprites(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_DeleteMarkingButtonSprites(BoxDialGraphics *dialGraphics);

void DialSpriteMove_Task(SysTask *task, void *param);

void DialSpriteMove_MirroredTask(SysTask *task, void *param);

void DialSpriteMove_Finish(SysTask *task, DialSpriteMove *dialSpriteMove);

void DialRotateAnim_StartSpriteMove(DialRotateAnim *dialRotateAnim, Sprite *sprite, DialSpriteMove *dialSpriteMove, u32 startRingPos, u32 endRingPos, u32 frames, u32 delay, BOOL isMirrored);

void DialRotateAnim_QueueSecondMove(DialRotateAnim *unused, DialSpriteMove *dialSpriteMove, u32 delay, u32 startRingPos, u32 endRingPos);

void DialRotateAnim_ThumbnailsAppearTask(SysTask *unused, void *param);

void DialRotateAnim_Free(void *param);

void BoxDialGraphics_StartThumbnailsAppear(BoxDialGraphics *dialGraphics);

void DialRotateAnim_ThumbnailsRotateTask(SysTask *unused, void *param);

void BoxDialGraphics_StartThumbnailsRotate(BoxDialGraphics *dialGraphics);

void DialRotateAnim_MarkingButtonsAppearTask(SysTask *unused, void *param);

void BoxDialGraphics_StartMarkingButtonsAppear(BoxDialGraphics *dialGraphics);

void DialRotateAnim_MarkingButtonsRotateTask(SysTask *unused, void *param);

void BoxDialGraphics_StartMarkingButtonsRotate(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_UpdateMarkingButtons(BoxDialGraphics *dialGraphics);

void BoxDialGraphics_HideBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_ShowBoxNames(BoxDialGraphics *unused);

void BoxDialGraphics_DrawBoxNames(BoxDialGraphics *dialGraphics);
