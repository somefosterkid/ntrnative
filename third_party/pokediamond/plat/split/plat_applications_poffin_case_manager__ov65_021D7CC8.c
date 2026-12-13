#include "pch/global_pch.h"
#define MessageLoader_GetNewString NewString_ReadMsgData
#define MessageLoader_Init NewMsgDataFromNarc
#define Options_TextFrameDelay Options_GetTextFrameDelay
#define StringTemplate_New MessageFormat_New_Custom
#define String_Init String_New
#include "pch/global_pch.h"
#include "applications/poffin_case/manager.h"

#include <nitro.h>

#include "applications/poffin_case/main.h"
#include "applications/poffin_case/menus.h"
#include "applications/poffin_case/sprites.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "poffin_sprite.h"
#include "poffin_types.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/poffin_case/poru_gra.naix"
#include "res/graphics/sprite_templates/poffin_case.h"
#include "res/text/bank/poffin_case.h"

typedef enum PoffinManagerState {
    STATE_SELECT_POFFIN = 0,
    STATE_INIT_ACTION_MENU,
    STATE_SELECT_ACTION,
    STATE_INIT_DELETE_POFFIN_CONFIRM,
    STATE_CONFIRM_DELETE_POFFIN,
    STATE_DELETE_POFFIN,
} PoffinManagerState;

typedef BOOL (*PoffinManagerStateFunc)(PoffinManager *);

int UpdateApp(PoffinManager *app);
int LoadApp(PoffinManager *app);
int UnloadApp(PoffinManager *app);
void SetGXBanks(void);
void InitBackgrounds(PoffinManager *app);
void FreeBackgrounds(PoffinManager *app);
void LoadGraphics(PoffinManager *app);
void Dummy(PoffinManager *app);
void InitWindows(PoffinManager *app);
void FreeWindows(PoffinManager *app);
void ov65_021D7CC8(PoffinManager *app);
void FreeMessages(PoffinManager *app);
void InitSprites(PoffinManager *app);
void FreeSprites(PoffinManager *app);
int State_SelectPoffin(PoffinManager *app);
int State_InitActionMenu(PoffinManager *app);
int State_SelectAction(PoffinManager *app);
int State_InitDeletePoffinConfirm(PoffinManager *app);
int State_ConfirmDeletePoffin(PoffinManager *app);
int State_DeletePoffin(PoffinManager *app);

extern const PoffinManagerStateFunc sStateFuncs[];

BOOL PoffinManager_Init(ApplicationManager *appMan, int *unused);

BOOL PoffinManager_Main(ApplicationManager *appMan, int *unused);

BOOL PoffinManager_Exit(ApplicationManager *appMan, int *unused);

int UpdateApp(PoffinManager *app);

void ov65_021D76DC(void *ptr);

int ProcessTouchScreenAction(PoffinManager *app);

BOOL State_SelectPoffin(PoffinManager *app);

BOOL State_InitActionMenu(PoffinManager *app);

BOOL State_SelectAction(PoffinManager *app);

BOOL State_InitDeletePoffinConfirm(PoffinManager *app);

BOOL State_ConfirmDeletePoffin(PoffinManager *app);

BOOL State_DeletePoffin(PoffinManager *app);

BOOL LoadApp(PoffinManager *app);

int UnloadApp(PoffinManager *app);

void SetGXBanks(void);

void InitBackgrounds(PoffinManager *app);

void FreeBackgrounds(PoffinManager *app);

void LoadGraphics(PoffinManager *poffinCase);

void Dummy(PoffinManager *app);

void InitWindows(PoffinManager *app);

void FreeWindows(PoffinManager *app);

void ov65_021D7CC8(PoffinManager *app)
{
    Font_InitManager(FONT_SUBSCREEN, app->heapID);

    app->msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x19C, app->heapID);
    app->poffinTypes = PoffinTypeList_New(app->heapID);
    app->messages.template = StringTemplate_New(2, 64, app->heapID);
    app->messages.string = String_Init(64, app->heapID);
    app->messages.closeStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_Close);
    app->messages.listItemStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_ListItem);
    app->messages.smoothStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_Smooth);
    app->messages.discardStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_Discard);
    app->messages.thrownOutStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_ThrownOut);
    app->messages.headerStr = MessageLoader_GetNewString(app->msgLoader, PoffinCase_Text_PoffinCase);

    for (int i = 0; i < FLAVOR_MAX + 1; i++) {
        app->messages.flavorStrs[i] = MessageLoader_GetNewString(app->msgLoader, 11 + i);

        if (i >= FLAVOR_MAX) {
            break;
        }

        app->messages.flavorDescs[i] = MessageLoader_GetNewString(app->msgLoader, 17 + i);
    }

    app->messages.textDelay = Options_TextFrameDelay(app->data->options);
}

void FreeMessages(PoffinManager *app);

enum {
    SPRITE_TEMPLATE_LIST_0,
    SPRITE_TEMPLATE_LIST_1,
    SPRITE_TEMPLATE_LIST_2,
    SPRITE_TEMPLATE_FLAVOR_ICON,
    SPRITE_TEMPLATE_FLAVOR_BUTTON,
};

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void InitSprites(PoffinManager *app);

void FreeSprites(PoffinManager *app);
