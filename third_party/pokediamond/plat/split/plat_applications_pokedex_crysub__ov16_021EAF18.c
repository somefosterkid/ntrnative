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

PokedexCrySubData *LoadAppData(enum HeapID heapID, PokedexApp *pokedexApp)
{
    PokedexCrySubData *pokedexCrySubData = Heap_Alloc(heapID, sizeof(PokedexCrySubData));

    GF_ASSERT(pokedexCrySubData);
    memset(pokedexCrySubData, 0, sizeof(PokedexCrySubData));

    pokedexCrySubData->unk_00 = ov21_021D13A0(pokedexApp);
    pokedexCrySubData->sortData = PokedexMain_GetSortData(pokedexApp);
    pokedexCrySubData->screenMan = ov21_021D1430(pokedexApp, 3);

    return pokedexCrySubData;
}

PokedexGraphicData **LoadAppGraphics(enum HeapID heapID, PokedexApp *pokedexApp)
{
    PokedexGraphicData **graphicData = Heap_Alloc(heapID, sizeof(PokedexGraphicData **));

    GF_ASSERT(graphicData);
    memset(graphicData, 0, sizeof(PokedexGraphicData **));

    *graphicData = PokedexMain_GetGraphicData(pokedexApp);

    return graphicData;
}

UnkStruct_ov21_021D4660 *ScreenStates(enum HeapID heapID, PokedexApp *pokedexApp)
{
    return NULL;
}

void FreePokedexCrySubData(PokedexCrySubData *pokedexCrySubData)
{
    GF_ASSERT(pokedexCrySubData);
    Heap_Free(pokedexCrySubData);
}

void FreeGraphicData(PokedexGraphicData **graphicData)
{
    GF_ASSERT(graphicData);
    Heap_Free(graphicData);
}

void FreeScreenStates(UnkStruct_ov21_021D4660 *screenStates)
{
    return;
}

int NumStates(void)
{
    return 0;
}

BOOL CrySubDataEnter(PokedexDataManager *dataMan, void *data)
{
    PokedexCrySubData *pokedexCrySubData = data;
    PokedexCrySubPageData *pokedexCrySubPageData = dataMan->pageData;
    enum Species species = PokedexSort_CurrentSpecies(pokedexCrySubData->sortData);

    pokedexCrySubPageData = Heap_Alloc(dataMan->heapID, sizeof(PokedexCrySubPageData));
    memset(pokedexCrySubPageData, 0, sizeof(PokedexCrySubPageData));

    SetTouchScreen(pokedexCrySubPageData, pokedexCrySubData, dataMan->heapID);
    ResetButtons(pokedexCrySubPageData, pokedexCrySubData);

    pokedexCrySubPageData->cryData = Sound_LoadPokedexDataForSpecies(species);

    dataMan->pageData = pokedexCrySubPageData;

    return TRUE;
}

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
