#include "applications/party_menu/context_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "generated/items.h"

#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/form_change.h"
#include "applications/party_menu/main.h"
#include "applications/party_menu/sprites.h"
#include "applications/party_menu/windows.h"
#include "field/field_system.h"

#include "bag.h"
#include "bg_window.h"
#include "field_move_tasks.h"
#include "font.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/party_menu.h"

void PartyMenu_SelectSwitch(PartyMenuApplication *application, int *partyMenuState);
static void PartyMenu_SelectSummary(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectFieldMove(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectCut(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectRockSmash(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectStrength(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectSurf(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectDefog(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectRockClimb(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectFly(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectWaterfall(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectFlash(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectTeleport(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectDig(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectSweetScent(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectChatter(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectMilkDrink(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectSoftboiled(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SetBallCapsuleAction(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectItem(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectItemGive(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectItemTake(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectMail(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectMailRead(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectMailTake(PartyMenuApplication *application, int *partyMenuState);
static void PartyMenu_CleanupContextMenu(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectChooseWithLimit(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_PrintAllEligibilities(PartyMenuApplication *application, int *partyMenuState);
static void PartyMenu_CleanupContextMenu2(PartyMenuApplication *application, int *partyMenuState);
void PartyMenu_SelectBallSeal(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenuCB_TakeMail_Transfer(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TakeMail_PromptRemoval(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TakeMail_Remove(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TakeMail_Cancel(PartyMenuApplication *application);
enum PartyMenuState PartyMenu_StartFieldMoveHPTransfer(PartyMenuApplication *application);

void UpdateBGScroll(PartyMenuApplication *application, u8 slot);
void UpdateSpriteScroll(PartyMenuApplication *application, u8 slot, u8 side);
void UpdateSlotHealthbar(PartyMenuApplication *application, u8 slot);
void SwapSwitchedSlots(PartyMenuApplication *application);

union PartyMenuActionFunc {
    PartyMenuAction func;
    u32 raw;
};

enum {
    ACTION_SWITCH = 0,
    ACTION_SUMMARY,
    ACTION_ITEM,
    ACTION_ITEM_GIVE,
    ACTION_ITEM_TAKE,
    ACTION_MAIL,
    ACTION_MAIL_READ,
    ACTION_MAIL_TAKE,
    ACTION_BALL_SEAL,
    ACTION_CANCEL,
    ACTION_CANCEL_2,
    ACTION_CHOOSE,
    ACTION_ELIGIBILITY,
    ACTION_CLEANUP,
    ACTION_SET_CAPSULE,
    ACTION_CLEANUP_2,
    ACTION_CUT,
    ACTION_FLY,
    ACTION_SURF,
    ACTION_STRENGTH,
    ACTION_DEFOG,
    ACTION_ROCK_SMASH,
    ACTION_WATERFALL,
    ACTION_ROCK_CLIMB,
    ACTION_FLASH,
    ACTION_TELEPORT,
    ACTION_DIG,
    ACTION_SWEET_SCENT,
    ACTION_CHATTER,
    ACTION_MILK_DRINK,
    ACTION_SOFTBOILED,
    ACTION_CANCEL_3,

    ACTION_MAX,
};

// clang-format off
extern const union PartyMenuActionFunc sPartyMenuActions[ACTION_MAX];
// clang-format on

u32 PartyMenu_GetAction(u8 action);

void PartyMenu_ClearContextWindow(PartyMenuApplication *application);

void PartyMenu_SelectItem(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectItemGive(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectItemTake(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenu_WaitForPrinter(PartyMenuApplication *application);

enum PartyMenuState PartyMenu_WaitForPrinterThenFormChange(PartyMenuApplication *application);

enum PartyMenuState PartyMenu_ChangeForm(PartyMenuApplication *application);

void PartyMenu_SelectMail(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectMailRead(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectMailTake(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenuCB_TakeMail_Transfer(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TakeMail_PromptRemoval(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TakeMail_Remove(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TakeMail_Cancel(PartyMenuApplication *application);

enum PartyMenuState PartyMenu_WaitABPress2(PartyMenuApplication *application);

void PartyMenu_SelectBallSeal(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenuCB_DetachBallSeal_Clear(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_DetachBallSeal_Cancel(PartyMenuApplication *application);

void PartyMenu_SelectSwitch(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_ResetCursor(PartyMenuApplication *application);

#define MEMBER_PANEL_WIDTH  16
#define MEMBER_PANEL_HEIGHT 6

enum {
    SWITCHSTATE_SCROLL_OUT_SOUND = 0,
    SWITCHSTATE_SCROLL_OUT,
    SWITCHSTATE_SCROLL_IN_SOUND,
    SWITCHSTATE_SCROLL_IN,
    SWITCHSTATE_CLEANUP,
};

void PartyMenu_PrepareSwitch(PartyMenuApplication *application);

BOOL PartyMenu_DoSwitch(PartyMenuApplication *application);

void UpdateBGScroll(PartyMenuApplication *application, u8 slot);

void UpdateSpriteScroll(PartyMenuApplication *application, u8 slot, u8 side);

void SwapSwitchedSlots(PartyMenuApplication *application);

void UpdateSlotHealthbar(PartyMenuApplication *application, u8 slot);

void PartyMenu_SelectChooseWithLimit(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenu_WaitABPressChooseMons(PartyMenuApplication *application);

void PartyMenu_PrintAllEligibilities(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_CleanupContextMenu(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_CleanupContextMenu2(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectSummary(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SetBallCapsuleAction(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenu_SetBallCapsule(PartyMenuApplication *application);

void PartyMenu_SelectFieldMove(PartyMenuApplication *windowLayout, int *partyMenuState);

void PartyMenu_SelectCut(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_CUT;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectRockSmash(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_ROCK_SMASH;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectStrength(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_STRENGTH;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectSurf(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_SURF;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectDefog(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DEFOG;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectRockClimb(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_ROCK_CLIMB;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectFly(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_FLY;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectWaterfall(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_WATERFALL;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectFlash(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_FLASH;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectTeleport(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_TELEPORT;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectDig(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DIG;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectSweetScent(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_SWEET_SCENT;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectChatter(PartyMenuApplication *application, int *partyMenuState)
{
    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_CHATTER;
    PartyMenu_SelectFieldMove(application, partyMenuState);
}

void PartyMenu_SelectMilkDrink(PartyMenuApplication *application, int *partyMenuState);

void PartyMenu_SelectSoftboiled(PartyMenuApplication *application, int *partyMenuState);

enum PartyMenuState PartyMenu_StartFieldMoveHPTransfer(PartyMenuApplication *application);

enum PartyMenuState PartyMenu_WaitABPress(PartyMenuApplication *application);
