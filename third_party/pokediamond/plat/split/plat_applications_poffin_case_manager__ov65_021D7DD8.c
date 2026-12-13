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

static int UpdateApp(PoffinManager *app);
static int LoadApp(PoffinManager *app);
static int UnloadApp(PoffinManager *app);
static void SetGXBanks(void);
static void InitBackgrounds(PoffinManager *app);
static void FreeBackgrounds(PoffinManager *app);
static void LoadGraphics(PoffinManager *app);
static void Dummy(PoffinManager *app);
static void InitWindows(PoffinManager *app);
static void FreeWindows(PoffinManager *app);
static void InitMessages(PoffinManager *app);
static void FreeMessages(PoffinManager *app);
void InitSprites(PoffinManager *app);
static void FreeSprites(PoffinManager *app);
static int State_SelectPoffin(PoffinManager *app);
static int State_InitActionMenu(PoffinManager *app);
static int State_SelectAction(PoffinManager *app);
static int State_InitDeletePoffinConfirm(PoffinManager *app);
static int State_ConfirmDeletePoffin(PoffinManager *app);
static int State_DeletePoffin(PoffinManager *app);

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

void FreeMessages(PoffinManager *app);

enum {
    SPRITE_TEMPLATE_LIST_0,
    SPRITE_TEMPLATE_LIST_1,
    SPRITE_TEMPLATE_LIST_2,
    SPRITE_TEMPLATE_FLAVOR_ICON,
    SPRITE_TEMPLATE_FLAVOR_BUTTON,
};

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void InitSprites(PoffinManager *app)
{
    for (int i = 0; i < NUM_LIST_SPRITES; i++) {
        app->listSprites[i] = SpriteSystem_NewSpriteFromResourceHeader(app->spriteSys, app->spriteMan, &sSpriteTemplates[i]);
        Sprite_SetDrawFlag(app->listSprites[i], TRUE);
    }

    Sprite_SetAnimateFlag(app->listSprites[0], FALSE);
    Sprite_SetAnimateFlag(app->listSprites[1], TRUE);
    Sprite_SetAnimateFlag(app->listSprites[2], TRUE);

    for (int i = 0; i < FLAVOR_MAX; i++) {
        static const struct {
            u16 x, y;
        } sTypeIconPositions[] = {
            [FLAVOR_SPICY] = { 40, 156 },
            [FLAVOR_DRY] = { 54, 165 },
            [FLAVOR_SWEET] = { 49, 180 },
            [FLAVOR_BITTER] = { 31, 180 },
            [FLAVOR_SOUR] = { 26, 165 }
        };

        app->flavorSprites[i] = SpriteSystem_NewSpriteFromResourceHeader(app->spriteSys, app->spriteMan, &sSpriteTemplates[SPRITE_TEMPLATE_FLAVOR_ICON]);

        Sprite_SetDrawFlag(app->flavorSprites[i], TRUE);
        Sprite_SetAnim(app->flavorSprites[i], i + 3);
        Sprite_SetPositionXY(app->flavorSprites[i], sTypeIconPositions[i].x, sTypeIconPositions[i].y);
    }

    for (int i = 0; i < FLAVOR_MAX + 1; i++) {
        static const struct {
            u16 x, y;
        } sButtonPositions[] = {
            [FLAVOR_SPICY] = { 128, 48 },
            [FLAVOR_DRY] = { 192, 96 },
            [FLAVOR_SWEET] = { 168, 162 },
            [FLAVOR_BITTER] = { 88, 164 },
            [FLAVOR_SOUR] = { 64, 96 },
            [FLAVOR_MAX] = { 128, 116 }
        };

        app->buttonSprites[i] = SpriteSystem_NewSpriteFromResourceHeader(app->spriteSys, app->spriteMan, &sSpriteTemplates[SPRITE_TEMPLATE_FLAVOR_BUTTON]);

        Sprite_SetDrawFlag(app->buttonSprites[i], TRUE);
        Sprite_SetAnim(app->buttonSprites[i], i * 3);
        Sprite_SetAnimSpeed(app->buttonSprites[i], FX32_CONST(2));
        Sprite_SetExplicitPalette(app->buttonSprites[i], i + 2);
        Sprite_SetAnimateFlag(app->buttonSprites[i], FALSE);
        Sprite_SetPositionXY(app->buttonSprites[i], sButtonPositions[i].x, sButtonPositions[i].y);
    }

    app->poffinSprite = PoffinSprite_New(app->poffinSpriteMan, 0, 231, 76, 0, 1, 0, FALSE);

    ManagedSprite_SetDrawFlag(app->poffinSprite->sprite, FALSE);
}

void FreeSprites(PoffinManager *app);
