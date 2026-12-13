#include "applications/pokedex/pokedex_main.h"

#include <nitro.h>
#include <nnsys.h>
#include <string.h>

#include "applications/pokedex/crysub.h"
#include "applications/pokedex/formmain.h"
#include "applications/pokedex/formsub.h"
#include "applications/pokedex/funcptr_ov21_021E9B74.h"
#include "applications/pokedex/funcptr_ov21_021E9B9C.h"
#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D423C.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021D5AEC.h"
#include "applications/pokedex/ov21_021D76B0.h"
#include "applications/pokedex/ov21_021D94BC.h"
#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/ov21_021DDD2C.h"
#include "applications/pokedex/ov21_021E1924.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/ov21_021E3FFC.h"
#include "applications/pokedex/ov21_021E68F4.h"
#include "applications/pokedex/ov21_021E737C.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_height_check.h"
#include "applications/pokedex/pokedex_search.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_text.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/pokedex_updater.h"
#include "applications/pokedex/species_caught_status.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "char_transfer.h"
#include "genders.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "pokedex.h"
#include "pokedex_data_index.h"
#include "pokemon.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "unk_02012744.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

#include "res/text/bank/pokedex.h"

enum PokedexState {
    POKEDEX_STATE_TRANSITION_IN,
    POKEDEX_STATE_USE,
    POKEDEX_STATE_TRANSITION_OUT,
    POKEDEX_STATE_WAIT_EXIT
};

void VBlankCallBack(void *data);
void EntranceTransition(PokedexApp **appPtr);
void ExitTransition(PokedexApp **appPtr);
BOOL TransitionComplete(PokedexApp **appPtr);
void FreePokedexApp(PokedexApp *pokedexApp);
void SetGXBanks(void);
void InitG2(enum HeapID heapID);
void InitG3(void);
void ResetFrm(void);
void ov21_021D1EEC(PokedexApp *pokedexApp);

int PokedexMain_Init(ApplicationManager *appMan, int *state);

int PokedexMain_Main(ApplicationManager *appMan, int *state)
{
    PokedexApp **appPtr = ApplicationManager_Data(appMan);

    switch (*state) {
    case POKEDEX_STATE_TRANSITION_IN:
        EntranceTransition(appPtr);
        BrightnessController_SetScreenBrightness(-16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, 3);
        (*state)++;
        break;
    case POKEDEX_STATE_USE:
        if (ov21_021D10B8(*appPtr) == TRUE) {
            *appPtr = NULL;
            (*state)++;
        }
        break;
    case POKEDEX_STATE_TRANSITION_OUT:
        ExitTransition(appPtr);
        (*state)++;
        break;
    case POKEDEX_STATE_WAIT_EXIT:
        if (TransitionComplete(appPtr)) {
            ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
            ResetVisibleHardwareWindows(DS_SCREEN_SUB);
            G2_BlendNone();
            G2S_BlendNone();
            return 1;
        }
        break;
    }

    return 0;
}

int PokedexMain_Exit(ApplicationManager *appMan, int *state)
{
    ApplicationManager_Data(appMan);

    SetVBlankCallback(NULL, NULL);

    GF_ASSERT(DisableTouchPad() == TRUE);

    PokedexMain_FreeGraphics();
    VramTransfer_Free();
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_POKEDEX);
    Sound_SetPlayerVolume(1, 127);

    return 1;
}

void VBlankCallBack(void *data)
{
    PokedexApp **appPtr = data;

    if (*appPtr) {
        ov21_021D12D8(*appPtr);
    }

    VramTransfer_Process();
}

void EntranceTransition(PokedexApp **appPtr)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_POKEDEX);
}

void ExitTransition(PokedexApp **appPtr)
{
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_POKEDEX);
}

BOOL TransitionComplete(PokedexApp **appPtr)
{
    return IsScreenFadeDone();
}

extern const UnkFuncPtr_ov21_021E9B74 Unk_ov21_021E9B74[10];

extern const UnkFuncPtr_ov21_021E9B74 Unk_ov21_021E9B34[8];

extern const UnkFuncPtr_ov21_021E9B9C Unk_ov21_021E9B9C[10];

extern const UnkFuncPtr_ov21_021E9B9C Unk_ov21_021E9B54[8];

PokedexApp *PokedexMain_NewPokedexApp(enum HeapID heapID, const PokedexOverlayArgs *pokedexOverlayArgs)
{
    int i;
    PokedexDefaultSortParams sortParams;

    PokedexApp *pokedexApp = Heap_Alloc(heapID, sizeof(PokedexApp));

    GF_ASSERT(pokedexApp);
    memset(pokedexApp, 0, sizeof(PokedexApp));

    pokedexApp->heapID = heapID;
    pokedexApp->pokedexMemory = pokedexOverlayArgs->pokedexMemory;
    pokedexApp->unk_1A70 = ov21_021D423C(heapID);
    pokedexApp->unk_1A74 = ov21_021D423C(heapID);
    pokedexApp->unk_1A78 = ov21_021D423C(heapID);
    pokedexApp->unk_1A7C = ov21_021D423C(heapID);
    pokedexApp->unk_1D64 = PokedexUpdater_New(heapID);
    pokedexApp->unk_1D68 = PokedexUpdater_New(heapID);
    pokedexApp->unk_1D6C = PokedexUpdater_New(heapID);
    pokedexApp->unk_1D70 = PokedexUpdater_New(heapID);

    sortParams.pokedex = pokedexOverlayArgs->pokedex;
    sortParams.trainerInfo = pokedexOverlayArgs->trainerInfo;
    sortParams.timeOfDay = pokedexOverlayArgs->timeOfDay;
    sortParams.fullmoonIslandVisible = pokedexOverlayArgs->fullmoonIslandVisible;
    sortParams.newmoonIslandVisible = pokedexOverlayArgs->newmoonIslandVisible;
    sortParams.springPathVisible = pokedexOverlayArgs->springPathVisible;
    sortParams.seabreakPathVisible = pokedexOverlayArgs->seabreakPathVisible;
    sortParams.currentSpecies = PokedexMemory_GetCurrentSpecies(pokedexOverlayArgs->pokedexMemory);
    sortParams.bootMode = PokedexMemory_GetBootMode(pokedexOverlayArgs->pokedexMemory);

    PokedexSort_DefaultPokedexSort(&pokedexApp->sortData, &sortParams, heapID);
    PokedexGraphics_Init(&pokedexApp->graphicData, heapID);

    for (i = 0; i < 10; i++) {
        if (Unk_ov21_021E9B74[i]) {
            Unk_ov21_021E9B74[i](&pokedexApp->unk_1A94[i], pokedexApp, heapID);
        }
    }

    for (i = 0; i < 8; i++) {
        if (Unk_ov21_021E9B34[i]) {
            Unk_ov21_021E9B34[i](&pokedexApp->unk_1C24[i], pokedexApp, heapID);
        }
    }

    ov21_021D47F0(heapID, &pokedexApp->unk_1A80, pokedexApp, 1);
    ov21_021D1EEC(pokedexApp);

    return pokedexApp;
}

BOOL ov21_021D10B8(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);

    ov21_021D3960(&pokedexApp->sortData);

    if ((ov21_021D42D4(pokedexApp->unk_1A78) == 0) && (ov21_021D42D4(pokedexApp->unk_1A70) == 0) && (ov21_021D42D4(pokedexApp->unk_1A7C) == 0) && (ov21_021D42D4(pokedexApp->unk_1A74) == 0)) {
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D6C, 0);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D70, 0);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D64, 0);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D68, 0);
    } else {
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D6C, 1);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D70, 1);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D64, 1);
        PokedexUpdater_SetDataUnchanged(pokedexApp->unk_1D68, 1);
    }

    PokedexUpdater_UpdateData(pokedexApp->unk_1D6C);
    PokedexUpdater_UpdateData(pokedexApp->unk_1D70);
    PokedexUpdater_UpdateData(pokedexApp->unk_1D64);
    PokedexUpdater_UpdateData(pokedexApp->unk_1D68);

    PokedexUpdater_UpdateGraphics(pokedexApp->unk_1D6C);
    PokedexUpdater_UpdateGraphics(pokedexApp->unk_1D70);
    PokedexUpdater_UpdateGraphics(pokedexApp->unk_1D64);
    PokedexUpdater_UpdateGraphics(pokedexApp->unk_1D68);

    if ((ov21_021D42D4(pokedexApp->unk_1A70) == 0) && (ov21_021D42D4(pokedexApp->unk_1A7C) == 0) && (ov21_021D42D4(pokedexApp->unk_1A74) == 0)) {
        ov21_021D4284(pokedexApp->unk_1A78, pokedexApp->unk_1A68);
    }

    if ((ov21_021D42D4(pokedexApp->unk_1A78) == 0) && (ov21_021D42D4(pokedexApp->unk_1A7C) == 0) && (ov21_021D42D4(pokedexApp->unk_1A74) == 0)) {
        ov21_021D4284(pokedexApp->unk_1A70, pokedexApp->unk_1A60);
    }

    if ((ov21_021D42D4(pokedexApp->unk_1A78) == 0) && (ov21_021D42D4(pokedexApp->unk_1A70) == 0) && (ov21_021D42D4(pokedexApp->unk_1A74) == 0)) {
        ov21_021D4284(pokedexApp->unk_1A7C, pokedexApp->unk_1A6C);
    }

    if ((ov21_021D42D4(pokedexApp->unk_1A78) == 0) && (ov21_021D42D4(pokedexApp->unk_1A70) == 0) && (ov21_021D42D4(pokedexApp->unk_1A7C) == 0)) {
        ov21_021D4284(pokedexApp->unk_1A74, pokedexApp->unk_1A64);
    }

    G3_ResetG3X();
    PokemonGraphics_UpdateSprites(&pokedexApp->graphicData);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);

    pokedexApp->unk_1A68 = 0;
    pokedexApp->unk_1A6C = 0;
    pokedexApp->unk_1A60 = 0;
    pokedexApp->unk_1A64 = 0;

    if (pokedexApp->unk_00 == 1) {
        FreePokedexApp(pokedexApp);
        pokedexApp = NULL;
        return 1;
    }

    return 0;
}

void PokedexMain_InitGX(enum HeapID heapID)
{
    SetGXBanks();
    InitG2(heapID);
    InitG3();
}

void PokedexMain_FreeGraphics(void)
{
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
    ResetFrm();
}

void ov21_021D12D8(PokedexApp *pokedexApp)
{
    PokemonGraphics_UpdateCharAndPltt(&pokedexApp->graphicData);
    RenderOam_Transfer();
}

PokedexUpdater *ov21_021D12EC(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1D64;
}

PokedexUpdater *ov21_021D1300(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1D68;
}

PokedexUpdater *ov21_021D1314(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1D6C;
}

PokedexUpdater *ov21_021D1328(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1D70;
}

UnkStruct_ov21_021D423C *ov21_021D133C(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1A70;
}

UnkStruct_ov21_021D423C *ov21_021D1350(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1A74;
}

UnkStruct_ov21_021D423C *ov21_021D1364(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1A78;
}

UnkStruct_ov21_021D423C *ov21_021D1378(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return pokedexApp->unk_1A7C;
}

int *ov21_021D138C(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->unk_1A60;
}

int *ov21_021D13A0(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->unk_1A64;
}

int *ov21_021D13B4(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->unk_1A68;
}

int *ov21_021D13C8(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->unk_1A6C;
}

BOOL *ov21_021D13DC(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->unk_00;
}

PokedexSortData *PokedexMain_GetSortData(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->sortData;
}

PokedexGraphicData *PokedexMain_GetGraphicData(PokedexApp *pokedexApp)
{
    GF_ASSERT(pokedexApp);
    return &pokedexApp->graphicData;
}

PokedexScreenManager *ov21_021D1410(PokedexApp *pokedexApp, int param1)
{
    GF_ASSERT(param1 < 10);
    return &pokedexApp->unk_1A94[param1];
}

PokedexScreenManager *ov21_021D1430(PokedexApp *pokedexApp, int param1)
{
    GF_ASSERT(param1 < 8);
    return &pokedexApp->unk_1C24[param1];
}

void ov21_021D144C(Sprite *param0, int param1)
{
    switch (param1) {
    case 0:
        Sprite_SetAnimFrame(param0, 1);
        break;
    case 2:
        Sprite_SetAnimFrame(param0, 2);
        break;
    case 1:
        Sprite_SetAnimFrame(param0, 3);
        break;
    case 3:
    case (3 + 1):
        if (Sprite_GetAnimFrame(param0) > 0) {
            Sprite_UpdateAnim(param0, -(FX32_ONE * 2));
        }
        break;
    default:
        break;
    }
}

void PokedexMain_SetButtonY(Sprite *sprite, PokedexTextData *textData, int setY)
{
    int frame = Sprite_GetAnimFrame(sprite);
    int x, y;

    switch (frame) {
    case 0:
        FontOAM_GetXY(textData->fontOAM, &x, &y);
        y = setY;
        FontOAM_SetXY(textData->fontOAM, x, y);
        break;
    case 1:
        FontOAM_GetXY(textData->fontOAM, &x, &y);
        y = setY + -2;
        FontOAM_SetXY(textData->fontOAM, x, y);
        break;
    case 2:
        FontOAM_GetXY(textData->fontOAM, &x, &y);
        y = setY + -4;
        FontOAM_SetXY(textData->fontOAM, x, y);
        break;
    case 3:
        FontOAM_GetXY(textData->fontOAM, &x, &y);
        y = setY + -2;
        FontOAM_SetXY(textData->fontOAM, x, y);
        break;
    }
}

void ov21_021D1524(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4)
{
    int v0;

    PokedexMain_SetButtonY(param0, textData, param2);
    v0 = Sprite_GetAnimFrame(param0);

    if (v0 < 2) {
        sub_02012AC0(textData->fontOAM, param3);
    } else {
        sub_02012AC0(textData->fontOAM, param4);
    }
}

void PokedexMain_SetHitTableRect(TouchScreenHitTable *hitTable, int top, int bottom, int left, int right)
{
    hitTable->rect.top = top;
    hitTable->rect.bottom = bottom;
    hitTable->rect.left = left;
    hitTable->rect.right = right;
}

void PokedexMain_SetLoadingScreenParams(PokedexLoadingScreen *pokedexLoadingScreen, BgConfig *bgConfig, int layer, NNSG2dScreenData *screenData, int topStart, int topEnd, int bottomStart, int bottomEnd, int duration)
{
    pokedexLoadingScreen->bgConfig = bgConfig;
    pokedexLoadingScreen->layer = layer;
    pokedexLoadingScreen->screenData = screenData;
    pokedexLoadingScreen->topStart = topStart;
    pokedexLoadingScreen->topDist = topEnd - topStart;
    pokedexLoadingScreen->bottomStart = bottomStart;
    pokedexLoadingScreen->bottomDist = bottomEnd - bottomStart;
    pokedexLoadingScreen->duration = duration;
    pokedexLoadingScreen->counter = 0;
}

BOOL PokedexMain_LoadingScreenMove(PokedexLoadingScreen *loadingScreen)
{
    int topPos;
    int bottomPos;

    if (loadingScreen->counter <= loadingScreen->duration) {
        Bg_FillTilemapRect(loadingScreen->bgConfig, loadingScreen->layer, 0, 0, 0, 32, 24, 16);

        topPos = (loadingScreen->topDist * loadingScreen->counter) / loadingScreen->duration;
        bottomPos = (loadingScreen->bottomDist * loadingScreen->counter) / loadingScreen->duration;
        topPos += loadingScreen->topStart;
        bottomPos += loadingScreen->bottomStart;

        if (topPos > 0) {
            Bg_CopyToTilemapRect(loadingScreen->bgConfig, loadingScreen->layer, 0, 0, 32, topPos, loadingScreen->screenData->rawData, 0, 32 - topPos, 32, 32);
        }

        if ((32 - bottomPos) > 0) {
            Bg_CopyToTilemapRect(loadingScreen->bgConfig, loadingScreen->layer, 0, 32 - bottomPos, 32, bottomPos, loadingScreen->screenData->rawData, 0, 0, 32, 32);
        }

        Bg_ScheduleTilemapTransfer(loadingScreen->bgConfig, loadingScreen->layer);
        loadingScreen->counter++;

        return FALSE;
    }

    return TRUE;
}

void PokedexMain_DisplayNameNumberText(Window *window, int dexNumber, int species, enum HeapID heapID);

Window *PokedexMain_DisplayNameNumber(PokedexGraphicData *pokedexgraphicData, const PokedexSortData *pokedexSortData, enum HeapID heapID, int species);

Window *PokedexMain_DisplayNameNumberNational(PokedexTextManager *textMan, enum HeapID heapID, int species);

Window *PokedexMain_DisplayNameNumberLocal(PokedexTextManager *textMan, enum HeapID heapID, int species);

void PokedexMain_EntryNameNumber(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, enum HeapID heapID, int statusIndex, fx32 x, fx32 y);

void ov21_021D1848(PokedexGraphicData *param0, int param1, int param2);

void ov21_021D1858(PokedexSpeciesLabel *pokedexSpeciesLabel, int param1, int param2);

void PokedexMain_DisplayPokemonSprite(PokedexGraphicData *pokedexGraphicData, PokedexSortData *pokedexSortData, int species, int face, int x, int y);

u32 PokedexMain_DisplaySpeciesSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int species, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayUnownSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayShellosSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayGastrodonSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayBurmySprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayWormadamSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayDeoxysSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayShayminSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayGiratinaSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

u32 PokedexMain_DisplayRotomSprite(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, int face, int x, int y, int formIndex, int spriteIndex);

String *PokedexMain_GetMessage(int entryID, enum HeapID heapID);

void FreePokedexApp(PokedexApp *pokedexApp);

void SetGXBanks(void);

void InitG2(enum HeapID heapID);

void ov21_021D1EEC(PokedexApp *pokedexApp);

void InitG3(void);

void ResetFrm(void);
