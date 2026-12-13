#include "choose_starter/choose_starter_app.h"

#include <nitro.h>
#include <nnsys.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/species.h"

#include "struct_defs/choose_starter_data.h"

#include "bg_window.h"
#include "camera.h"
#include "char_transfer.h"
#include "easy3d.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "software_sprite.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

#define NUM_STARTER_OPTIONS 3
#define STARTER_OPTION_0    SPECIES_TURTWIG
#define STARTER_OPTION_1    SPECIES_CHIMCHAR
#define STARTER_OPTION_2    SPECIES_PIPLUP

#define OAM_MAIN_START 0
#define OAM_MAIN_END   128
#define OAM_SUB_START  0
#define OAM_SUB_END    128

#define OAM_AFFINE_MAIN_START 0
#define OAM_AFFINE_MAIN_END   32
#define OAM_AFFINE_SUB_START  0
#define OAM_AFFINE_SUB_END    32

#define OAM_NUM_BYTES               32
#define OAM_VRAM_TRANSFER_MAIN_SIZE (0x14000)
#define OAM_VRAM_TRANSFER_SUB_SIZE  (0x4000)

#define TRANSPARENT_DEPTH      0x7FFF
#define TRANSPARENT_POLYGON_ID 63

// Coordinates for the camera viewport of the rendered 3D scene
#define VIEWPORT_LOWER_LEFT_X  0
#define VIEWPORT_LOWER_LEFT_Y  0
#define VIEWPORT_UPPER_RIGHT_X 255
#define VIEWPORT_UPPER_RIGHT_Y 191

#define TEXT_POS_X   4
#define TEXT_POS_Y   19
#define TEXT_COLUMNS 23
#define TEXT_ROWS    4

#define FRAME_PALETTE_INDEX      2
#define FRAME_TEXT_START         512
#define FRAME_TEXT_PALETTE_INDEX 0

#define POKEMON_SPRITE_CHAR_SIZE  0x8000
#define POKEMON_SPRITE_PLTT_SIZE  0x80
#define POKEMON_SPRITE_POS_X      128
#define POKEMON_SPRITE_POS_Y      96
#define POKEMON_SPRITE_POS_Z      1023
#define POKEMON_SPRITE_POLYGON_ID 0

#define CHOOSE_STARTER_3D_GRAPHICS_NUM 6

enum ChoiceStep {
    CHOICE_STEP_BLEND_BGS = 0,
    CHOICE_STEP_PLAY_BAG_NOISE,
    CHOICE_STEP_SHOW_3D_GRAPHICS,
    CHOICE_STEP_CHOOSE_POKEBALL,
    CHOICE_STEP_CONFIRM_POKEBALL,
    CHOICE_STEP_FINISH,
};

enum ChooseStarterStep {
    CHOOSE_STARTER_STEP_START_CAMERA_MOVEMENT = 0,
    CHOOSE_STARTER_STEP_WAIT_FOR_CAMERA_MOVEMENT_FINISH,
    CHOOSE_STARTER_STEP_UPDATE_CURSOR_POSITION,
    CHOOSE_STARTER_STEP_PRINT_THESE_ARE_POKE_BALLS_TEXT,
    CHOOSE_STARTER_STEP_DELETE_THESE_ARE_POKE_BALLS_TEXT,
    CHOOSE_STARTER_STEP_PRINT_NOW_CHOOSE_TEXT,
    CHOOSE_STARTER_STEP_DELETE_NOW_CHOOSE_TEXT,
    CHOOSE_STARTER_STEP_SHOW_CURSOR,
    CHOOSE_STARTER_STEP_CHANGE_POKEBALL,
};

enum CursorPosition {
    CURSOR_POSITION_LEFT = 0,
    CURSOR_POSITION_CENTER,
    CURSOR_POSITION_RIGHT,
};

typedef struct ChooseStarter3DGraphics {
    NNSG3dRenderObj renderObj;
    void *modelRes;
    NNSG3dResMdlSet *modelSet;
    NNSG3dResMdl *model;
    NNSG3dResTex *texture;
    void *animationRes;
    void *animation;
    NNSG3dAnmObj *animationObj;
    fx32 animationFrame;
    BOOL isVisible;
    VecFx32 position;
    VecFx32 scale;
    u16 xRotation;
    u16 yRotation;
    u16 zRotation;
} ChooseStarter3DGraphics;

typedef struct ChooseStarterMovement {
    s32 frameCount;
    s32 frameCountIncrement;
    s32 frameCountRange;
    s32 frameCountMax;
} ChooseStarterMovement;

typedef struct ChooseStarterCameraMovement {
    ChooseStarterMovement xRotation;
    ChooseStarterMovement distance;
    ChooseStarterMovement zTarget;
    Camera *camera;
    VecFx32 *target;
    s32 frameCount;
    BOOL finished;
    SysTask *movementTask;
} ChooseStarterCameraMovement;

typedef struct ChooseStarterRotation {
    fx32 verticalOffset;
    fx32 verticalOffsetMultiplier;
    int frameCountMax;
    int frameCount;
} ChooseStarterRotation;

typedef struct ChooseStarterCursor {
    Sprite *sprite;
    SpriteResource *resources[6];
    VecFx32 position;
    SysTask *movementTask;
    ChooseStarterRotation starterRotation;
} ChooseStarterCursor;

typedef struct StarterPreviewAnimation {
    ChooseStarterMovement x;
    ChooseStarterMovement y;
    ChooseStarterMovement scale;
    int frameCount;
    int frameCountIncrement;
} StarterPreviewAnimation;

typedef struct StarterPreviewWindow {
    SoftwareSpriteChars *spriteChars;
    SoftwareSpritePalette *spritePalette;
    SoftwareSprite *sprite;
    void *charDataPtr;
    void *paletteDataPtr;
    NNSG2dCharacterData *charData;
    NNSG2dPaletteData *paletteData;
    StarterPreviewAnimation previewAnimation;
    SysTask *movementTask;
} StarterPreviewWindow;

typedef struct StarterPreviewGraphics {
    PokemonSprite *sprite;
    StarterPreviewAnimation previewAnimation;
    SysTask *movementTask;
} StarterPreviewGraphics;

typedef struct ChooseStarterApp {
    enum ChoiceStep choiceStep;
    enum ChooseStarterStep chooseStarterStep;
    BOOL disableCursorMovement;
    int delayFrameCount;
    ChooseStarterCameraMovement cameraMovement;
    enum CursorPosition cursorPosition;
    int selectionMatrix[NUM_STARTER_OPTIONS][3];
    int otherSelectionMatrix[NUM_STARTER_OPTIONS][2];
    BgConfig *bgConfig;
    Window *messageWindow;
    Window *subplaneWindows[NUM_STARTER_OPTIONS];
    int subplaneWindowIndex;
    String *string;
    WindowTemplate confirmationMenuWindowTemplate;
    Menu *confirmationMenu;
    G2dRenderer g2dRenderer;
    SpriteList *spriteList;
    SpriteResourceCollection *spriteResourceCollection[6];
    PokemonSpriteManager *spriteManager;
    PokemonSprite *sprites[NUM_STARTER_OPTIONS];
    StarterPreviewGraphics previewGraphics;
    NNSFndAllocator allocator;
    ChooseStarter3DGraphics starter3DGraphics[CHOOSE_STARTER_3D_GRAPHICS_NUM];
    Camera *camera;
    VecFx32 cameraTarget;
    ChooseStarterCursor cursor;
    GXRgb edgeMarkings[8];
    SoftwareSpriteManager *spriteDisplay;
    StarterPreviewWindow previewWindow;
    int messageFrame;
    u32 textFrameDelay;
    u8 messagePrinterID;
    u8 unk_709[3];
} ChooseStarterApp;

void ChooseStarterAppMainCallback(void *data);
void StartFadeIn(ChooseStarterApp *app);
void StartFadeOut(ChooseStarterApp *app);
BOOL IsFadeDone(ChooseStarterApp *app);
u16 GetSelectedSpecies(u16 cursorPosition);
BOOL IsSelectionMade(ChooseStarterApp *app, enum HeapID heapID);
void UpdateGraphics(ChooseStarterApp *app, enum HeapID heapID);
void DrawScene(ChooseStarterApp *app);
void SetupDrawing(ChooseStarterApp *app, enum HeapID heapID);
void DeleteDrawing(void);
void SetupVRAMBank(void);
void SetupOAM(enum HeapID heapID);
void Setup3D(ChooseStarterApp *app);
void ResetFrameVRAMStates(void);
void SetupBGs(BgConfig *bgConfig, enum HeapID heapID);
void DeleteBGs(BgConfig *bgConfig);
void MakeMessageWindow(ChooseStarterApp *app, enum HeapID heapID);
void DeleteMessageWindow(ChooseStarterApp *app);
u8 SetMessageWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay);
u8 PrintMessageToWindow(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay, String **string);
void DeleteStringBuffer(ChooseStarterApp *app);
void MakeSubplaneWindows(ChooseStarterApp *app, enum HeapID heapID);
void DeleteSubplaneWindows(ChooseStarterApp *app);
void SetSubplaneWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor);
void DeleteSubplaneWindow(ChooseStarterApp *app);
void MakeConfirmationWindow(ChooseStarterApp *app, enum HeapID heapID);
void MakePokemonSprites(ChooseStarterApp *app, enum HeapID heapID);
void DeletePokemonSprites(ChooseStarterApp *app);
void MakeSpriteDisplay(ChooseStarterApp *app, enum HeapID heapID);
void DeleteSpriteDisplay(ChooseStarterApp *app);
void MakeCellActors(ChooseStarterApp *app, enum HeapID heapID);
void DeleteCellActors(ChooseStarterApp *app);
void MakeCamera(ChooseStarterApp *app, enum HeapID heapID);
void SetupCamera(Camera *camera, VecFx32 *target);
void DeleteCamera(ChooseStarterApp *app);
void Make3DGraphics(ChooseStarterApp *app, enum HeapID heapID);
void Delete3DGraphics(ChooseStarterApp *app);
void Draw3DGraphicsWithLightAndColor(ChooseStarterApp *app);
void MakeCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID);
void DeleteCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor);
void AttachCursorCellActor(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID);
void DeleteCursorCellActor(ChooseStarterCursor *cursor);
void ShowCursor(ChooseStarterCursor *cursor, BOOL show);
void SetCursorPosition(ChooseStarterCursor *cursor, int x, int y);
void MakeSelectionMatrices(ChooseStarterApp *app);
void SetSelectionMatrixObjects(ChooseStarterApp *app);
void AdvancePokeballChoiceGraphics(ChooseStarterApp *app, enum HeapID heapID);
void UpdateSelectedPokeballAnimation(ChooseStarterApp *app);
void UpdateCursorPosition(ChooseStarterApp *app);
void AdvancePokeballConfirmGraphics(ChooseStarterApp *app, enum HeapID heapID);
void MakePokemonSprite(PokemonSprite **sprite, ChooseStarterApp *app, int species);
void Delete3DGraphic(ChooseStarter3DGraphics *starter3DGraphics, NNSFndAllocator *allocator);
void Draw3DGraphics(ChooseStarter3DGraphics *starter3DGraphics);
void Set3DGraphicsIsVisible(ChooseStarter3DGraphics *starter3DGraphics, BOOL isVisible);
void Set3DGraphicsPosition(ChooseStarter3DGraphics *starter3DGraphics, fx32 x, fx32 y, fx32 z);
void Set3DGraphicsScale(ChooseStarter3DGraphics *starter3DGraphics, fx32 x, fx32 y, fx32 z);
void Set3DGraphicsRotation(ChooseStarter3DGraphics *starter3DGraphics, u16 x, u16 y, u16 z);
BOOL Advance3DGraphicsAnimationIfNotLastFrame(ChooseStarter3DGraphics *starter3DGraphics);
void Advance3DGraphicsAnimationOnLoop(ChooseStarter3DGraphics *starter3DGraphics);
void Set3DGraphicsAnimationFrame(ChooseStarter3DGraphics *starter3DGraphics, fx32 frame);
void Load3DGraphicsModel(ChooseStarter3DGraphics *starter3DGraphics, int narcMemberIdx, enum HeapID heapID);
void Load3DGraphicsAnimation(ChooseStarter3DGraphics *starter3DGraphics, int narcMemberIdx, enum HeapID heapID, NNSFndAllocator *allocator);
void MakePreviewWindow(StarterPreviewWindow *previewWindow, ChooseStarterApp *app, enum HeapID heapID);
void DeletePreviewWindow(StarterPreviewWindow *previewWindow);
void ShowPreviewWindow(StarterPreviewWindow *previewWindow, BOOL show);
void StartPreviewWindowMovement(StarterPreviewWindow *previewWindow, fx32 xStart, fx32 xEnd, fx32 yStart, fx32 yEnd, fx32 scaleStart, fx32 scaleEnd, int frameCountMax);
void StartOtherPreviewMovement(StarterPreviewWindow *previewWindow);
void AdvancePreviewMovement(SysTask *task, void *previewWindowParam);
BOOL HasPreviewWindowMovementFinished(StarterPreviewWindow *previewWindow);
void StartPreviewWindowAndGraphicsMovements(ChooseStarterApp *app);
void StartOtherPreviewWindowAndGraphicsMovements(ChooseStarterApp *app);
BOOL HasAppPreviewWindowMovementFinished(ChooseStarterApp *app);
void StartPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics, PokemonSprite *sprite, fx32 xStart, fx32 xEnd, fx32 yStart, fx32 yEnd, fx32 scaleStart, fx32 scaleEnd, int frameCount);
void StartOtherPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics);
void AdvancePreviewGraphicsMovement(SysTask *task, void *previewGraphicsParam);
void ChangePokeballChoice(ChooseStarterApp *app);
void AdvanceChoiceStep(ChooseStarterApp *app, int advanceAmount);
enum ChoiceStep GetChoiceStep(ChooseStarterApp *app);
void SetupStarterMovement(ChooseStarterMovement *starterMovement, s32 start, s32 end, s32 frameCountMax);
BOOL AdvanceStarterMovement(ChooseStarterMovement *starterMovement, s32 frameCount);
void SetupStarterRotation(ChooseStarterRotation *starterRotation, fx32 verticalOffsetMultiplier, int frameCountMax);
void AdvanceCursorMovementRotation(ChooseStarterRotation *starterRotation);
void StartCameraMovement(ChooseStarterCameraMovement *cameraMovement, Camera *camera, VecFx32 *target);
void AdvanceCameraMovement(SysTask *task, void *cameraMovementParam);
BOOL HasCameraMovementFinished(ChooseStarterCameraMovement *cameraMovement);
void StartCursorMovement(ChooseStarterCursor *cursor);
void AdvanceCursorMovement(SysTask *task, void *cursorParam);
void StopCursorMovement(ChooseStarterCursor *cursor);

BOOL ChooseStarter_Init(ApplicationManager *appMan, int *param1);

enum ChooseStarterAppState {
    CHOOSE_STARTER_MAIN_FADE_IN = 0,
    CHOOSE_STARTER_MAIN_WAIT_FADE_IN,
    CHOOSE_STARTER_MAIN_LOOP,
    CHOOSE_STARTER_MAIN_FADE_OUT,
    CHOOSE_STARTER_MAIN_WAIT_FADE_OUT,
};

BOOL ChooseStarter_Main(ApplicationManager *appMan, int *state);

BOOL ChooseStarter_Exit(ApplicationManager *appMan, int *param1);

void ChooseStarterAppMainCallback(void *data);

void StartFadeIn(ChooseStarterApp *app);

void StartFadeOut(ChooseStarterApp *app);

BOOL IsFadeDone(ChooseStarterApp *app);

void SetupDrawing(ChooseStarterApp *app, enum HeapID heap);

void DeleteDrawing(void);

void SetupVRAMBank(void);

void SetupOAM(enum HeapID heapID);

void Setup3D(ChooseStarterApp *app);

void ResetFrameVRAMStates(void);

void SetupBGs(BgConfig *bgConfig, enum HeapID heapID);

void DeleteBGs(BgConfig *bgConfig);

void MakeMessageWindow(ChooseStarterApp *app, enum HeapID heapID);

void DeleteMessageWindow(ChooseStarterApp *app);

void MakePokemonSprites(ChooseStarterApp *app, enum HeapID heapID);

void MakePokemonSprite(PokemonSprite **sprite, ChooseStarterApp *app, int species);

void DeletePokemonSprites(ChooseStarterApp *app);

void MakeSpriteDisplay(ChooseStarterApp *app, enum HeapID heapID);

void DeleteSpriteDisplay(ChooseStarterApp *app);

void MakeCellActors(ChooseStarterApp *app, enum HeapID heapID);

void DeleteCellActors(ChooseStarterApp *app);

void Load3DGraphics(ChooseStarter3DGraphics *starter3DGraphics, int modelNarcMemberIdx, int animNarcMemberIdx, enum HeapID heapID, NNSFndAllocator *allocator);

void Load3DGraphicsWithoutAnimation(ChooseStarter3DGraphics *starter3DGraphics, int modelNarcMemberIdx, enum HeapID heapID);

void Load3DGraphicsModel(ChooseStarter3DGraphics *starter3DGraphics, int narcMemberIdx, enum HeapID heapID);

void Load3DGraphicsAnimation(ChooseStarter3DGraphics *starter3DGraphics, int narcMemberIdx, enum HeapID heapID, NNSFndAllocator *allocator);

void Delete3DGraphic(ChooseStarter3DGraphics *starter3DGraphic, NNSFndAllocator *allocator);

void Draw3DGraphics(ChooseStarter3DGraphics *starter3DGraphics);

void Set3DGraphicsIsVisible(ChooseStarter3DGraphics *starter3DGraphics, BOOL isVisible);

void Set3DGraphicsPosition(ChooseStarter3DGraphics *starter3DGraphics, fx32 x, fx32 y, fx32 z);

void Set3DGraphicsScale(ChooseStarter3DGraphics *starter3DGraphics, fx32 x, fx32 y, fx32 z);

void Set3DGraphicsRotation(ChooseStarter3DGraphics *starter3DGraphics, u16 x, u16 y, u16 z);

BOOL Advance3DGraphicsAnimationIfNotLastFrame(ChooseStarter3DGraphics *starter3DGraphics);

void Advance3DGraphicsAnimationOnLoop(ChooseStarter3DGraphics *starter3DGraphics);

void Set3DGraphicsAnimationFrame(ChooseStarter3DGraphics *starter3DGraphics, fx32 frame);

void Make3DGraphics(ChooseStarterApp *app, enum HeapID heapID);

void Delete3DGraphics(ChooseStarterApp *app);

void Draw3DGraphicsWithLightAndColor(ChooseStarterApp *app);

BOOL IsSelectionMade(ChooseStarterApp *app, enum HeapID heapID);

void UpdateGraphics(ChooseStarterApp *app, enum HeapID heapID);

void DrawScene(ChooseStarterApp *app);

void MakeCamera(ChooseStarterApp *app, enum HeapID heapID);

void SetupCamera(Camera *camera, VecFx32 *target);

void DeleteCamera(ChooseStarterApp *app);

void MakeSelectionMatrices(ChooseStarterApp *app);

void SetSelectionMatrixObjects(ChooseStarterApp *app);

void ChangePokeballChoice(ChooseStarterApp *app);

void AdvanceChoiceStep(ChooseStarterApp *app, int advanceAmount);

enum ChoiceStep GetChoiceStep(ChooseStarterApp *app);

void AdvancePokeballChoiceGraphics(ChooseStarterApp *app, enum HeapID heapID);

void UpdateSelectedPokeballAnimation(ChooseStarterApp *app);

void UpdateCursorPosition(ChooseStarterApp *app);

void AdvancePokeballConfirmGraphics(ChooseStarterApp *app, enum HeapID heapID);

u8 SetMessageWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay)
{
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, bankID, heapID);
    GF_ASSERT(msgLoader);
    String *string = MessageLoader_GetNewString(msgLoader, entryID);

    Window_FillTilemap(window, 15);
    u8 printerID = Text_AddPrinterWithParamsAndColor(window, FONT_MESSAGE, string, 0, 0, renderDelay, textColor, NULL);
    Window_DrawMessageBoxWithScrollCursor(window, FALSE, FRAME_TEXT_START, FRAME_TEXT_PALETTE_INDEX);

    String_Free(string);
    MessageLoader_Free(msgLoader);

    return printerID;
}

u8 PrintMessageToWindow(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay, String **string)
{
    GF_ASSERT((*string) == NULL);

    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, bankID, heapID);
    GF_ASSERT(msgLoader);

    *string = MessageLoader_GetNewString(msgLoader, entryID);
    Window_FillTilemap(window, 15);
    u8 printerID = Text_AddPrinterWithParamsAndColor(window, FONT_MESSAGE, *string, 0, 0, renderDelay, textColor, NULL);

    Window_DrawMessageBoxWithScrollCursor(window, FALSE, FRAME_TEXT_START, FRAME_TEXT_PALETTE_INDEX);
    MessageLoader_Free(msgLoader);

    return printerID;
}

void DeleteStringBuffer(ChooseStarterApp *app)
{
    String_Free(app->string);
    app->string = NULL;
}

void MakeConfirmationWindow(ChooseStarterApp *app, enum HeapID heapID)
{
    app->confirmationMenuWindowTemplate.bgLayer = 1;
    app->confirmationMenuWindowTemplate.tilemapLeft = 23;
    app->confirmationMenuWindowTemplate.tilemapTop = 12;
    app->confirmationMenuWindowTemplate.width = 5;
    app->confirmationMenuWindowTemplate.height = 4;
    app->confirmationMenuWindowTemplate.palette = 3;
    app->confirmationMenuWindowTemplate.baseTile = ((18 + 12) + 9 + 128);

    LoadStandardWindowGraphics(app->bgConfig, BG_LAYER_MAIN_1, 512 + (18 + 12) + 128, 1, 0, heapID);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(3), heapID);
}

void SetupStarterMovement(ChooseStarterMovement *starterMovement, s32 start, s32 end, s32 frameCountMax)
{
    starterMovement->frameCount = start;
    starterMovement->frameCountIncrement = start;
    starterMovement->frameCountRange = end - start;
    starterMovement->frameCountMax = frameCountMax;
}

BOOL AdvanceStarterMovement(ChooseStarterMovement *starterMovement, s32 frameCount)
{
    BOOL hasFrameCountReachedMax;

    if (frameCount >= starterMovement->frameCountMax) {
        hasFrameCountReachedMax = TRUE;
    } else {
        hasFrameCountReachedMax = FALSE;
    }

    s32 newCurrent = starterMovement->frameCountRange * frameCount;
    newCurrent = newCurrent / starterMovement->frameCountMax;
    newCurrent += starterMovement->frameCountIncrement;

    starterMovement->frameCount = newCurrent;

    return hasFrameCountReachedMax;
}

void StartCameraMovement(ChooseStarterCameraMovement *cameraMovement, Camera *camera, VecFx32 *target)
{
    GF_ASSERT(cameraMovement->movementTask == NULL);

    SetupStarterMovement(&cameraMovement->xRotation, (-30 * 0xffff) / 360, (-50 * 0xffff) / 360, 6);
    SetupStarterMovement(&cameraMovement->distance, 300 << FX32_SHIFT, 200 << FX32_SHIFT, 6);
    SetupStarterMovement(&cameraMovement->zTarget, 0, 36 * FX32_ONE, 6);

    cameraMovement->finished = FALSE;
    cameraMovement->camera = camera;
    cameraMovement->target = target;
    cameraMovement->frameCount = 0;

    SysTask_Start(AdvanceCameraMovement, cameraMovement, 0);
}

void AdvanceCameraMovement(SysTask *task, void *cameraMovementParam)
{
    ChooseStarterCameraMovement *cameraMovement = cameraMovementParam;
    CameraAngle angle;

    BOOL hasFrameCountReachedMax = AdvanceStarterMovement(&cameraMovement->xRotation, cameraMovement->frameCount);
    AdvanceStarterMovement(&cameraMovement->distance, cameraMovement->frameCount);
    AdvanceStarterMovement(&cameraMovement->zTarget, cameraMovement->frameCount);

    // changing to designated initializers breaks the checksum.
    angle.x = cameraMovement->xRotation.frameCount;
    angle.y = 0;
    angle.z = 0;

    Camera_SetAngleAroundTarget(&angle, cameraMovement->camera);
    Camera_SetDistance(cameraMovement->distance.frameCount, cameraMovement->camera);

    cameraMovement->target->z = cameraMovement->zTarget.frameCount;
    cameraMovement->frameCount++;

    if (hasFrameCountReachedMax == TRUE) {
        SysTask_Done(task);
        cameraMovement->movementTask = NULL;
        cameraMovement->finished = TRUE;
    }
}

BOOL HasCameraMovementFinished(ChooseStarterCameraMovement *cameraMovement)
{
    return cameraMovement->finished;
}

void MakeCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID)
{
    cursor->resources[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTiles(app->spriteResourceCollection[SPRITE_RESOURCE_CHAR], 82, 10, 0, 10, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(cursor->resources[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(cursor->resources[SPRITE_RESOURCE_CHAR]);

    cursor->resources[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPalette(app->spriteResourceCollection[SPRITE_RESOURCE_PLTT], 82, 11, 0, 11, NNS_G2D_VRAM_TYPE_2DMAIN, 1, heapID);

    SpriteTransfer_RequestPlttFreeSpace(cursor->resources[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(cursor->resources[SPRITE_RESOURCE_PLTT]);

    cursor->resources[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_Add(app->spriteResourceCollection[SPRITE_RESOURCE_CELL], 82, 12, 0, 12, 2, heapID);
    cursor->resources[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_Add(app->spriteResourceCollection[SPRITE_RESOURCE_ANIM], 82, 13, 0, 13, 3, heapID);
}

void DeleteCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor)
{
    SpriteTransfer_ResetCharTransfer(cursor->resources[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(cursor->resources[SPRITE_RESOURCE_PLTT]);

    SpriteResourceCollection_Remove(app->spriteResourceCollection[SPRITE_RESOURCE_CHAR], cursor->resources[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(app->spriteResourceCollection[SPRITE_RESOURCE_PLTT], cursor->resources[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(app->spriteResourceCollection[SPRITE_RESOURCE_CELL], cursor->resources[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(app->spriteResourceCollection[SPRITE_RESOURCE_ANIM], cursor->resources[SPRITE_RESOURCE_ANIM]);
}

void AttachCursorCellActor(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID)
{
    SpriteResourcesHeader cursorResource;
    SpriteListTemplate cursorCellParams;

    SpriteResourcesHeader_Init(&cursorResource, 10, 11, 12, 13, 0xffffffff, 0xffffffff, 0, 1, app->spriteResourceCollection[SPRITE_RESOURCE_CHAR], app->spriteResourceCollection[SPRITE_RESOURCE_PLTT], app->spriteResourceCollection[SPRITE_RESOURCE_CELL], app->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    // changing to designated initializers breaks the checksum.
    cursorCellParams.list = app->spriteList;
    cursorCellParams.resourceData = &cursorResource;
    cursorCellParams.priority = 32;
    cursorCellParams.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    cursorCellParams.heapID = heapID;

    cursorCellParams.position.x = 0;
    cursorCellParams.position.y = 0;

    cursor->sprite = SpriteList_Add(&cursorCellParams);
    Sprite_SetDrawFlag(cursor->sprite, FALSE);

    cursor->position.x = 0;
    cursor->position.y = 0;
}

void DeleteCursorCellActor(ChooseStarterCursor *cursor)
{
    Sprite_Delete(cursor->sprite);
}

void SetupStarterRotation(ChooseStarterRotation *starterRotation, fx32 verticalOffsetMultiplier, int frameCountMax)
{
    starterRotation->verticalOffset = 0;
    starterRotation->verticalOffsetMultiplier = verticalOffsetMultiplier;
    starterRotation->frameCountMax = frameCountMax;
    starterRotation->frameCount = 0;
}

void AdvanceCursorMovementRotation(ChooseStarterRotation *starterRotation)
{
    int calculation = ((360 * 0xffff) / 360) * starterRotation->frameCount;
    u16 rotation = calculation / starterRotation->frameCountMax;

    starterRotation->verticalOffset = FX_Mul(FX_SinIdx(rotation), starterRotation->verticalOffsetMultiplier);
    starterRotation->frameCount = (starterRotation->frameCount + 1) % starterRotation->frameCountMax;
}

void StartCursorMovement(ChooseStarterCursor *cursor)
{
    GF_ASSERT(cursor->movementTask == NULL);

    SetupStarterRotation(&cursor->starterRotation, 8 * FX32_ONE, 32);
    cursor->movementTask = SysTask_Start(AdvanceCursorMovement, cursor, 0);
}

void AdvanceCursorMovement(SysTask *task, void *cursorParam)
{
    ChooseStarterCursor *cursor = cursorParam;

    AdvanceCursorMovementRotation(&cursor->starterRotation);

    VecFx32 newPosition = cursor->position;
    newPosition.y += cursor->starterRotation.verticalOffset;

    Sprite_SetPosition(cursor->sprite, &newPosition);
}

void StopCursorMovement(ChooseStarterCursor *cursor)
{
    if (cursor->movementTask) {
        SysTask_Done(cursor->movementTask);
        cursor->movementTask = NULL;
    }
}

void ShowCursor(ChooseStarterCursor *cursor, BOOL show)
{
    Sprite_SetDrawFlag(cursor->sprite, show);
}

void SetCursorPosition(ChooseStarterCursor *cursor, int x, int y)
{
    cursor->position.x = x << FX32_SHIFT;
    cursor->position.y = y << FX32_SHIFT;
}

void MakePreviewWindow(StarterPreviewWindow *previewWindow, ChooseStarterApp *app, enum HeapID heapID)
{
    SoftwareSpritePaletteTemplate spritePaletteTemplate;
    SoftwareSpriteTemplate spriteTemplate;

    previewWindow->charDataPtr = Graphics_GetCharData(NARC_INDEX_GRAPHIC__EV_POKESELECT, 14, 0, &previewWindow->charData, heapID);
    previewWindow->paletteDataPtr = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__EV_POKESELECT, 15, &previewWindow->paletteData, heapID);

    SoftwareSpriteCharsTemplate spriteCharsTemplate = {
        .softSpriteMan = app->spriteDisplay,
        .charsData = previewWindow->charData
    };

    previewWindow->spriteChars = SoftwareSprite_LoadChars(&spriteCharsTemplate);

    // changing to designated initializers breaks the checksum.
    spritePaletteTemplate.softSpriteMan = app->spriteDisplay;
    spritePaletteTemplate.paletteData = previewWindow->paletteData;
    spritePaletteTemplate.paletteSlot = 1;

    previewWindow->spritePalette = SoftwareSprite_LoadPalette(&spritePaletteTemplate);

    // changing to designated initializers breaks the checksum.
    spriteTemplate.softSpriteMan = app->spriteDisplay;
    spriteTemplate.chars = previewWindow->spriteChars;
    spriteTemplate.palette = previewWindow->spritePalette;
    spriteTemplate.xPos = 0;
    spriteTemplate.yPos = 0;
    spriteTemplate.rotation = 0;
    spriteTemplate.alpha = 31;
    spriteTemplate.priority = 1022;
    spriteTemplate.paletteSlot = 0;

    previewWindow->sprite = SoftwareSprite_Load(&spriteTemplate);

    SoftwareSprite_SetVisible(previewWindow->sprite, FALSE);
    SoftwareSprite_SetCenter(previewWindow->sprite, 64, 64);
}

void DeletePreviewWindow(StarterPreviewWindow *previewWindow)
{
    SoftwareSprite_Reset(previewWindow->sprite);
    SoftwareSprite_FreeChars(previewWindow->spriteChars);
    SoftwareSprite_FreePalette(previewWindow->spritePalette);
    Heap_Free(previewWindow->charDataPtr);
    Heap_Free(previewWindow->paletteDataPtr);
}

void ShowPreviewWindow(StarterPreviewWindow *previewWindow, BOOL show)
{
    SoftwareSprite_SetVisible(previewWindow->sprite, show);
}

void StartPreviewWindowMovement(StarterPreviewWindow *previewWindow, fx32 xStart, fx32 xEnd, fx32 yStart, fx32 yEnd, fx32 scaleStart, fx32 scaleEnd, int frameCountMax)
{
    GF_ASSERT(previewWindow->movementTask == NULL);

    SetupStarterMovement(&previewWindow->previewAnimation.x, xStart, xEnd, frameCountMax);
    SetupStarterMovement(&previewWindow->previewAnimation.y, yStart, yEnd, frameCountMax);
    SetupStarterMovement(&previewWindow->previewAnimation.scale, scaleStart, scaleEnd, frameCountMax);

    previewWindow->previewAnimation.frameCount = 0;
    previewWindow->previewAnimation.frameCountIncrement = 1;
    previewWindow->movementTask = SysTask_Start(AdvancePreviewMovement, previewWindow, 0);
}

void StartOtherPreviewMovement(StarterPreviewWindow *previewWindow)
{
    GF_ASSERT(previewWindow->movementTask == NULL);

    previewWindow->previewAnimation.frameCountIncrement = -2;

    if (previewWindow->previewAnimation.frameCount >= previewWindow->previewAnimation.x.frameCountMax) {
        previewWindow->previewAnimation.frameCount = previewWindow->previewAnimation.x.frameCountMax + previewWindow->previewAnimation.frameCountIncrement;
    }

    previewWindow->movementTask = SysTask_Start(AdvancePreviewMovement, previewWindow, 0);
}

void AdvancePreviewMovement(SysTask *task, void *previewWindowParam)
{
    StarterPreviewWindow *previewWindow = previewWindowParam;

    BOOL hasFrameCountReachedMax = AdvanceStarterMovement(&previewWindow->previewAnimation.x, previewWindow->previewAnimation.frameCount);

    AdvanceStarterMovement(&previewWindow->previewAnimation.y, previewWindow->previewAnimation.frameCount);
    AdvanceStarterMovement(&previewWindow->previewAnimation.scale, previewWindow->previewAnimation.frameCount);

    fx32 x = previewWindow->previewAnimation.x.frameCount - (64 * FX32_ONE);
    fx32 y = previewWindow->previewAnimation.y.frameCount - (64 * FX32_ONE);

    SoftwareSprite_SetPosition(previewWindow->sprite, x >> FX32_SHIFT, y >> FX32_SHIFT);
    SoftwareSprite_SetScalingFactors(previewWindow->sprite, previewWindow->previewAnimation.scale.frameCount, previewWindow->previewAnimation.scale.frameCount);

    if (hasFrameCountReachedMax == TRUE || previewWindow->previewAnimation.frameCount < 0) {
        SysTask_Done(task);
        previewWindow->movementTask = NULL;
    }

    previewWindow->previewAnimation.frameCount += previewWindow->previewAnimation.frameCountIncrement;
}

BOOL HasPreviewWindowMovementFinished(StarterPreviewWindow *previewWindow)
{
    if (previewWindow->movementTask) {
        return FALSE;
    }

    return TRUE;
}

void StartPreviewWindowAndGraphicsMovements(ChooseStarterApp *app)
{
    fx32 xStart = app->otherSelectionMatrix[app->cursorPosition][0] << FX32_SHIFT;
    fx32 yStart = (app->otherSelectionMatrix[app->cursorPosition][1] + 48) << FX32_SHIFT;

    StartPreviewWindowMovement(&app->previewWindow, xStart, 128 << FX32_SHIFT, yStart, 96 << FX32_SHIFT, FX32_CONST(0.40f), FX32_CONST(1.0f), 6);
    StartPreviewGraphicsMovement(&app->previewGraphics, app->sprites[app->cursorPosition], xStart, 128 << FX32_SHIFT, yStart, 96 << FX32_SHIFT, FX32_CONST(0.40f), FX32_CONST(1.0f), 6);
}

void StartOtherPreviewWindowAndGraphicsMovements(ChooseStarterApp *app)
{
    StartOtherPreviewMovement(&app->previewWindow);
    StartOtherPreviewGraphicsMovement(&app->previewGraphics);
}

BOOL HasAppPreviewWindowMovementFinished(ChooseStarterApp *app)
{
    return HasPreviewWindowMovementFinished(&app->previewWindow);
}

void StartPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics, PokemonSprite *sprite, fx32 xStart, fx32 xEnd, fx32 yStart, fx32 yEnd, fx32 scaleStart, fx32 scaleEnd, int frameCountMax)
{
    GF_ASSERT(previewGraphics->movementTask == NULL);

    SetupStarterMovement(&previewGraphics->previewAnimation.x, xStart, xEnd, frameCountMax);
    SetupStarterMovement(&previewGraphics->previewAnimation.y, yStart, yEnd, frameCountMax);
    SetupStarterMovement(&previewGraphics->previewAnimation.scale, scaleStart, scaleEnd, frameCountMax);

    previewGraphics->sprite = sprite;
    previewGraphics->previewAnimation.frameCount = 0;
    previewGraphics->previewAnimation.frameCountIncrement = 1;
    previewGraphics->movementTask = SysTask_Start(AdvancePreviewGraphicsMovement, previewGraphics, 0);
}

void StartOtherPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics)
{
    GF_ASSERT(previewGraphics->movementTask == NULL);

    previewGraphics->previewAnimation.frameCountIncrement = -2;

    if (previewGraphics->previewAnimation.frameCount >= previewGraphics->previewAnimation.x.frameCountMax) {
        previewGraphics->previewAnimation.frameCount = previewGraphics->previewAnimation.x.frameCountMax + previewGraphics->previewAnimation.frameCountIncrement;
    }

    previewGraphics->movementTask = SysTask_Start(AdvancePreviewGraphicsMovement, previewGraphics, 0);
}

void AdvancePreviewGraphicsMovement(SysTask *task, void *previewGraphicsParam)
{
    StarterPreviewGraphics *previewGraphics = previewGraphicsParam;

    BOOL hasFrameCountReachedMax = AdvanceStarterMovement(&previewGraphics->previewAnimation.x, previewGraphics->previewAnimation.frameCount);

    AdvanceStarterMovement(&previewGraphics->previewAnimation.y, previewGraphics->previewAnimation.frameCount);
    AdvanceStarterMovement(&previewGraphics->previewAnimation.scale, previewGraphics->previewAnimation.frameCount);

    u32 scale = FX_Mul(0x100 * FX32_ONE, previewGraphics->previewAnimation.scale.frameCount) >> FX32_SHIFT;

    PokemonSprite_SetAttribute(previewGraphics->sprite, MON_SPRITE_X_CENTER, previewGraphics->previewAnimation.x.frameCount >> FX32_SHIFT);
    PokemonSprite_SetAttribute(previewGraphics->sprite, MON_SPRITE_Y_CENTER, previewGraphics->previewAnimation.y.frameCount >> FX32_SHIFT);
    PokemonSprite_SetAttribute(previewGraphics->sprite, MON_SPRITE_SCALE_X, scale);
    PokemonSprite_SetAttribute(previewGraphics->sprite, MON_SPRITE_SCALE_Y, scale);

    if (hasFrameCountReachedMax == TRUE || previewGraphics->previewAnimation.frameCount < 0) {
        SysTask_Done(task);
        previewGraphics->movementTask = NULL;
    }

    previewGraphics->previewAnimation.frameCount += previewGraphics->previewAnimation.frameCountIncrement;
}

void MakeSubplaneWindows(ChooseStarterApp *app, enum HeapID heapID);

void DeleteSubplaneWindows(ChooseStarterApp *app);

void SetSubplaneWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor);

void DeleteSubplaneWindow(ChooseStarterApp *app);

u16 GetSelectedSpecies(u16 cursorPosition);
