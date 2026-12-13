#include "applications/poffin_case/menus.h"

#include <nitro.h>

#include "applications/poffin_case/main.h"
#include "applications/poffin_case/manager.h"

#include "bg_window.h"
#include "font.h"
#include "list_menu.h"
#include "menu.h"
#include "poffin_sprite.h"
#include "poffin_types.h"
#include "render_text.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"

#define POFFIN_LIST_VIEW_HEIGHT 6

static void DummyCallback(ListMenu *menu, u32 unused, u8 unused2);
static void UpdateSelectedPoffin(ListMenu *menu, u32 index, u8 onInit);
static void PlaySound(ListMenu *menu, u32 index, u8 onInit);

extern const ListMenuTemplate sPoffinMenuTemplate;

extern const ListMenuTemplate sActionMenuTemplate;

void ResetPoffinsFilterDetails(PoffinCaseAppItem *poffin);

void PrintMessageBox(PoffinManager *app, String *string, u8 renderDelay, u8 hasScroll);

u16 PoffinManager_FilterPoffins(PoffinCaseAppData *appData, PoffinManager *app);

void PoffinManager_InitPoffinList(PoffinManager *app);

void PoffinManager_FreePoffinList(PoffinManager *app, BOOL clear);

void PoffinManager_UpdateFilterButton(PoffinManager *app, u8 poffinType, u8 buttonAction);

void PoffinManager_UpdatePoffinFilter(PoffinManager *app, u8 poffinType);

void PoffinManager_UpdateFlavorSprites(PoffinManager *app, PoffinCaseAppItem *poffin);

void DummyCallback(ListMenu *menu, u32 unused, u8 unused2);

void UpdateSelectedPoffin(ListMenu *menu, u32 index, u8 onInit);

void PoffinManager_CreateActionMenu(PoffinManager *app);

void PoffinManager_FreeActionMenu(PoffinManager *app);

void PlaySound(ListMenu *menu, u32 index, u8 onInit);

void PoffinManager_ShowDiscardQuestion(PoffinManager *app);

void PoffinManager_ShowThrownOutMessage(PoffinManager *app);

void PoffinManager_CreateYesNoMenu(PoffinManager *app)
{
    static const WindowTemplate winTemplate = {
        1, 26, 13, 5, 4, 13, 463
    };

    app->yesNoMenu = Menu_MakeYesNoChoice(app->bgConfig, &winTemplate, 31, 15, app->heapID);
}

void PoffinManager_PrintHeaderandButtons(PoffinManager *app)
{
    Text_AddPrinterWithParamsAndColor(
        &app->windows[5],
        FONT_SYSTEM,
        app->messages.headerStr,
        4,
        0,
        TEXT_SPEED_INSTANT,
        TEXT_COLOR(1, 2, 0),
        NULL);

    TextColor buttonTextColor = TEXT_COLOR(2, 3, 1);
    for (int i = 0; i < FLAVOR_MAX + 1; i++) {
        static const u8 yOffsets[] = { 2, 10, 4, 6, 10, 6 };

        int width = 64 - Font_CalcStringWidth(FONT_SUBSCREEN, app->messages.flavorStrs[i], 0);
        Text_AddPrinterWithParamsAndColor(
            &app->windows[7 + i],
            FONT_SUBSCREEN,
            app->messages.flavorStrs[i],
            width / 2,
            yOffsets[i],
            TEXT_SPEED_INSTANT,
            buttonTextColor,
            NULL);
    }
}
