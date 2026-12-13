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

void FreeSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData)
{
    for (int switchMode = 0; switchMode < MAX_SWITCHMODE; switchMode++) {
        PokedexTextManager_FreeTextData(pokedexCrySubGraphics->switchLabel[switchMode]);
    }
}

void UpdateSwitchGraphic(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData)
{
    if (pokedexCrySubGraphics->switchMode != pokedexCrySubPageData->switchMode) {
        int frameIdx = Sprite_GetAnimFrame(pokedexCrySubGraphics->switchSprite);

        if (pokedexCrySubPageData->switchMode == SWITCH_CHORUS) {
            Sprite_SetAnim(pokedexCrySubGraphics->switchSprite, SWITCH_ANIM_CHORUS);
            Sprite_SetAnimFrame(pokedexCrySubGraphics->switchSprite, SWITCH_MAX_FRAME - frameIdx);
        } else {
            Sprite_SetAnim(pokedexCrySubGraphics->switchSprite, SWITCH_ANIM_PAN);
            Sprite_SetAnimFrame(pokedexCrySubGraphics->switchSprite, SWITCH_MAX_FRAME - frameIdx);
        }

        pokedexCrySubGraphics->switchMode = pokedexCrySubPageData->switchMode;
    }
}

void UpdatePlayButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData)
{
    int buttonState = pokedexCrySubPageData->buttonState[CRYSUB_PLAY];

    if (pokedexCrySubPageData->loop == FALSE) {
        UpdateButtonStateGraphicOOB(pokedexCrySubGraphics->playButtonSprite, &pokedexCrySubGraphics->playButtonData, FALSE, buttonState);
    } else {
        UpdateButtonStateGraphic(pokedexCrySubGraphics->playButtonSprite, &pokedexCrySubGraphics->playButtonData, pokedexCrySubPageData->cryPlaying, buttonState);
    }
}

void UpdateLoopButtonGraphics(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData)
{
    int buttonState = pokedexCrySubPageData->buttonState[CRYSUB_LOOP];

    UpdateButtonStateGraphic(pokedexCrySubGraphics->loopButtonSprite, &pokedexCrySubGraphics->loopButtonData, pokedexCrySubPageData->loop, buttonState);
}

void UpdateDialPosition(PokedexCrySubPageData *pokedexCrySubPageData)
{
    int x0 = pokedexCrySubPageData->dialX - DIAL_X;
    int y0 = pokedexCrySubPageData->dialY - DIAL_Y;
    int x1 = gSystem.touchX - DIAL_X;
    int y1 = gSystem.touchY - DIAL_Y;
    int magnitude = ApproximateArcLength(x0, y0, x1, y1, 0);

    if (MATH_IAbs(magnitude) < 1) {
        return;
    }

    pokedexCrySubPageData->dialPosition += magnitude;

    if (pokedexCrySubPageData->dialPosition < 0) {
        pokedexCrySubPageData->dialPosition += DIAL_MAX_POS;
    } else {
        pokedexCrySubPageData->dialPosition %= DIAL_MAX_POS;
    }

    if ((pokedexCrySubPageData->dialPosition >= DIAL_THRESHOLD) && (pokedexCrySubPageData->dialPosition <= (DIAL_MAX_POS - DIAL_THRESHOLD))) {
        if (magnitude > 0) {
            pokedexCrySubPageData->dialPosition = DIAL_THRESHOLD;
        } else {
            pokedexCrySubPageData->dialPosition = (DIAL_MAX_POS - DIAL_THRESHOLD);
        }
    }
}

void UpdateDialMagnitude(PokedexCrySubPageData *pokedexCrySubPageData)
{
    if ((pokedexCrySubPageData->dialPosition / DIAL_INCREMENT) != pokedexCrySubPageData->dialMagnitude) {
        Sound_PlayEffect(SEQ_SE_DP_KATI_sseq);
        pokedexCrySubPageData->dialMagnitude = pokedexCrySubPageData->dialPosition / DIAL_INCREMENT;
    }
}

void UpdateReverbFilter(PokedexCrySubPageData *pokedexCrySubPageData)
{
    int dialMagnitude;

    if (pokedexCrySubPageData->dialPosition == 0) {
        StopReverbFilter(pokedexCrySubPageData);
        return;
    }

    if ((pokedexCrySubPageData->dialPosition > 0) && (pokedexCrySubPageData->dialPosition <= (DIAL_MAX_POS / 2))) {
        if (pokedexCrySubPageData->dialMode == DIAL_REVERB) {
            Sound_StopReverb(0);
        }

        if (pokedexCrySubPageData->dialMode != DIAL_FILTER) {
            Sound_StartFilter();
            pokedexCrySubPageData->dialMode = DIAL_FILTER;
        }

        dialMagnitude = pokedexCrySubPageData->dialMagnitude;

        if (dialMagnitude == 0) {
            dialMagnitude = 1;
        }

        Sound_SetFilterSize(dialMagnitude);
    } else {
        if (pokedexCrySubPageData->dialMode == DIAL_FILTER) {
            Sound_StopFilter();
        }

        if (pokedexCrySubPageData->dialMode != DIAL_REVERB) {
            Sound_StartReverb(0);
            pokedexCrySubPageData->dialMode = DIAL_REVERB;
        }

        if (pokedexCrySubPageData->dialPosition == 0) {
            pokedexCrySubPageData->dialPosition = DIAL_MAX_POS;
        }

        dialMagnitude = (DIAL_MAX_POS / DIAL_INCREMENT) - pokedexCrySubPageData->dialMagnitude;
        dialMagnitude = dialMagnitude * DIAL_ACCURACY;

        if (dialMagnitude > 0) {
            dialMagnitude--;
        }

        Sound_SetReverbVolume(dialMagnitude, 0);
    }
}

void RotateDial(PokedexCrySubGraphics *pokedexCrySubGraphics, const PokedexCrySubPageData *pokedexCrySubPageData)
{
    Sprite_SetAffineZRotation(pokedexCrySubGraphics->dialSprite, CalcRadialAngle(14, pokedexCrySubPageData->dialPosition));
}

void UpdateWheelPosition(PokedexCrySubGraphics *pokedexCrySubGraphics, PokedexGraphicData **graphicData, const PokedexCrySubPageData *pokedexCrySubPageData)
{
    int numCriesPlayed = Sound_GetNumberOfPlayedCrySamples(1, pokedexCrySubPageData->cryData, pokedexCrySubPageData->pitch);

    if (numCriesPlayed == 0) {
        pokedexCrySubGraphics->numCriesPlayed = 0;
    }

    pokedexCrySubGraphics->wheelPosition += (numCriesPlayed - pokedexCrySubGraphics->numCriesPlayed) * -16;
    pokedexCrySubGraphics->wheelPosition &= 0xffff;

    Bg_ScheduleAffineRotation((*graphicData)->bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_ROTATION, pokedexCrySubGraphics->wheelPosition / 182);
    Bg_ScheduleAffineRotationCenter((*graphicData)->bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_X_CENTER, POKEBALL_X);
    Bg_ScheduleAffineRotationCenter((*graphicData)->bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_Y_CENTER, POKEBALL_Y);

    pokedexCrySubGraphics->numCriesPlayed = numCriesPlayed;
}

void UpdateEchoVolume(PokedexCrySubPageData *pokedexCrySubPageData, int touchX)
{
    int x = touchX - ((POKEBALL_X - POKEBALL_X_OFFSET) - POKEBALL_R);
    fx32 posX = FX_Mul(127 << FX32_SHIFT, x << FX32_SHIFT);
    posX = FX_Div(posX, (POKEBALL_R * 2) << FX32_SHIFT);
    int echoVolume = posX >> FX32_SHIFT;

    pokedexCrySubPageData->echoVolume = echoVolume;
}

void UpdatePan(PokedexCrySubPageData *pokedexCrySubPageData, int touchX)
{
    int x = touchX - (POKEBALL_X - POKEBALL_X_OFFSET);
    fx32 posX = FX_Mul(127 << FX32_SHIFT, x << FX32_SHIFT);
    posX = FX_Div(posX, POKEBALL_R << FX32_SHIFT);
    int pan = posX >> FX32_SHIFT;

    pokedexCrySubPageData->pan = pan;
}

void UpdateSwitchLabel(PokedexCrySubGraphics *pokedexCrySubGraphics)
{
    if (pokedexCrySubGraphics->switchMode == SWITCH_CHORUS) {
        sub_020129D0(pokedexCrySubGraphics->switchLabel[SWITCH_CHORUS]->fontOAM, TRUE);
        sub_020129D0(pokedexCrySubGraphics->switchLabel[SWITCH_PAN]->fontOAM, FALSE);
    } else {
        sub_020129D0(pokedexCrySubGraphics->switchLabel[SWITCH_CHORUS]->fontOAM, FALSE);
        sub_020129D0(pokedexCrySubGraphics->switchLabel[SWITCH_PAN]->fontOAM, TRUE);
    }
}

void UpdateButtonStateGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState)
{
    if (buttonState == TOUCH_BUTTON_HELD_OUT_OF_BOUNDS) {
        buttonState = TOUCH_BUTTON_RELEASED;
    }

    int frameIdx = Sprite_GetAnimFrame(buttonSprite);

    if (buttonData->buttonActive != buttonActive) {
        UpdateButtonGraphic(buttonSprite, buttonData, buttonActive);
        buttonData->buttonActive = buttonActive;
    }

    switch (buttonState) {
    case TOUCH_BUTTON_PRESSED:
        break;
    case TOUCH_BUTTON_HELD:
        if (frameIdx > buttonData->frame) {
            Sprite_SetAnimFrame(buttonSprite, buttonData->frame);
            Sprite_SetAnimSpeed(buttonSprite, 0);
        }
        break;
    case TOUCH_BUTTON_RELEASED:
    case BUTTON_RESET:
        UpdateButtonGraphic(buttonSprite, buttonData, buttonActive);
        Sprite_SetAnimSpeed(buttonSprite, (FX32_ONE * 2));
        break;
    default:
        break;
    }
}

void UpdateButtonStateGraphicOOB(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive, enum TouchScreenButtonState buttonState)
{
    if (buttonState == TOUCH_BUTTON_RELEASED) {
        buttonState = TOUCH_BUTTON_HELD_OUT_OF_BOUNDS;
    }

    int frameIdx = Sprite_GetAnimFrame(buttonSprite);

    if (buttonData->buttonActive != buttonActive) {
        UpdateButtonGraphic(buttonSprite, buttonData, buttonActive);
        buttonData->buttonActive = buttonActive;
    }

    switch (buttonState) {
    case TOUCH_BUTTON_PRESSED:
        if (buttonActive == TRUE) {
            UpdateButtonGraphic(buttonSprite, buttonData, FALSE);
        } else {
            UpdateButtonGraphic(buttonSprite, buttonData, TRUE);
        }

        Sprite_SetAnimFrame(buttonSprite, buttonData->frame - 1);
        break;
    case TOUCH_BUTTON_HELD:
        Sprite_SetAnimFrame(buttonSprite, buttonData->frame);
        Sprite_SetAnimSpeed(buttonSprite, 0);
        break;
    case TOUCH_BUTTON_HELD_OUT_OF_BOUNDS:
    case BUTTON_RESET:
        UpdateButtonGraphic(buttonSprite, buttonData, buttonActive);
        Sprite_SetAnimSpeed(buttonSprite, (FX32_ONE * 2));
        break;
    default:
        break;
    }
}

void UpdateButtonGraphic(Sprite *buttonSprite, CrySubButtonData *buttonData, BOOL buttonActive)
{
    int frameIdx = Sprite_GetAnimFrame(buttonSprite);

    if (buttonActive == TRUE) {
        if (buttonData->currentAnim == buttonData->unpressedAnim) {
            Sprite_SetAnim(buttonSprite, buttonData->pressedAnim);
            buttonData->currentAnim = buttonData->pressedAnim;
            Sprite_SetAnimFrame(buttonSprite, buttonData->maxFrame - frameIdx);
        }
    } else {
        if (buttonData->currentAnim == buttonData->pressedAnim) {
            Sprite_SetAnim(buttonSprite, buttonData->unpressedAnim);
            buttonData->currentAnim = buttonData->unpressedAnim;
            Sprite_SetAnimFrame(buttonSprite, buttonData->maxFrame - frameIdx);
        }
    }
}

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
