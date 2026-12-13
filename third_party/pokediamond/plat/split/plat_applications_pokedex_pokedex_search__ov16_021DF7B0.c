#include "applications/pokedex/pokedex_search.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "font.h"
#include "heap.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

#define EXITSEARCH (1 << 1)

enum ScreenState {
    SS_MENU,
    SS_SEARCH,
    SS_LOADING,
    SS_RETURN,
    SS_EXIT
};

typedef struct {
    int *exitFlag;
    PokedexSortData *unk_04;
    UnkStruct_ov21_021D5B68 *unk_08;
    enum FilterMethod filterMethod;
    enum SortOrder sortOrder;
    enum FilterName filterName;
    enum FilterType typeFilter1;
    enum FilterType typeFilter2;
    enum FilterForm filterForm;
    BOOL screenChange;
    BOOL applyFilter;
    BOOL noneFound;
    enum ScreenState screenState;
    int screenTimer;
} PokedexSearchSettings;

typedef struct {
    enum FilterMethod filterMethod;
    enum SortOrder sortOrder;
    enum FilterName filterName;
    enum FilterType typeFilter1;
    enum FilterType typeFilter2;
    enum FilterForm filterForm;
    BOOL noneFound;
    int noneFoundTimer;
    Sprite *form;
    SpriteResource *searchGraphics[4];
    PokedexLoadingScreen loadingScreen;
    Sprite *pokeball;
    void *tileMap;
    NNSG2dScreenData *screenData;
} PokedexSearchDisplay;

PokedexSearchSettings *InitSearchSettings(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021D8724(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021D874C(enum HeapID heapID, PokedexApp *param1);
void FreeSearchSettings(PokedexSearchSettings *searchSettings);
void ov21_021D879C(PokedexGraphicData **param0);
void ov21_021D87B0(UnkStruct_ov21_021D4660 *param0);
int ov21_021D87C8(void);
int ResetSearchSettings(PokedexDataManager *dataMan, void *data);
int UpdateScreenState(PokedexDataManager *dataMan, void *data);
int ov21_021D8928(PokedexDataManager *dataMan, void *data);
int EnterPokedexSearch(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int UpdateDisplay(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ExitPokedexSearch(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void LoadingScreenTransition(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);
void LoadingScreenAnimation(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);
void SearchingMessage(PokedexGraphicData **param0, enum HeapID heapID);
void ReturnSearchDisplay(PokedexGraphicData **param0, PokedexSearchDisplay *searchDisplay, enum HeapID heapID);
void DefaultDisplay(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, const int *param3, enum HeapID heapID);
void ClearScreen(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);
void ov21_021D8B8C(PokedexGraphicData **param0, const PokedexSearchSettings *searchSettings, enum HeapID heapID);
void GetSearchGraphics(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, enum HeapID heapID);
void FreeSearchGraphics(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);
void InitCellActors(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);
void FreeCellActors(PokedexSearchDisplay *searchDisplay);
void GetDisplayMap(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID, int param4);
void FreeDisplayMap(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);
void UpdateSelectionDisplay(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);
void FilterMethodMap(PokedexGraphicData **param0, int filterMethod, enum HeapID heapID);
void DescriptionMessage(PokedexGraphicData **param0, int filterMethod, enum HeapID heapID);
void SortOrderMessage(PokedexGraphicData **param0, int sortOrder, enum HeapID heapID);
void FilterNameMessage(PokedexGraphicData **param0, int filterName, enum HeapID heapID);
void FilterType1Message(PokedexGraphicData **param0, int typeFilter1, enum HeapID heapID);
void FilterType2Message(PokedexGraphicData **param0, int typeFilter2, enum HeapID heapID);
void FilterTypeMessage(PokedexGraphicData **param0, int typeFilter, enum HeapID heapID, int y);
void FilterFormSilhouette(PokedexSearchDisplay *searchDisplay, int filterForm);
void EmptyDexMessage(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021D8C00(PokedexGraphicData **param0);

void PokedexSearch_TransitionFunctions(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void PokedexSearch_FreeData(PokedexScreenManager *param0);

void PokedexSearch_SetFilterMethod(PokedexScreenManager *param0, enum FilterMethod filterMethod);

enum FilterMethod PokedexSearch_GetFilterMethod(const PokedexScreenManager *param0);

void PokedexSearch_SetSortOrder(PokedexScreenManager *param0, enum SortOrder sortOrder);

enum SortOrder PokedexSearch_GetSortOrder(const PokedexScreenManager *param0);

void PokedexSearch_SetFilterName(PokedexScreenManager *param0, enum FilterName filterName);

enum FilterName PokedexSearch_GetFilterName(const PokedexScreenManager *param0);

void PokedexSearch_SetFilterType(PokedexScreenManager *param0, enum FilterType filterType, int typeSlot);

enum FilterType PokedexSearch_GetFilterType(const PokedexScreenManager *param0, int typeSlot);

void PokedexSearch_SetFilterForm(PokedexScreenManager *param0, enum FilterForm filterForm);

enum FilterForm PokedexSearch_GetFilterForm(const PokedexScreenManager *param0);

void PokedexSearch_SetFilteredState(PokedexScreenManager *param0, BOOL applyFilter);

BOOL PokedexSearch_GetFilteredState(const PokedexScreenManager *param0);

int PokedexSearch_GetScreenState(const PokedexScreenManager *param0);

int PokedexSearch_GetScreenTimer(const PokedexScreenManager *param0);

PokedexSearchSettings *InitSearchSettings(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021D8724(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021D874C(enum HeapID heapID, PokedexApp *param1);

void FreeSearchSettings(PokedexSearchSettings *searchSettings);

void ov21_021D879C(PokedexGraphicData **param0);

void ov21_021D87B0(UnkStruct_ov21_021D4660 *param0);

int ov21_021D87C8(void);

int ResetSearchSettings(PokedexDataManager *dataMan, void *data);

int UpdateScreenState(PokedexDataManager *dataMan, void *data);

int ov21_021D8928(PokedexDataManager *dataMan, void *data);

int EnterPokedexSearch(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int UpdateDisplay(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ExitPokedexSearch(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void DefaultDisplay(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, const int *param3, enum HeapID heapID);

void ClearScreen(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);

void ov21_021D8B8C(PokedexGraphicData **param0, const PokedexSearchSettings *searchSettings, enum HeapID heapID);

void GetDisplayMap(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID, int param4);

void FreeDisplayMap(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);

void ov21_021D8C00(PokedexGraphicData **param0);

void GetSearchGraphics(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, enum HeapID heapID);

void FreeSearchGraphics(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1);

void InitCellActors(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);

void FreeCellActors(PokedexSearchDisplay *searchDisplay);

void DescriptionMessage(PokedexGraphicData **param0, int filterMethod, enum HeapID heapID);

void EmptyDexMessage(PokedexGraphicData **param0, enum HeapID heapID);

void UpdateSelectionDisplay(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);

void FilterMethodMap(PokedexGraphicData **param0, int filterMethod, enum HeapID heapID);

void SortOrderMessage(PokedexGraphicData **param0, int sortOrder, enum HeapID heapID);

void FilterNameMessage(PokedexGraphicData **param0, int filterName, enum HeapID heapID);

void FilterTypeMessage(PokedexGraphicData **param0, int typeFilter, enum HeapID heapID, int y);

void FilterType1Message(PokedexGraphicData **param0, int typeFilter1, enum HeapID heapID)
{
    FilterTypeMessage(param0, typeFilter1, heapID, 102);
}

void FilterType2Message(PokedexGraphicData **param0, int typeFilter2, enum HeapID heapID)
{
    FilterTypeMessage(param0, typeFilter2, heapID, 120);
}

void FilterFormSilhouette(PokedexSearchDisplay *searchDisplay, int filterForm)
{
    if (filterForm == FF_NONE) {
        Sprite_SetDrawFlag(searchDisplay->form, FALSE);
    } else {
        Sprite_SetDrawFlag(searchDisplay->form, TRUE);

        switch (filterForm) {
        case FF_QUADRUPED:
            Sprite_SetAnim(searchDisplay->form, 3);
            break;
        case FF_BIPEDALTAILLESS:
            Sprite_SetAnim(searchDisplay->form, 4);
            break;
        case FF_BIPEDALTAILED:
            Sprite_SetAnim(searchDisplay->form, 5);
            break;
        case FF_SERPENTINE:
            Sprite_SetAnim(searchDisplay->form, 6);
            break;
        case FF_MULTIWINGED:
            Sprite_SetAnim(searchDisplay->form, 7);
            break;
        case FF_WINGED:
            Sprite_SetAnim(searchDisplay->form, 8);
            break;
        case FF_INSECTOID:
            Sprite_SetAnim(searchDisplay->form, 9);
            break;
        case FF_HEADBASE:
            Sprite_SetAnim(searchDisplay->form, 10);
            break;
        case FF_HEADARMS:
            Sprite_SetAnim(searchDisplay->form, 11);
            break;
        case FF_HEADLEGS:
            Sprite_SetAnim(searchDisplay->form, 12);
            break;
        case FF_TENTACLES:
            Sprite_SetAnim(searchDisplay->form, 13);
            break;
        case FF_FINS:
            Sprite_SetAnim(searchDisplay->form, 14);
            break;
        case FF_HEAD:
            Sprite_SetAnim(searchDisplay->form, 15);
            break;
        case FF_MULTIBODY:
            Sprite_SetAnim(searchDisplay->form, 16);
            break;
        default:
            break;
        }
    }
}

void LoadingScreenTransition(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID)
{
    if (searchSettings->screenTimer == 4) {
        if (searchSettings->screenState == SS_SEARCH) {
            PokedexMain_SetLoadingScreenParams(&searchDisplay->loadingScreen, (*param1)->bgConfig, 2, searchDisplay->screenData, 0, 12, 0, 20, 4);
        } else {
            ReturnSearchDisplay(param1, searchDisplay, heapID);

            PokedexMain_SetLoadingScreenParams(&searchDisplay->loadingScreen, (*param1)->bgConfig, 2, searchDisplay->screenData, 12, 0, 20, 0, 4);
        }
    }

    PokedexMain_LoadingScreenMove(&searchDisplay->loadingScreen);
}

void LoadingScreenAnimation(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID)
{
    if (searchSettings->screenTimer == 32) {
        Sprite_SetDrawFlag(searchDisplay->pokeball, TRUE);
        SearchingMessage(param1, heapID);
    } else if (searchSettings->screenTimer == 0) {
        Sprite_SetDrawFlag(searchDisplay->pokeball, FALSE);
        Window_FillTilemap(&(*param1)->window, 0);
        Window_ScheduleCopyToVRAM(&(*param1)->window);
    }

    int time = 4 - searchSettings->screenTimer;
    int angle = ((180 * 0xffff) / 360) * time;
    angle = angle / 4;

    Sprite_SetAffineZRotation(searchDisplay->pokeball, (u16)angle);
}

void SearchingMessage(PokedexGraphicData **param0, enum HeapID heapID);

void ReturnSearchDisplay(PokedexGraphicData **param0, PokedexSearchDisplay *searchDisplay, enum HeapID heapID);
