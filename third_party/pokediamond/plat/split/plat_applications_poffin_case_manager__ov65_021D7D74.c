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
void InitMessages(PoffinManager *app);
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

void VBlankCallback(void *ptr);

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

void InitMessages(PoffinManager *app);

void FreeMessages(PoffinManager *app)
{
    for (int i = 0; i < FLAVOR_MAX + 1; i++) {
        String_Free(app->messages.flavorStrs[i]);

        if (i >= FLAVOR_MAX) {
            break;
        }

        String_Free(app->messages.flavorDescs[i]);
    }

    String_Free(app->messages.headerStr);
    String_Free(app->messages.thrownOutStr);
    String_Free(app->messages.discardStr);
    String_Free(app->messages.smoothStr);
    String_Free(app->messages.listItemStr);
    String_Free(app->messages.closeStr);
    String_Free(app->messages.string);
    StringTemplate_Free(app->messages.template);
    PoffinTypeList_Free(app->poffinTypes);
    MessageLoader_Free(app->msgLoader);
    Font_Free(FONT_SUBSCREEN);
}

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
