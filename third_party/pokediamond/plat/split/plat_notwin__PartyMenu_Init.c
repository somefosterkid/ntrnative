#include "pch/global_pch.h"
#define GXLayers_DisableEngineALayers GfGfx_DisableEngineAPlanes
#define GXLayers_DisableEngineBLayers GfGfx_DisableEngineBPlanes
#define GXLayers_EngineBToggleLayers GfGfx_EngineBTogglePlanes
#define SetAutorepeat SetKeyRepeatTimers
#define SetVBlankCallback Main_SetVBlankIntrCB
#define StartScreenFade BeginNormalPaletteFade
/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"

#include <nitro.h>
#include <string.h>
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/items.h"
#include "generated/moves.h"
#include "generated/pokemon_contest_types.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "bag.h"
#include "battle_regulation.h"
#include "battle_regulation_validation.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_overlay.h"
#include "graphics.h"
#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "heap.h"
#include "height_weight_data.h"
#include "item.h"
#include "item_use_pokemon.h"
#include "journal.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "tv_segment.h"
#include "unk_0206B9D8.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"
#include "res/graphics/party_menu/party_menu_graphics.naix"
#include "res/text/bank/party_menu.h"

#define MON_BALL_BUTTON_TOP_ROW_TOP_BOUND       24
#define MON_BALL_BUTTON_TOP_ROW_BOTTOM_BOUND    63
#define MON_BALL_BUTTON_MIDDLE_ROW_TOP_BOUND    80
#define MON_BALL_BUTTON_MIDDLE_ROW_BOTTOM_BOUND 119
#define MON_BALL_BUTTON_BOTTOM_ROW_TOP_BOUND    136
#define MON_BALL_BUTTON_BOTTOM_ROW_BOTTOM_BOUND 175
#define MON_BALL_BUTTON_LEFT_COL_LEFT_BOUND   8
#define MON_BALL_BUTTON_LEFT_COL_RIGHT_BOUND  47
#define MON_BALL_BUTTON_RIGHT_COL_LEFT_BOUND  208
#define MON_BALL_BUTTON_RIGHT_COL_RIGHT_BOUND 247
#define TOUCH_BUTTON_TILE_WIDTH  5
#define TOUCH_BUTTON_TILE_HEIGHT 5
enum PartyMenuCursorPosition {
    POS_MEMBER_0 = 0,
    POS_MEMBER_1,
    POS_MEMBER_2,
    POS_MEMBER_3,
    POS_MEMBER_4,
    POS_MEMBER_5,
    POS_CONFIRM,
    POS_CANCEL,
};
enum FieldMoveTransferHPTarget {
    HP_TRANSFER_VALID_TARGET,
    HP_TRANSFER_INVALID_TARGET,
    HP_TRANSFER_EGG_TARGET
};
enum PartyMenuInput {
    PARTY_MENU_INPUT_CONFIRM,
    PARTY_MENU_INPUT_DIRECTION_PAD,
    PARTY_MENU_INPUT_TOUCH_SCREEN,
    PARTY_MENU_INPUT_CANCEL,
    PARTY_MENU_INPUT_4,
    PARTY_MENU_INPUT_NONE
};
#define PARTY_MENU_SELECTION_INELIGIBLE 0
#define PARTY_MENU_SELECTION_ELIGIBLE   1
#define PARTY_MENU_SELECTION_ENTERED    2
#define TEACH_MOVE_RESULT_CANNOT_LEARN      ((u8)-1)
#define TEACH_MOVE_RESULT_MUST_FORGET_FIRST ((u8)-2)
#define TEACH_MOVE_RESULT_ALREADY_LEARNED   ((u8)-3)
#define PRINT_MESSAGE_PRELOADED -1

void PartyMenu_TeardownFormChangeAnim(PartyMenuApplicationDP *application);
BOOL CheckItemSacredAsh(u16 itemID);
enum PartyMenuState PartyMenuCB_HandleSacredAsh(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_TeachMove_HandleInput(PartyMenuApplicationDP *application);
int PartyMenu_MoveSelection_HandleInput(PartyMenuApplicationDP *application);
BOOL PartyMenuFormChange_ChangeForm(PartyMenuApplicationDP *app);
BOOL PartyMenu_DoSwitch(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_ChangeForm(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_WaitABPress(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_WaitABPress2(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_WaitABPressChooseMons(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_WaitForPrinter(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenu_WaitForPrinterThenFormChange(PartyMenuApplicationDP *application);
void PartyMenu_AddWindows(PartyMenuApplicationDP *application);
void PartyMenu_LoadContextMenuStrings(PartyMenuApplicationDP *application);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_InitSpriteResources(PartyMenuApplicationDP *application);
void PartyMenu_InitSprites(PartyMenuApplicationDP *application);
void PartyMenu_UpdateMemberIcons(PartyMenuApplicationDP *application);
void PartyMenu_UpdateTouchButtonEffect(PartyMenuApplicationDP *application);
BOOL PartyMenu_Init(ApplicationManager *appMan, int *state);
BOOL PartyMenu_Main(ApplicationManager *appMan, int *state);
int sub_0207E490(PartyMenuApplicationDP *application);
int sub_0207E518(PartyMenuApplicationDP *application);
int HandleUseItem(PartyMenuApplicationDP *application);
int sub_0207E5F4(PartyMenuApplicationDP *application);
int WaitForPrinter(PartyMenuApplicationDP *application);
int WaitABPressBeforeFadeOut(PartyMenuApplicationDP *application);
int DrawYesNoChoice(PartyMenuApplicationDP *application);
int sub_0207E714(PartyMenuApplicationDP *application);
int HandleTeachMove(PartyMenuApplicationDP *application);
int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);

void sub_0206FB80(void);
void InitBgMainLayer0(BgConfig *bgConfig);
void sub_0206FD24(PartyMenuApplicationDP *application);
void sub_0206FB58(void *param0);
PartyMenuApplicationDP *NewPartyMenuApplication(ApplicationManager *appMan);
void SetupRequestedMode(PartyMenuApplicationDP *application);
void SetupRequestedModePanels(PartyMenuApplicationDP *application);
void InitAnimAndPaletteForSlot(PartyMenuApplicationDP *application, u8 slot, u8 isSelected);
void SetupMenuCursor(PartyMenuApplicationDP *application);
void CheckCancellableMode(PartyMenuApplicationDP *application);
u8 HandleWindowInputEvent(PartyMenuApplicationDP *application, int *partyMenuState);
u8 SelectSwitchSlot(PartyMenuApplicationDP *application);
int ProcessItemApplication(PartyMenuApplicationDP *application);
int PartyMenu_ConfirmItemUpdate(PartyMenuApplicationDP *application);
int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplicationDP *application);
int ProcessPokemonItemSwap(PartyMenuApplicationDP *application);
int HandleContextMenuInput(PartyMenuApplicationDP *application);
int UpdatePokemonFormWithItem(PartyMenuApplicationDP *application);
void sub_0207FE1C(PartyMenuApplicationDP *application);
BOOL ShouldShowSubscreen(PartyMenuApplicationDP *application);
int ProcessMessageResult(PartyMenuApplicationDP *application);
int HandleOverlayCompletion(PartyMenuApplicationDP *application);
BOOL PartyMenu_Init(ApplicationManager *appMan, int *state);
BOOL PartyMenu_Main(ApplicationManager *appMan, int *state);


BOOL PartyMenu_Init(ApplicationManager *appMan, int *state)
{
    PartyMenuApplicationDP *application; // must forward-declare to match

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    G2_BlendNone();
    G2S_BlendNone();

    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_PARTY_MENU, 0x20000);

    application = NewPartyMenuApplication(appMan);

    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_DOWNWARD_IN, FADE_TYPE_DOWNWARD_IN, COLOR_BLACK, 6, 1, HEAP_ID_PARTY_MENU);
    CheckCancellableMode(application);
    sub_0206FB80();
    InitBgMainLayer0(application->bgConfig);
    sub_0206FD24(application);
    EnableTouchPad();
    InitializeTouchPad(4);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_57, SEQ_NONE, 0);

    PartyMenu_AddWindows(application);
    PartyMenu_InitSpriteResources(application);
    PartyMenu_InitSprites(application);

    SetupRequestedMode(application);
    SetupRequestedModePanels(application);
    InitAnimAndPaletteForSlot(application, application->currPartySlot, TRUE);

    if (application->partyMenu->mode == PARTY_MENU_MODE_USE_ITEM || application->partyMenu->mode == PARTY_MENU_MODE_USE_EVO_ITEM) {
        if (CheckItemSacredAsh(application->partyMenu->usedItemID) == FALSE) {
            PartyMenu_PrintShortMessage(application, PartyMenu_Text_UseOnWhichMon, TRUE);
        }
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE) {
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_TeachWhichMon, TRUE);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_GIVE_ITEM || application->partyMenu->mode == PARTY_MENU_MODE_MAILBOX) {
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_GiveToWhichMon, TRUE);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_TEACH_MOVE_DONE
        || application->partyMenu->mode == PARTY_MENU_MODE_LEVEL_MOVE_DONE
        || application->partyMenu->mode == PARTY_MENU_MODE_GIVE_MAIL
        || application->partyMenu->mode == PARTY_MENU_MODE_GIVE_MAIL_DONE) {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], TRUE);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_CONFIRM || application->partyMenu->mode == PARTY_MENU_MODE_BATTLE_TOWER) {
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseMonAndConfirm, TRUE);
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_BALL_SEAL) {
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseMonAndConfirm, TRUE);
    } else if (application->partyMenu->mode != PARTY_MENU_MODE_GIVE_ITEM_DONE) {
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseAPokemon, TRUE);
    } else {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], TRUE);
    }

    PartyMenu_LoadContextMenuStrings(application);
    SetupMenuCursor(application);

    if (ShouldShowSubscreen(application) == FALSE) {
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, FALSE);
    }

    SetVBlankCallback(sub_0206FB58, application);
    NetworkIcon_InitIfConnected();

    return TRUE;
}

BOOL PartyMenu_Main(ApplicationManager *appMan, int *state);
