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

BOOL ChooseStarter_Main(ApplicationManager *appMan, int *state)
{
    ChooseStarterApp *app = ApplicationManager_Data(appMan);
    u16 palette = 0x08C3;

    switch (*state) {
    case CHOOSE_STARTER_MAIN_FADE_IN:
        StartFadeIn(app);
        GX_LoadBGPltt(&palette, 0, sizeof(u16));
        (*state)++;
        break;

    case CHOOSE_STARTER_MAIN_WAIT_FADE_IN:
        if (IsFadeDone(app)) {
            ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
            ResetVisibleHardwareWindows(DS_SCREEN_SUB);
            (*state)++;
        }
        break;

    case CHOOSE_STARTER_MAIN_LOOP:
        BOOL selectionMade = IsSelectionMade(app, HEAP_ID_CHOOSE_STARTER_APP);
        UpdateGraphics(app, HEAP_ID_CHOOSE_STARTER_APP);

        if (selectionMade == TRUE) {
            (*state)++;
        }
        break;

    case CHOOSE_STARTER_MAIN_FADE_OUT:
        StartFadeOut(app);
        (*state)++;
        break;

    case CHOOSE_STARTER_MAIN_WAIT_FADE_OUT:
        if (IsFadeDone(app)) {
            ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
            ResetVisibleHardwareWindows(DS_SCREEN_SUB);

            return TRUE;
        }
        break;
    }

    DrawScene(app);
    return FALSE;
}

BOOL ChooseStarter_Exit(ApplicationManager *appMan, int *param1)
{
    ChooseStarterApp *app = ApplicationManager_Data(appMan);
    ChooseStarterData *data = ApplicationManager_Args(appMan);

    SetVBlankCallback(NULL, NULL);

    data->species = GetSelectedSpecies(app->cursorPosition);

    BOOL touchPadResult = DisableTouchPad();
    GF_ASSERT(touchPadResult == AUTO_SAMPLING_OPERATION_RESULT_SUCCESS);

    DeletePreviewWindow(&app->previewWindow);
    DeleteCursorCellActor(&app->cursor);
    DeleteCursorOAM(app, &app->cursor);
    StopCursorMovement(&app->cursor);

    DeleteCamera(app);
    Delete3DGraphics(app);
    DeleteCellActors(app);
    DeletePokemonSprites(app);
    DeleteSpriteDisplay(app);
    DeleteMessageWindow(app);
    DeleteSubplaneWindows(app);

    DeleteBGs(app->bgConfig);
    Heap_Free(app->bgConfig);
    DeleteDrawing();

    VramTransfer_Free();
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_CHOOSE_STARTER_APP);

    return TRUE;
}

void ChooseStarterAppMainCallback(void *data)
{
    ChooseStarterApp *app = data;

    RenderOam_Transfer();
    Bg_RunScheduledUpdates(app->bgConfig);
    PokemonSpriteManager_UpdateCharAndPltt(app->spriteManager);
    VramTransfer_Process();
}

void StartFadeIn(ChooseStarterApp *app)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_CHOOSE_STARTER_APP);
}

void StartFadeOut(ChooseStarterApp *app)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_CHOOSE_STARTER_APP);
}

BOOL IsFadeDone(ChooseStarterApp *app)
{
    return IsScreenFadeDone();
}

void SetupDrawing(ChooseStarterApp *app, enum HeapID heap)
{
    SetupVRAMBank();
    SetupOAM(heap);
    Setup3D(app);
}

void DeleteDrawing(void)
{
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();

    ResetFrameVRAMStates();
}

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

u8 SetMessageWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay);

u8 PrintMessageToWindow(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor, u32 renderDelay, String **string);

void DeleteStringBuffer(ChooseStarterApp *app);

void MakeConfirmationWindow(ChooseStarterApp *app, enum HeapID heapID);

void SetupStarterMovement(ChooseStarterMovement *starterMovement, s32 start, s32 end, s32 frameCountMax);

BOOL AdvanceStarterMovement(ChooseStarterMovement *starterMovement, s32 frameCount);

void StartCameraMovement(ChooseStarterCameraMovement *cameraMovement, Camera *camera, VecFx32 *target);

void AdvanceCameraMovement(SysTask *task, void *cameraMovementParam);

BOOL HasCameraMovementFinished(ChooseStarterCameraMovement *cameraMovement);

void MakeCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID);

void DeleteCursorOAM(ChooseStarterApp *app, ChooseStarterCursor *cursor);

void AttachCursorCellActor(ChooseStarterApp *app, ChooseStarterCursor *cursor, enum HeapID heapID);

void DeleteCursorCellActor(ChooseStarterCursor *cursor);

void SetupStarterRotation(ChooseStarterRotation *starterRotation, fx32 verticalOffsetMultiplier, int frameCountMax);

void AdvanceCursorMovementRotation(ChooseStarterRotation *starterRotation);

void StartCursorMovement(ChooseStarterCursor *cursor);

void AdvanceCursorMovement(SysTask *task, void *cursorParam);

void StopCursorMovement(ChooseStarterCursor *cursor);

void ShowCursor(ChooseStarterCursor *cursor, BOOL show);

void SetCursorPosition(ChooseStarterCursor *cursor, int x, int y);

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

void StartPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics, PokemonSprite *sprite, fx32 xStart, fx32 xEnd, fx32 yStart, fx32 yEnd, fx32 scaleStart, fx32 scaleEnd, int frameCountMax);

void StartOtherPreviewGraphicsMovement(StarterPreviewGraphics *previewGraphics);

void AdvancePreviewGraphicsMovement(SysTask *task, void *previewGraphicsParam);

void MakeSubplaneWindows(ChooseStarterApp *app, enum HeapID heapID);

void DeleteSubplaneWindows(ChooseStarterApp *app);

void SetSubplaneWindowText(Window *window, enum HeapID heapID, int bankID, int entryID, TextColor textColor);

void DeleteSubplaneWindow(ChooseStarterApp *app);

u16 GetSelectedSpecies(u16 cursorPosition);
