#include "applications/pokedex/crysub.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

/*
 * Pokedex Cry Page Sub Screen
 */

// constants used in this file
#define CRY_COOLDOWN      10
#define BUTTON_RESET      100
#define CRYSUB_GRAPHIC_ID 10000
// switch constants
#define SWITCH_X            64
#define SWITCH_Y            67
#define SWITCH_WIDTH        84
#define SWITCH_HEIGHT       28
#define SWITCH_LABEL_Y      84
#define SWITCH_LABEL_WIDTH  8
#define SWITCH_LABEL_HEIGHT 2
#define SWITCH_THRESHOLD    12
#define SWITCH_ANIM_CHORUS  4
#define SWITCH_ANIM_PAN     0
#define SWITCH_MAX_FRAME    8
// dial constants
#define DIAL_X         51
#define DIAL_Y         157
#define DIAL_R         32
#define DIAL_MAX_POS   88
#define DIAL_ACCURACY  8
#define DIAL_INCREMENT (DIAL_R / DIAL_ACCURACY)
#define DIAL_THRESHOLD 32
// pokeball constants
#define POKEBALL_X        131
#define POKEBALL_Y        99
#define POKEBALL_R        72
#define POKEBALL_X_OFFSET -48
#define POKEBALL_Y_OFFSET -16
// play button constants
#define PLAY_X              180
#define PLAY_Y              131
#define PLAY_WIDTH          48
#define PLAY_HEIGHT         48
#define PLAY_ANIM_UNPRESSED 3
#define PLAY_ANIM_PRESSED   2
#define PLAY_MAX_FRAME      5
// loop button constants
#define LOOP_X              230
#define LOOP_Y              166
#define LOOP_WIDTH          32
#define LOOP_HEIGHT         32
#define LOOP_ANIM_UNPRESSED 6
#define LOOP_ANIM_PRESSED   5
#define LOOP_MAX_FRAME      5

enum CrySubButtons {
    CRYSUB_PLAY = 0,
    CRYSUB_LOOP,
    MAX_CRYSUBBUTTONS,
};

enum CrySubAdjustors {
    CRYSUB_SWITCH = 0,
    CRYSUB_DIAL,
    CRYSUB_POKEBALL,
    MAX_CRYSUBADJUSTORS,
};

enum DialMode {
    DIAL_NONE = 0,
    DIAL_REVERB,
    DIAL_FILTER,
};

enum SwitchMode {
    SWITCH_CHORUS = 0,
    SWITCH_PAN,
    MAX_SWITCHMODE,
};

enum PlayButtonState {
    PLAY_UNPRESSED = 0,
    PLAY_APRESS,
    PLAY_HOLD,
};

typedef struct PokedexCrySubData {
    int *unk_00;
    PokedexSortData *sortData;
    PokedexScreenManager *screenMan;
    int pitch;
} PokedexCrySubData;

typedef struct Context {
    void *applicationData;
    void *pageData;
} Context;

typedef struct PokedexCrySubPageData {
    TouchScreenActions *adjustorTouchScreenActions;
    TouchScreenHitTable *asjustorHitTables;
    Context context;
    TouchScreenHitTable *buttonHitTables;
    TouchScreenActions *buttonTouchScreenActions;
    enum TouchScreenButtonState buttonState[MAX_CRYSUBBUTTONS];
    BOOL pokeballHeld;
    BOOL buttonHeld;
    enum PlayButtonState playButtonState;
    BOOL cryPlaying;
    BOOL switchTouched;
    enum SwitchMode switchMode;
    int switchX;
    int pitch;
    int pan;
    int echoVolume;
    BOOL pokeballActive;
    BOOL dialTouched;
    enum DialMode dialMode;
    int dialX;
    int dialY;
    int dialPosition;
    int dialMagnitude;
    BOOL loop;
    int cryCooldown;
    const SNDWaveData *cryData;
} PokedexCrySubPageData;

typedef struct CrySubButtonData {
    int unpressedAnim;
    int pressedAnim;
    int currentAnim;
    BOOL buttonActive;
    int maxFrame;
    int frame;
} CrySubButtonData;

typedef struct PokedexCrySubGraphics {
    Sprite *dialSprite;
    Sprite *playButtonSprite;
    CrySubButtonData playButtonData;
    Sprite *loopButtonSprite;
    CrySubButtonData loopButtonData;
    Sprite *switchSprite;
    enum SwitchMode switchMode;
    fx32 dummy;
    int numCriesPlayed;
    u16 wheelPosition;
    PokedexTextData *switchLabel[MAX_SWITCHMODE];
    SpriteResource *dialSpriteResource[MAX_SPRITE_RESOURCE_GEN4];
    void *backgroundPalette;
    NNSG2dPaletteData *paletteData;
    BOOL pokeballActive;
} PokedexCrySubGraphics;

PokedexCrySubData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);
PokedexGraphicData **LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);
UnkStruct_ov21_021D4660 *ScreenStates(enum HeapID heapID, PokedexApp *pokedexApp);
void FreePokedexCrySubData(PokedexCrySubData *pokedexCrySubData);
void FreeGraphicData(PokedexGraphicData **graphicData);
void FreeScreenStates(UnkStruct_ov21_021D4660 *screenStates);
int NumStates(void);
BOOL CrySubDataEnter(PokedexDataManager *dataMan, void *data);
BOOL CrySubDataUpdate(PokedexDataManager *dataMan, void *data);
BOOL CrySubDataExit(PokedexDataManager *dataMan, void *data);
BOOL CrySubGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL CrySubGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL CrySubGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void SetSpriteOAMModesXLU(PokedexCrySubGraphics *pokedexCrySubGraphics);
void SetSpriteOAMModesNormal(PokedexCrySubGraphics *pokedexCrySubGraphics);
void InitBlendTransition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubData *pokedexCrySubData, BOOL isEntering);
BOOL AdvanceBlendTransition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubData *pokedexCrySubData, BOOL isEntering);
void SetTouchScreen(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData, enum HeapID heapID);
void ResetButtons(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData);
void FreeTouchScreen(PokedexCrySubPageData *pokedexCrySubPageData);
void AdjustmentTouchActions(u32 adjustor, enum TouchScreenButtonState buttonState, void *data);
void AdvancePlayButton(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData);
void UpdateCursor(PokedexGraphicData **graphics, const PokedexCrySubData *pokedexCrySubData);
void ButtonTouchActions(u32 button, enum TouchScreenButtonState touchScreenButtonState, void *data);
void AdjustorPress(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);
void AdjustorHeld(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);
void AdjustorRelease(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);
void AdjustorOOB(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);
void PlaySpeciesCry(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData, enum Species species);
void StopSpeciesCry(PokedexCrySubPageData *pokedexCrySubPageData);
void LoopCry(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData);
void SetLoop(PokedexCrySubPageData *pokedexCrySubPageData, BOOL loop);
void UpdateButtonStateGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState);
void UpdateButtonStateGraphicOOB(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState);
void UpdateButtonGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive);
void UpdateSwitchGraphic(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);
void UpdatePlayButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateLoopButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics);
void SetPokeballActiveReset(PokedexCrySubPageData *pokedexCrySubPageData, BOOL pokeballActive);
void SetPokeballActive(PokedexCrySubPageData *pokedexCrySubPageData, BOOL pokeballActive);
void InitCrySoundValues(PokedexCrySubPageData *pokedexCrySubPageData);
void SetCrySoundValues(PokedexCrySubPageData *pokedexCrySubPageData);
void UpdatePokeballPalette(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);
void SetEchoVolume(int volume);
void SetPitch(int pitch);
void UpdateDialPosition(PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateDialMagnitude(PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateReverbFilter(PokedexCrySubPageData *pokedexCrySubPageData);
void RotateDial(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);
void StopReverbFilter(PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateWheelPosition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubPageData *pokedexCrySubPageData);
void UpdateEchoVolume(PokedexCrySubPageData *pokedexCrySubPageData, int touchX);
void UpdatePan(PokedexCrySubPageData *pokedexCrySubPageData, int touchX);
void LoadCrySubGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void FreeGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void LoadBackgroundTileMaps(PokedexGraphicData **graphicData, enum HeapID heapID);
void FreeBackgroundTileMaps(PokedexGraphicData **graphicData);
void LoadCryDialSprite(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void FreeDialSpriteResource(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData);
void AnimateSprites(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics, enum HeapID heapID);
void FreeSprites(PokedexCrySubGraphics *pokedexCrySubGraphics);
void LoadSwitchText(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics, enum HeapID heapID);
void FreeSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData);
void LoadCryPalette(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);
void FreeCryPalette(PokedexCrySubGraphics *pokedexCrySubGraphics);
void PokeballPaletteActive(PokedexCrySubGraphics *pokedexCrySubGraphics);
void PokeballPaletteDefault(PokedexCrySubGraphics *pokedexCrySubGraphics);

void CrySub_Init(PokedexScreenManager *screenMan, PokedexApp *pokedexApp, enum HeapID heapID);

void CrySub_Free(PokedexScreenManager *screenMan);

int CrySub_GetPitch(const PokedexScreenManager *screenMan);

PokedexCrySubData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp);

PokedexGraphicData **LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp);

UnkStruct_ov21_021D4660 *ScreenStates(enum HeapID heapID, PokedexApp *pokedexApp);

void FreePokedexCrySubData(PokedexCrySubData *pokedexCrySubData);

void FreeGraphicData(PokedexGraphicData **graphicData);

void FreeScreenStates(UnkStruct_ov21_021D4660 *screenStates);

int NumStates(void);

BOOL CrySubDataEnter(PokedexDataManager *dataMan, void *data);

BOOL CrySubDataUpdate(PokedexDataManager *dataMan, void *data);

BOOL CrySubDataExit(PokedexDataManager *dataMan, void *data)
{
    PokedexCrySubData *pokedexCrySubData = data;
    PokedexCrySubPageData *pokedexCrySubPageData = dataMan->pageData;

    FreeTouchScreen(pokedexCrySubPageData);
    Heap_Free(pokedexCrySubPageData);

    return TRUE;
}

BOOL CrySubGraphicsEnter(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const PokedexCrySubData *pokedexCrySubData = data;
    const PokedexCrySubPageData *pokedexCrySubPageData = dataMan->pageData;
    PokedexGraphicData **graphicdata = graphics;
    PokedexCrySubGraphics *pokedexCrySubGraphics = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(PokedexCrySubGraphics));
        memset(graphicsMan->pageGraphics, 0, sizeof(PokedexCrySubGraphics));
        graphicsMan->state++;
        break;
    case 1:
        LoadCrySubGraphics(pokedexCrySubGraphics, graphicdata, graphicsMan->heapID);
        InitBlendTransition(pokedexCrySubGraphics, graphicdata, pokedexCrySubData, TRUE);
        graphicsMan->state++;
        break;
    case 2:
        if (AdvanceBlendTransition(pokedexCrySubGraphics, graphicdata, pokedexCrySubData, TRUE)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        PokedexGraphics_SetStaticCursorSize(&(*graphicdata)->cursorGraphics, FALSE);
        return TRUE;
    default:
        break;
    }

    return FALSE;
}

BOOL CrySubGraphicsUpdate(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const PokedexCrySubData *pokedexCrySubData = data;
    const PokedexCrySubPageData *pokedexCrySubPageData = dataMan->pageData;
    PokedexGraphicData **graphicdata = graphics;
    PokedexCrySubGraphics *pokedexCrySubGraphics = graphicsMan->pageGraphics;

    if (ov21_021E33AC(pokedexCrySubData->screenMan)) {
        UpdateSwitchGraphic(pokedexCrySubGraphics, pokedexCrySubPageData);
        UpdatePlayButtonGraphics(pokedexCrySubGraphics, pokedexCrySubPageData);
        UpdateLoopButtonGraphics(pokedexCrySubGraphics, pokedexCrySubPageData);
        RotateDial(pokedexCrySubGraphics, pokedexCrySubPageData);
        UpdateWheelPosition(pokedexCrySubGraphics, graphicdata, pokedexCrySubPageData);
        UpdateSwitchLabel(pokedexCrySubGraphics);
        UpdatePokeballPalette(pokedexCrySubGraphics, pokedexCrySubPageData);
        UpdateCursor(graphicdata, pokedexCrySubData);
    }

    return FALSE;
}

BOOL CrySubGraphicsExit(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const PokedexCrySubData *pokedexCrySubData = data;
    const PokedexCrySubPageData *pokedexCrySubPageData = dataMan->pageData;
    PokedexGraphicData **graphicdata = graphics;
    PokedexCrySubGraphics *pokedexCrySubGraphics = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        PokedexGraphics_SetStaticCursorSize(&(*graphicdata)->cursorGraphics, TRUE);
        PokeballPaletteDefault(pokedexCrySubGraphics);
        InitBlendTransition(pokedexCrySubGraphics, graphicdata, pokedexCrySubData, FALSE);
        graphicsMan->state++;
        break;
    case 1:
        if (AdvanceBlendTransition(pokedexCrySubGraphics, graphicdata, pokedexCrySubData, FALSE)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        FreeGraphics(pokedexCrySubGraphics, graphicdata, graphicsMan->heapID);
        graphicsMan->state++;
        break;
    case 3:
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->state++;
        break;
    case 4:
        return TRUE;
    default:
        break;
    }

    return FALSE;
}

void SetSpriteOAMModesXLU(PokedexCrySubGraphics *pokedexCrySubGraphics)
{
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->dialSprite, GX_OAM_MODE_XLU);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->switchSprite, GX_OAM_MODE_XLU);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->playButtonSprite, GX_OAM_MODE_XLU);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->loopButtonSprite, GX_OAM_MODE_XLU);

    sub_02012AF0(pokedexCrySubGraphics->switchLabel[SWITCH_CHORUS]->fontOAM, GX_OAM_MODE_XLU);
    sub_02012AF0(pokedexCrySubGraphics->switchLabel[SWITCH_PAN]->fontOAM, GX_OAM_MODE_XLU);
}

void SetSpriteOAMModesNormal(PokedexCrySubGraphics *pokedexCrySubGraphics)
{
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->dialSprite, GX_OAM_MODE_NORMAL);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->switchSprite, GX_OAM_MODE_NORMAL);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->playButtonSprite, GX_OAM_MODE_NORMAL);
    Sprite_SetExplicitOAMMode(pokedexCrySubGraphics->loopButtonSprite, GX_OAM_MODE_NORMAL);

    sub_02012AF0(pokedexCrySubGraphics->switchLabel[SWITCH_CHORUS]->fontOAM, GX_OAM_MODE_NORMAL);
    sub_02012AF0(pokedexCrySubGraphics->switchLabel[SWITCH_PAN]->fontOAM, GX_OAM_MODE_NORMAL);
}

void InitBlendTransition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubData *pokedexCrySubData, BOOL isEntering)
{
    SetSpriteOAMModesXLU(pokedexCrySubGraphics);

    if (ov21_021E33A4(pokedexCrySubData->screenMan)) {
        if (isEntering) {
            PokedexGraphics_InitBlendTransition(&(*graphicData)->blendSub, 3, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), TRUE);
        } else {
            PokedexGraphics_InitBlendTransition(&(*graphicData)->blendSub, 3, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), TRUE);
        }
    }
}

BOOL AdvanceBlendTransition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubData *pokedexCrySubData, BOOL isEntering)
{
    BOOL transitionComplete;

    if (ov21_021E33A4(pokedexCrySubData->screenMan)) {
        transitionComplete = PokedexGraphics_TakeBlendTransitionStep(&(*graphicData)->blendSub);
    } else {
        transitionComplete = BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN);
    }

    if (transitionComplete) {
        if (isEntering) {
            SetSpriteOAMModesNormal(pokedexCrySubGraphics);
        }

        return TRUE;
    }

    return FALSE;
}

void SetTouchScreen(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData, enum HeapID heapID)
{
    pokedexCrySubPageData->asjustorHitTables = Heap_Alloc(heapID, sizeof(TouchScreenHitTable) * MAX_CRYSUBADJUSTORS);
    pokedexCrySubPageData->buttonHitTables = Heap_Alloc(heapID, sizeof(TouchScreenHitTable) * MAX_CRYSUBBUTTONS);

    PokedexMain_SetHitTableRect(&pokedexCrySubPageData->asjustorHitTables[CRYSUB_SWITCH], SWITCH_Y - (SWITCH_HEIGHT / 2), SWITCH_Y + (SWITCH_HEIGHT / 2), SWITCH_X - (SWITCH_WIDTH / 2), SWITCH_X + (SWITCH_WIDTH / 2));

    pokedexCrySubPageData->asjustorHitTables[CRYSUB_DIAL].circle.code = TOUCHSCREEN_USE_CIRCLE;
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_DIAL].circle.x = DIAL_X;
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_DIAL].circle.y = DIAL_Y;
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_DIAL].circle.r = DIAL_R;

    pokedexCrySubPageData->asjustorHitTables[CRYSUB_POKEBALL].circle.code = TOUCHSCREEN_USE_CIRCLE;
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_POKEBALL].circle.x = (POKEBALL_X - POKEBALL_X_OFFSET);
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_POKEBALL].circle.y = (POKEBALL_Y - POKEBALL_Y_OFFSET) + 8;
    pokedexCrySubPageData->asjustorHitTables[CRYSUB_POKEBALL].circle.r = POKEBALL_R;

    PokedexMain_SetHitTableRect(&pokedexCrySubPageData->buttonHitTables[CRYSUB_PLAY], PLAY_Y - (PLAY_HEIGHT / 2), PLAY_Y + (PLAY_HEIGHT / 2), PLAY_X - (PLAY_WIDTH / 2), PLAY_X + (PLAY_WIDTH / 2));
    PokedexMain_SetHitTableRect(&pokedexCrySubPageData->buttonHitTables[CRYSUB_LOOP], LOOP_Y - (LOOP_HEIGHT / 2), LOOP_Y + (LOOP_HEIGHT / 2), LOOP_X - (LOOP_WIDTH / 2), LOOP_X + (LOOP_WIDTH / 2));

    pokedexCrySubPageData->context.applicationData = pokedexCrySubData;
    pokedexCrySubPageData->context.pageData = pokedexCrySubPageData;

    pokedexCrySubPageData->adjustorTouchScreenActions = TouchScreenActions_RegisterHandler(pokedexCrySubPageData->asjustorHitTables, MAX_CRYSUBADJUSTORS, AdjustmentTouchActions, &pokedexCrySubPageData->context, heapID);
    pokedexCrySubPageData->buttonTouchScreenActions = TouchScreenActions_RegisterHandler(pokedexCrySubPageData->buttonHitTables, MAX_CRYSUBBUTTONS, ButtonTouchActions, &pokedexCrySubPageData->context, heapID);
}

void ResetButtons(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData)
{
    for (int button = 0; button < MAX_CRYSUBBUTTONS; button++) {
        pokedexCrySubPageData->buttonState[button] = BUTTON_RESET;
    }

    TouchScreenActions_HandleAction(pokedexCrySubPageData->adjustorTouchScreenActions);
    TouchScreenActions_HandleAction(pokedexCrySubPageData->buttonTouchScreenActions);
}

void FreeTouchScreen(PokedexCrySubPageData *pokedexCrySubPageData)
{
    TouchScreenActions_Free(pokedexCrySubPageData->adjustorTouchScreenActions);
    TouchScreenActions_Free(pokedexCrySubPageData->buttonTouchScreenActions);
    Heap_Free(pokedexCrySubPageData->asjustorHitTables);

    pokedexCrySubPageData->asjustorHitTables = NULL;
    Heap_Free(pokedexCrySubPageData->buttonHitTables);
    pokedexCrySubPageData->buttonHitTables = NULL;
}

void AdjustmentTouchActions(u32 adjustor, enum TouchScreenButtonState buttonState, void *data)
{
    Context *context = data;
    PokedexCrySubData *pokedexCrySubData = context->applicationData;
    PokedexCrySubPageData *pokedexCrySubPageData = context->pageData;

    switch (buttonState) {
    case TOUCH_BUTTON_PRESSED:
        AdjustorPress(adjustor, pokedexCrySubData, pokedexCrySubPageData);
        break;
    case TOUCH_BUTTON_HELD:
        AdjustorHeld(adjustor, pokedexCrySubData, pokedexCrySubPageData);
        break;
    case TOUCH_BUTTON_RELEASED:
        AdjustorRelease(adjustor, pokedexCrySubData, pokedexCrySubPageData);
        break;
    case TOUCH_BUTTON_HELD_OUT_OF_BOUNDS:
        AdjustorOOB(adjustor, pokedexCrySubData, pokedexCrySubPageData);
        break;
    default:
        break;
    }
}

void ButtonTouchActions(u32 button, enum TouchScreenButtonState touchScreenButtonState, void *data);

void AdjustorPress(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);

void AdjustorHeld(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);

void AdjustorRelease(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);

void AdjustorOOB(enum CrySubAdjustors adjustor, PokedexCrySubData *pokedexCrySubData, PokedexCrySubPageData *pokedexCrySubPageData);

void LoadCrySubGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void FreeGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void LoadBackgroundTileMaps(PokedexGraphicData **graphicData, enum HeapID heapID);

void FreeBackgroundTileMaps(PokedexGraphicData **graphicData);

void LoadCryDialSprite(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics, enum HeapID heapID);

void FreeDialSpriteResource(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics);

void AnimateSprites(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics, enum HeapID heapID);

void FreeSprites(PokedexCrySubGraphics *pokedexCrySubGraphics);

void LoadSwitchText(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphics, enum HeapID heapID);

void FreeSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData);

void UpdateSwitchGraphic(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);

void UpdatePlayButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateLoopButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateDialPosition(PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateDialMagnitude(PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateReverbFilter(PokedexCrySubPageData *pokedexCrySubPageData);

void RotateDial(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateWheelPosition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubPageData *pokedexCrySubPageData);

void UpdateEchoVolume(PokedexCrySubPageData *pokedexCrySubPageData, int touchX);

void UpdatePan(PokedexCrySubPageData *pokedexCrySubPageData, int touchX);

void UpdateSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics);

void UpdateButtonStateGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState);

void UpdateButtonStateGraphicOOB(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState);

void UpdateButtonGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive);

void PlaySpeciesCry(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData, enum Species species);

void StopSpeciesCry(PokedexCrySubPageData *pokedexCrySubPageData);

void StopReverbFilter(PokedexCrySubPageData *pokedexCrySubPageData);

void LoopCry(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData);

void SetLoop(PokedexCrySubPageData *pokedexCrySubPageData, BOOL loop);

void LoadCryPalette(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, enum HeapID heapID);

void FreeCryPalette(PokedexCrySubGraphics *pokedexCrySubGraphics);

void PokeballPaletteActive(PokedexCrySubGraphics *pokedexCrySubGraphics);

void PokeballPaletteDefault(PokedexCrySubGraphics *pokedexCrySubGraphics);

void SetPokeballActiveReset(PokedexCrySubPageData *pokedexCrySubPageData, BOOL pokeballActive);

void SetPokeballActive(PokedexCrySubPageData *pokedexCrySubPageData, BOOL pokeballActive);

void InitCrySoundValues(PokedexCrySubPageData *pokedexCrySubPageData);

void SetCrySoundValues(PokedexCrySubPageData *pokedexCrySubPageData);

void SetEchoVolume(int volume);

void UpdatePokeballPalette(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData);

void AdvancePlayButton(PokedexCrySubPageData *pokedexCrySubPageData, PokedexCrySubData *pokedexCrySubData);

void UpdateCursor(PokedexGraphicData **graphics, const PokedexCrySubData *pokedexCrySubData);

void SetPitch(int pitch);
