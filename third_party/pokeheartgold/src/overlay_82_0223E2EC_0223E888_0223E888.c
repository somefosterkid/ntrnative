#include "global.h"
#include "gf_gfx_planes.h"
#include "pm_string.h"
#include "save.h"
#include "options.h"
#include "filesystem.h"
#include "palette.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "message_format.h"
#include "overlay_manager.h"
#include "overlay_117.h"
#include "message_printer.h"
#include "msgdata.h"
#include "pokemon_summary_app.h"
#include "list_menu_items.h"
#include "overlay_82_battle_hall_app.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct BattleHallApp;

struct BattleHallAppSprite;

struct ExecutiveEncounterEffect;

struct BgConfig;

struct MessagePrinter;

struct G2dRenderer;

struct ListMenu2D;

struct ListMenu2DTemplate;

struct MsgData;

struct NARC;

struct Options;

struct PaletteData;

struct Party;

struct PokemonSummary;

struct SaveData;

struct Sprite;

struct SpriteList;

struct SpriteResource;

struct SpriteResourceCollection;

struct String;

struct ListMenuItem;

struct MessageFormat;

struct Window;

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

typedef struct BattleHallAppSprite BattleHallAppSprite;

void ov82_0223FCB0(BattleHallAppSprite *sprite, BOOL draw);


typedef struct ListMenu2DTemplate {
    ListMenuItem *choices;
    Window *window;
    u8 fontID;
    u8 xSize;
    u8 ySize;
    u8 lineSpacing : 4;
    u8 suppressCursor : 2;
    u8 loopAround : 2;
} ListMenu2DTemplate;

typedef struct ListMenu2D ListMenu2D;

void ClearFrameAndWindow2(Window *window, u8 skipTransfer);

enum BattleHallAppState {
    STATE_FADE_IN = 0,
    STATE_MON_SUMMARY,
    STATE_SELECT_BATTLE,
    STATE_MULTI_CONFIRM,
    STATE_SYNC_BEFORE_EXIT,
    STATE_FADE_OUT,
    STATE_CLOSE_MESSAGE,
};

void ov82_0223F834(BattleHallApp *app);

void LoadMainScreenBackground(BattleHallApp *app, enum GFBgLayer bgLayer);

void LoadSubScreenBackground(BattleHallApp *app, enum GFBgLayer bgLayer);

void BattleArcadeGameBoard_SetState(BattleHallApp *app, int *state, enum BattleHallAppState nextState);

BOOL ov82_0223E888(BattleHallApp *app);

BOOL ov82_0223E888(BattleHallApp *app) {
    switch (app->subState) {
    case 0:
        ov82_0223F834(app);
        ov82_0223FCB0(app->monSprite, TRUE);
        ClearFrameAndWindow2(&app->windows[0], 0);

        app->subState++;
        break;
    case 1:
        return 1;
    }

    return 0;
}
