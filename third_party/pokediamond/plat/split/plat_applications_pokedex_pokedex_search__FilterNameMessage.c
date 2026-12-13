#include "pch/global_pch.h"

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

void FilterType1Message(PokedexGraphicData **param0, int typeFilter1, enum HeapID heapID);

void FilterType2Message(PokedexGraphicData **param0, int typeFilter2, enum HeapID heapID);

void FilterFormSilhouette(PokedexSearchDisplay *searchDisplay, int filterForm);

void LoadingScreenTransition(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);

void LoadingScreenAnimation(PokedexSearchDisplay *searchDisplay, PokedexGraphicData **param1, const PokedexSearchSettings *searchSettings, enum HeapID heapID);

void SearchingMessage(PokedexGraphicData **param0, enum HeapID heapID);

void ReturnSearchDisplay(PokedexGraphicData **param0, PokedexSearchDisplay *searchDisplay, enum HeapID heapID);

void FilterNameMessage(PokedexGraphicData **param0, int filterName, enum HeapID heapID)
{
    PokedexGraphicData *v0 = *param0;
    int entryID;

    Window_FillRectWithColor(&v0->window, 0, 88, 77, 80, 16);

    switch (filterName) {
    case FN_NONE:
        entryID = 115; // D/P pokedex bank (Platinum: pl_msg_pokedex_nonealphabetical)
        break;
    case FN_ABC:
        entryID = pl_msg_pokedex_abc;
        break;
    case FN_DEF:
        entryID = pl_msg_pokedex_def;
        break;
    case FN_GHI:
        entryID = pl_msg_pokedex_ghi;
        break;
    case FN_JKL:
        entryID = pl_msg_pokedex_jkl;
        break;
    case FN_MNO:
        entryID = pl_msg_pokedex_mno;
        break;
    case FN_PQR:
        entryID = pl_msg_pokedex_pqr;
        break;
    case FN_STU:
        entryID = pl_msg_pokedex_stu;
        break;
    case FN_VWX:
        entryID = pl_msg_pokedex_vwx;
        break;
    case FN_YZ:
        entryID = pl_msg_pokedex_yz;
        break;
    }

    String *filterMessage = PokedexMain_GetMessage(entryID, heapID);

    {
        u32 xOffset = 88 + Font_CalcCenterAlignment(FONT_SYSTEM, filterMessage, 0, 80);
        Text_AddPrinterWithParamsAndColor(&v0->window, FONT_SYSTEM, filterMessage, xOffset, 77, TEXT_SPEED_INSTANT, TEXT_COLOR(4, 3, 0), NULL);
    }

    String_Free(filterMessage);
}

void FilterTypeMessage(PokedexGraphicData **param0, int typeFilter, enum HeapID heapID, int y)
{
    PokedexGraphicData *v0 = *param0;
    int entryID;

    Window_FillRectWithColor(&v0->window, 0, 88, y, 80, 16);

    switch (typeFilter) {
    case FT_NONE:
        entryID = 116; // D/P pokedex bank (Platinum: pl_msg_pokedex_dash)
        break;
    case FT_NORMAL:
        entryID = pl_msg_pokedex_normal;
        break;
    case FT_FIGHTING:
        entryID = pl_msg_pokedex_fight;
        break;
    case FT_FLYING:
        entryID = pl_msg_pokedex_flying;
        break;
    case FT_POISON:
        entryID = pl_msg_pokedex_poison;
        break;
    case FT_GROUND:
        entryID = pl_msg_pokedex_ground;
        break;
    case FT_ROCK:
        entryID = pl_msg_pokedex_rock;
        break;
    case FT_BUG:
        entryID = pl_msg_pokedex_bug;
        break;
    case FT_GHOST:
        entryID = pl_msg_pokedex_ghost;
        break;
    case FT_STEEL:
        entryID = pl_msg_pokedex_steel;
        break;
    case FT_FIRE:
        entryID = pl_msg_pokedex_fire;
        break;
    case FT_WATER:
        entryID = pl_msg_pokedex_water;
        break;
    case FT_GRASS:
        entryID = pl_msg_pokedex_grass;
        break;
    case FT_ELECTRIC:
        entryID = pl_msg_pokedex_electric;
        break;
    case FT_PSYCHIC:
        entryID = pl_msg_pokedex_psychic;
        break;
    case FT_ICE:
        entryID = pl_msg_pokedex_ice;
        break;
    case FT_DRAGON:
        entryID = pl_msg_pokedex_dragon;
        break;
    case FT_DARK:
        entryID = pl_msg_pokedex_dark;
        break;
    }

    String *filterMessage = PokedexMain_GetMessage(entryID, heapID);

    {
        u32 x = 88 + Font_CalcCenterAlignment(FONT_SYSTEM, filterMessage, 0, 80);
        Text_AddPrinterWithParamsAndColor(&v0->window, FONT_SYSTEM, filterMessage, x, y, TEXT_SPEED_INSTANT, TEXT_COLOR(4, 3, 0), NULL);
    }

    String_Free(filterMessage);
}
