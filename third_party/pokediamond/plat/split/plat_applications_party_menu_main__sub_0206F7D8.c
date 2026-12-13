#include "applications/party_menu/main.h"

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

#include "applications/party_menu/callbacks.h"
#include "applications/party_menu/context_menu.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/form_change.h"
#include "applications/party_menu/main.h"
#include "applications/party_menu/sprites.h"
#include "applications/party_menu/windows.h"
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

FS_EXTERN_OVERLAY(party_menu_form_change);

typedef struct MemberPanelTemplate {
    u16 panelX;
    u16 panelY;
    u16 speciesIconX;
    u16 speciesIconY;
    u16 ballSpriteX;
    u16 ballSpriteY;
} MemberPanelTemplate;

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

BOOL PartyMenu_Init(ApplicationManager *appMan, int *state);
BOOL PartyMenu_Main(ApplicationManager *appMan, int *state);
BOOL PartyMenu_Exit(ApplicationManager *appMan, int *state);
int sub_0207E490(PartyMenuApplication *application);
int sub_0207E518(PartyMenuApplication *application);
int HandleUseItem(PartyMenuApplication *application);
int sub_0207E5F4(PartyMenuApplication *application);
int WaitForPrinter(PartyMenuApplication *application);
int WaitABPressBeforeFadeOut(PartyMenuApplication *application);
int DrawYesNoChoice(PartyMenuApplication *application);
int sub_0207E714(PartyMenuApplication *application);
int HandleTeachMove(PartyMenuApplication *application);
static int PartyMenu_UseHPTransferFieldMove(PartyMenuApplication *application);
void sub_0207E898(void *param0);
void SetVRAMBanks(void);
void InitBgMainLayer0(BgConfig *bgConfig);
static void InitBgs(BgConfig *bgConfig);
static void sub_0207EA24(BgConfig *param0);
static void LoadGraphics(PartyMenuApplication *application, NARC *narc);
static PartyMenuApplication *NewPartyMenuApplication(ApplicationManager *appMan);
static void SetupRequestedMode(PartyMenuApplication *application);
static void SetupRequestedModePanels(PartyMenuApplication *application);
static u8 sub_0207F984(PartyMenuApplication *application, u8 param1);
u8 PartyMenu_HandleInput(PartyMenuApplication *application);
static void InitAnimAndPaletteForSlot(PartyMenuApplication *application, u8 slot, u8 isSelected);
static void SetupMenuCursor(PartyMenuApplication *application);
static void CheckCancellableMode(PartyMenuApplication *application);
int HandleGameWindowEvent(PartyMenuApplication *application);
static u8 HandleWindowInputEvent(PartyMenuApplication *application, int *partyMenuState);
static u8 SelectSwitchSlot(PartyMenuApplication *application);
static void DrawMemberTouchScreenButton(PartyMenuApplication *application, u8 slot, u8 anim);
static int PartyMenu_GetTouchScreenPartyBallPressed(PartyMenuApplication *application);
u8 HandleSpecialInput(PartyMenuApplication *application);
int ApplyItemEffectOnPokemon(PartyMenuApplication *application);
static u8 CheckItemUsageValidity(PartyMenuApplication *application);
int ProcessItemApplication(PartyMenuApplication *application);
static int UpdatePokemonWithItem(PartyMenuApplication *application, Pokemon *param1, int *param2);
static int PartyMenu_ConfirmItemUpdate(PartyMenuApplication *application);
static int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplication *application);
static int ProcessPokemonItemSwap(PartyMenuApplication *application);
int HandleContextMenuInput(PartyMenuApplication *application);
static int ResetWindowOnInput(PartyMenuApplication *application);
static int UpdatePokemonFormWithItem(PartyMenuApplication *application);
static void CheckContestEligibility(PartyMenuApplication *application, Pokemon *mon, u8 slot);
static u32 CountEarnedRibbonsForContestType(Pokemon *mon, u8 contestType);
static void sub_0207FE1C(PartyMenuApplication *application);
static void CalculateWindowPosition(u8 param0, s16 *param1, s16 *param2);
int CheckForItemApplication(PartyMenuApplication *application);
static u8 CheckDuplicateValues(PartyMenuApplication *application);
static u8 CheckUniqueValues(PartyMenuApplication *application);
static u8 CheckEqualityInArray(PartyMenuApplication *application);
static BOOL ShouldShowSubscreen(PartyMenuApplication *application);
static G3DPipelineBuffers *InitG3DPipeline(enum HeapID heapID);
static void G3DPipelineCallback(void);
static void FreeG3DPipeline(G3DPipelineBuffers *pipelineBuffers);
static int ProcessMessageResult(PartyMenuApplication *application);
static int HandleOverlayCompletion(PartyMenuApplication *application);
static void DrawMemberPanels_Standard(PartyMenuApplication *application, const MemberPanelTemplate *templates);
static void DrawMemberPanels_UsingEvoItem(PartyMenuApplication *application, const MemberPanelTemplate *templates);
static void DrawMemberPanels_TeachingMove(PartyMenuApplication *application, const MemberPanelTemplate *templates);
static void DrawMemberPanels_EnteringContest(PartyMenuApplication *application, const MemberPanelTemplate *templates);
static void DrawMemberPanels_SelectingOrder(PartyMenuApplication *application, const MemberPanelTemplate *templates);
static void DrawEmptyMemberPanel(PartyMenuApplication *application, u8 slot, s16 x, s16 y);
static u8 PartyMenu_TryHandleDirectionPadInput(PartyMenuApplication *application);
static u8 sub_0207FBE0(PartyMenuApplication *application, u8 *param1, u8 *param2, u8 param3);
static u8 sub_0207FC30(PartyMenuApplication *application, u8 *param1, u8 *param2, const u8 *param3);
static u8 PartyMenu_TryHandleTouchScreenButtons(PartyMenuApplication *application);
static void sub_0207FFC8(PartyMenuApplication *application);
static u8 GetContextMenuEntriesForPartyMon(PartyMenuApplication *application, u8 *buf);
static u8 sub_020801F0(PartyMenuApplication *application, u8 *param1);
static u8 sub_0208022C(PartyMenuApplication *application, u8 *param1);
static u8 sub_0208027C(PartyMenuApplication *application, u8 *param1);
static u8 sub_020802CC(PartyMenuApplication *application, u8 *param1);
static u8 sub_0208031C(PartyMenuApplication *application, u8 *param1);
static u8 sub_020801AC(PartyMenuApplication *application, u8 *param1);
static u8 sub_020801B8(PartyMenuApplication *application, u8 *param1);
u8 PartyMenu_CheckBattleHallEligibility(PartyMenuApplication *application, u8 param1);
u8 PartyMenu_CheckBattleCastleEligibility(PartyMenuApplication *application, u8 param1);
static u8 CheckCanUseHPTransferFieldMove(PartyMenuApplication *application);
static BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplication *application, u8 param1, s8 param2);

extern const ApplicationManagerTemplate gPokemonPartyAppTemplate;

// clang-format off
extern const MemberPanelTemplate sMemberPanelTemplates[2][MAX_PARTY_SIZE];

// NOTE: The second pair of coordinates in these structure-tables are implicitly all 0s.
extern const GridMenuCursorPosition sCursorPosTable_Basic[];

extern const GridMenuCursorPosition sCursorPosTable_MultiBattle[];

extern const GridMenuCursorPosition sCursorPosTable_SelectOrder[];

extern const GridMenuCursorPosition sCursorPosTable_SelectEgg[];
// clang-format on

extern const u16 sFieldMoves[FIELD_MOVE_MAX];

BOOL PartyMenu_Init(ApplicationManager *appMan, int *state);

BOOL PartyMenu_Main(ApplicationManager *appMan, int *state);

int sub_0207E490(PartyMenuApplication *application);

int sub_0207E518(PartyMenuApplication *application)
{
    u8 v0 = PartyMenu_HandleInput(application);

    if (v0 == PARTY_MENU_INPUT_CONFIRM) {
        if ((application->partyMenu->mode == PARTY_MENU_MODE_SELECT_NO_PROMPT) || (application->partyMenu->mode == PARTY_MENU_MODE_FEED_POFFIN)) {
            application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
            return 0x1b;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_MAILBOX) {
            sub_02077248(application);
            return 0x14;
        } else if (application->partyMenu->mode == PARTY_MENU_MODE_NPC_TRADE) {
            return CheckForItemApplication(application);
        } else {
            return PARTY_MENU_STATE_HANDLE_PARTY_MENU_ACTION;
        }
    } else if (v0 == PARTY_MENU_INPUT_4) {
        return HandleGameWindowEvent(application);
    } else if (v0 == PARTY_MENU_INPUT_CANCEL) {
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        return 0x1b;
    } else if (v0 == PARTY_MENU_INPUT_TOUCH_SCREEN) {
        if (application->partyMenu->mode != PARTY_MENU_MODE_BALL_SEAL) {
            application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_SUMMARY;
            return 0x1b;
        } else {
            Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);
            return sub_02075118(application);
        }
    }

    return PARTY_MENU_STATE_DEFAULT;
}

int HandleUseItem(PartyMenuApplication *application)
{
    u8 input = HandleSpecialInput(application);

    if (input == PARTY_MENU_INPUT_CONFIRM || input == PARTY_MENU_INPUT_TOUCH_SCREEN) {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);
        return ApplyItemEffectOnPokemon(application);
    } else if (input == PARTY_MENU_INPUT_CANCEL) {
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        return 0x1b;
    }

    return PARTY_MENU_STATE_USE_ITEM;
}

int sub_0207E5F4(PartyMenuApplication *application)
{
    u8 v0 = HandleSpecialInput(application);

    if ((v0 == PARTY_MENU_INPUT_CONFIRM) || (v0 == PARTY_MENU_INPUT_TOUCH_SCREEN)) {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);
        return ProcessItemApplication(application);
    } else if (v0 == 3) {
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        return 0x1b;
    }

    return PARTY_MENU_STATE_GIVE_ITEM;
}

int HandleContextMenuInput(PartyMenuApplication *application);

int WaitForPrinter(PartyMenuApplication *application);

int WaitABPressBeforeFadeOut(PartyMenuApplication *application);

int DrawYesNoChoice(PartyMenuApplication *application);

int sub_0207E714(PartyMenuApplication *application);

int HandleTeachMove(PartyMenuApplication *application);

BOOL PartyMenu_Exit(ApplicationManager *appMan, int *state);

void sub_0207E898(void *param0);

void SetVRAMBanks(void);

void InitBgMainLayer0(BgConfig *bgConfig);

void InitBgs(BgConfig *bgConfig);

void sub_0207EA24(BgConfig *param0);

void PartyMenu_UpdateFormChangeGraphicsMode(PartyMenuApplication *application, BOOL isTeardown);

G3DPipelineBuffers *InitG3DPipeline(enum HeapID heapID);

void G3DPipelineCallback(void);

void FreeG3DPipeline(G3DPipelineBuffers *pipelineBuffers);

void LoadGraphics(PartyMenuApplication *application, NARC *narc);

PartyMenuApplication *NewPartyMenuApplication(ApplicationManager *appMan);

void CheckCancellableMode(PartyMenuApplication *application);

void SetupRequestedMode(PartyMenuApplication *application);

u8 sub_0207EF04(PartyMenuApplication *application, u8 param1);

u8 PartyMenu_LoadMember(PartyMenuApplication *application, u8 slot);

void CheckContestEligibility(PartyMenuApplication *application, Pokemon *mon, u8 slot);

u32 CountEarnedRibbonsForContestType(Pokemon *mon, u8 contestType);

const u16 *PartyMenu_GetHealthbarTilemap(PartyMenuApplication *application);

void DrawMemberPanel(PartyMenuApplication *application, u8 slot, u8 panelXPos, u8 panelYPos, u8 showHPBar);

void SetupRequestedModePanels(PartyMenuApplication *application);

void DrawMemberPanels_Standard(PartyMenuApplication *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_UsingEvoItem(PartyMenuApplication *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_TeachingMove(PartyMenuApplication *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_EnteringContest(PartyMenuApplication *application, const MemberPanelTemplate *templates);

void DrawMemberPanels_SelectingOrder(PartyMenuApplication *application, const MemberPanelTemplate *templates);

void DrawEmptyMemberPanel(PartyMenuApplication *application, u8 slot, s16 x, s16 y);

void PartyMenu_UpdateSlotPalette(PartyMenuApplication *application, u8 slot);

u8 sub_0207F984(PartyMenuApplication *application, u8 param1);

void SetupMenuCursor(PartyMenuApplication *application);

extern const u8 Unk_020F1BD4[4][6];

u8 PartyMenu_HandleNavigationAndTouchScreen(PartyMenuApplication *application);

u8 PartyMenu_TryHandleDirectionPadInput(PartyMenuApplication *application);

u8 sub_0207FBE0(PartyMenuApplication *application, u8 *param1, u8 *param2, u8 param3);

u8 sub_0207FC30(PartyMenuApplication *application, u8 *param1, u8 *param2, const u8 *param3);

u8 PartyMenu_TryHandleTouchScreenButtons(PartyMenuApplication *application);

void sub_0207FD68(PartyMenuApplication *application, u8 partySlot);

void sub_0207FE1C(PartyMenuApplication *application);

u8 PartyMenu_HandleInput(PartyMenuApplication *application);

void sub_0207FFC8(PartyMenuApplication *application);

u8 GetContextMenuEntriesForPartyMon(PartyMenuApplication *application, u8 *menuEntriesBuffer);

u8 sub_020801AC(PartyMenuApplication *application, u8 *param1);

u8 sub_020801B8(PartyMenuApplication *application, u8 *param1);

u8 sub_020801F0(PartyMenuApplication *application, u8 *param1);

u8 sub_0208022C(PartyMenuApplication *application, u8 *param1);

u8 sub_0208027C(PartyMenuApplication *application, u8 *param1);

u8 sub_020802CC(PartyMenuApplication *application, u8 *param1);

u8 sub_0208031C(PartyMenuApplication *application, u8 *param1);

u8 PartyMenu_CheckEligibility(PartyMenuApplication *application, u8 partySlot);

u8 PartyMenu_CheckBattleHallEligibility(PartyMenuApplication *application, u8 slot);

u8 PartyMenu_CheckBattleCastleEligibility(PartyMenuApplication *application, u8 partySlot);

void InitAnimAndPaletteForSlot(PartyMenuApplication *application, u8 slot, u8 isSelected);

u8 PartyMenu_GetMemberPanelAnim(u8 menuType, u8 slot);

u8 SelectSwitchSlot(PartyMenuApplication *application);

int HandleGameWindowEvent(PartyMenuApplication *application);

u8 CheckDuplicateValues(PartyMenuApplication *application);

u8 CheckUniqueValues(PartyMenuApplication *application);

u8 CheckEqualityInArray(PartyMenuApplication *application);

// clang-format off
extern const u8 sTouchScreenButtonCoords[6][2];
// clang-format on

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

extern const TouchScreenRect TouchScreenPartyBalls[7];

#define TOUCH_BUTTON_TILE_WIDTH  5
#define TOUCH_BUTTON_TILE_HEIGHT 5

void DrawMemberTouchScreenButton(PartyMenuApplication *application, u8 slot, u8 anim);

#undef TOUCH_BUTTON_TILE_HEIGHT
#undef TOUCH_BUTTON_TILE_WIDTH

void CalculateWindowPosition(u8 application, s16 *param1, s16 *param2);

int PartyMenu_GetTouchScreenPartyBallPressed(PartyMenuApplication *application);

u8 HandleWindowInputEvent(PartyMenuApplication *application, int *partyMenuState);

u8 GetFieldMoveIndex(u16 moveID);

enum FieldMoveTransferHPTarget {
    HP_TRANSFER_VALID_TARGET,
    HP_TRANSFER_INVALID_TARGET,
    HP_TRANSFER_EGG_TARGET
};

int PartyMenu_UseHPTransferFieldMove(PartyMenuApplication *application);

u8 CheckCanUseHPTransferFieldMove(PartyMenuApplication *application);

BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplication *application, u8 slot, s8 hpAmount);

u8 HandleSpecialInput(PartyMenuApplication *application);

int ApplyItemEffectOnPokemon(PartyMenuApplication *app);

u8 CheckItemUsageValidity(PartyMenuApplication *application);

int ProcessItemApplication(PartyMenuApplication *application);

int UpdatePokemonWithItem(PartyMenuApplication *application, Pokemon *mon, int *param2);

void SwapPokemonItem(PartyMenuApplication *application, Pokemon *mon, u32 oldItem, u32 newItem);

int PartyMenu_ConfirmItemUpdate(PartyMenuApplication *application);

int ProcessMessageResult(PartyMenuApplication *application);

int HandleOverlayCompletion(PartyMenuApplication *application);

int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplication *application);

int ProcessPokemonItemSwap(PartyMenuApplication *application);

int ResetWindowOnInput(PartyMenuApplication *application);

int UpdatePokemonFormWithItem(PartyMenuApplication *application);

int CheckForItemApplication(PartyMenuApplication *application);

BOOL ShouldShowSubscreen(PartyMenuApplication *application);

u32 sub_02081930(void);

u32 sub_02081934(void);

u32 sub_02081938(void);

u32 sub_0208193C(void);

void PartyMenu_LoadMemberPanelTilemaps(enum HeapID heapID, u16 *lead, u16 *back, u16 *none);

void PartyMenu_SetupFormChangeAnim(PartyMenuApplication *application);

void PartyMenu_TeardownFormChangeAnim(PartyMenuApplication *application);
