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

int PokedexMain_Main(ApplicationManager *appMan, int *state);

int PokedexMain_Exit(ApplicationManager *appMan, int *state);

void VBlankCallBack(void *data);

void EntranceTransition(PokedexApp **appPtr);

void ExitTransition(PokedexApp **appPtr);

BOOL TransitionComplete(PokedexApp **appPtr);

extern const UnkFuncPtr_ov21_021E9B74 Unk_ov21_021E9B74[10];

extern const UnkFuncPtr_ov21_021E9B74 Unk_ov21_021E9B34[8];

extern const UnkFuncPtr_ov21_021E9B9C Unk_ov21_021E9B9C[10];

extern const UnkFuncPtr_ov21_021E9B9C Unk_ov21_021E9B54[8];

PokedexApp *PokedexMain_NewPokedexApp(enum HeapID heapID, const PokedexOverlayArgs *pokedexOverlayArgs);

BOOL ov21_021D10B8(PokedexApp *pokedexApp);

void PokedexMain_InitGX(enum HeapID heapID);

void PokedexMain_FreeGraphics(void);

void ov21_021D12D8(PokedexApp *pokedexApp);

PokedexUpdater *ov21_021D12EC(PokedexApp *pokedexApp);

PokedexUpdater *ov21_021D1300(PokedexApp *pokedexApp);

PokedexUpdater *ov21_021D1314(PokedexApp *pokedexApp);

PokedexUpdater *ov21_021D1328(PokedexApp *pokedexApp);

UnkStruct_ov21_021D423C *ov21_021D133C(PokedexApp *pokedexApp);

UnkStruct_ov21_021D423C *ov21_021D1350(PokedexApp *pokedexApp);

UnkStruct_ov21_021D423C *ov21_021D1364(PokedexApp *pokedexApp);

UnkStruct_ov21_021D423C *ov21_021D1378(PokedexApp *pokedexApp);

int *ov21_021D138C(PokedexApp *pokedexApp);

int *ov21_021D13A0(PokedexApp *pokedexApp);

int *ov21_021D13B4(PokedexApp *pokedexApp);

int *ov21_021D13C8(PokedexApp *pokedexApp);

BOOL *ov21_021D13DC(PokedexApp *pokedexApp);

PokedexSortData *PokedexMain_GetSortData(PokedexApp *pokedexApp);

PokedexGraphicData *PokedexMain_GetGraphicData(PokedexApp *pokedexApp);

PokedexScreenManager *ov21_021D1410(PokedexApp *pokedexApp, int param1);

PokedexScreenManager *ov21_021D1430(PokedexApp *pokedexApp, int param1);

void ov21_021D144C(Sprite *param0, int param1);

void PokedexMain_SetButtonY(Sprite *sprite, PokedexTextData *textData, int setY);

void ov21_021D1524(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void PokedexMain_SetHitTableRect(TouchScreenHitTable *hitTable, int top, int bottom, int left, int right);

void PokedexMain_SetLoadingScreenParams(PokedexLoadingScreen *pokedexLoadingScreen, BgConfig *bgConfig, int layer, NNSG2dScreenData *screenData, int topStart, int topEnd, int bottomStart, int bottomEnd, int duration);

BOOL PokedexMain_LoadingScreenMove(PokedexLoadingScreen *loadingScreen);

void PokedexMain_DisplayNameNumberText(Window *window, int dexNumber, int species, enum HeapID heapID);

Window *PokedexMain_DisplayNameNumber(PokedexGraphicData *pokedexgraphicData, const PokedexSortData *pokedexSortData, enum HeapID heapID, int species);

Window *PokedexMain_DisplayNameNumberNational(PokedexTextManager *textMan, enum HeapID heapID, int species);

Window *PokedexMain_DisplayNameNumberLocal(PokedexTextManager *textMan, enum HeapID heapID, int species);

void PokedexMain_EntryNameNumber(PokedexGraphicData *pokedexGraphicData, const PokedexSortData *pokedexSortData, enum HeapID heapID, int statusIndex, fx32 x, fx32 y)
{
    PokedexDisplayBox displayBox;
    VecFx32 position;
    u32 isNationalDex = PokedexSort_IsNationalDex(pokedexSortData);

    const SpeciesCaughtStatus *speciesCaughtStatus = PokedexSort_StatusIndexToCaughtStatus(pokedexSortData, statusIndex);
    Sprite *nameTag = PokedexGraphics_GetNameTag(pokedexGraphicData);
    Sprite *caughtIcon = PokedexGraphics_GetCaughtIcon(pokedexGraphicData);

    position.x = x;
    position.y = y;

    Sprite_SetPosition(nameTag, &position);
    Sprite_SetDrawFlag(nameTag, TRUE);

    if (speciesCaughtStatus->caughtStatus == CS_CAUGHT) {
        position.x = x + (-54 * FX32_ONE);
        position.y = y;

        Sprite_SetPosition(caughtIcon, &position);
        Sprite_SetDrawFlag(caughtIcon, TRUE);
    } else {
        Sprite_SetDrawFlag(caughtIcon, FALSE);
    }

    SpriteResource *v4 = PokedexGraphics_GetSpeciesLabelSpriteResource(pokedexGraphicData, 1);

    displayBox.textMan = pokedexGraphicData->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(v4, NULL);
    displayBox.sprite = nameTag;
    displayBox.x = -(128 / 2);
    displayBox.y = -(16 / 2);
    displayBox.spriteResourcePriority = 0;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = heapID;

    Window *window = PokedexMain_DisplayNameNumber(pokedexGraphicData, pokedexSortData, heapID, speciesCaughtStatus->species);
    displayBox.window = window;

    PokedexGraphics_UpdatePokedexSpeciesLabel(pokedexGraphicData, &displayBox, 0, speciesCaughtStatus->species, isNationalDex);
    PokedexTextManager_FreeWindow(window);
}

void ov21_021D1848(PokedexGraphicData *param0, int param1, int param2)
{
    ov21_021D1858(&param0->pokedexSpeciesLabel, param1, param2);
}

void ov21_021D1858(PokedexSpeciesLabel *pokedexSpeciesLabel, int param1, int param2)
{
    VecFx32 v0;

    v0.x = param1 << FX32_SHIFT;
    v0.y = param2 << FX32_SHIFT;

    Sprite_SetPosition(pokedexSpeciesLabel->nameTag, &v0);
    v0.x += (-54 * FX32_ONE);
    Sprite_SetPosition(pokedexSpeciesLabel->caughtIcon, &v0);

    if (pokedexSpeciesLabel->textData->fontOAM) {
        sub_02012938(pokedexSpeciesLabel->textData->fontOAM);
    }
}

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
