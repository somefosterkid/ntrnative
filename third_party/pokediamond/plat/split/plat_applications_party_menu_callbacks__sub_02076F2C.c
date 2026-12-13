#include "applications/party_menu/callbacks.h"

#include <nitro.h>

#include "constants/heap.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/moves.h"
#include "generated/pokemon_data_params.h"
#include "generated/pokemon_stats.h"

#include "struct_defs/pokemon.h"
#include "struct_defs/species.h"

#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/party_menu/sprites.h"
#include "applications/party_menu/windows.h"
#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"

#include "bag.h"
#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "item.h"
#include "item_use_pokemon.h"
#include "map_header.h"
#include "menu.h"
#include "message.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "species.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/party_menu.h"

enum PartyMenuState PartyMenuCB_LevelUp(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_UpdateHPBar(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_UseItem_Basic(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_UseItem_SubtractEVs(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_UseItem_RareCandy(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TeachMove_ForgetMove(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TeachMove_PromptStopTrying(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TeachMove_StopTrying(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_TeachMove_WantsToLearn(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_LevelMove_ForgetMove(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_LevelMove_PromptStopTrying(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_LevelMove_StopTrying(PartyMenuApplication *application);
enum PartyMenuState PartyMenuCB_LevelMove_WantsToLearn(PartyMenuApplication *application);

void TeachMove(PartyMenuApplication *application, Pokemon *mon, u32 moveSlot);
u16 GetCurrentMapLabel(PartyMenuApplication *application);

enum {
    ITEMEFFECT_NONE = 0,
    ITEMEFFECT_SACRED_ASH,
    ITEMEFFECT_RARE_CANDY,
    ITEMEFFECT_CURE_SLEEP,
    ITEMEFFECT_CURE_POISON,
    ITEMEFFECT_CURE_BURN,
    ITEMEFFECT_CURE_FREEZE,
    ITEMEFFECT_CURE_PARALYSIS,
    ITEMEFFECT_CURE_CONFUSION,
    ITEMEFFECT_CURE_ALL_STATUS,
    ITEMEFFECT_CURE_INFATUATION,
    ITEMEFFECT_RESTORE_HP,
    ITEMEFFECT_ADD_HP_EVS,
    ITEMEFFECT_ADD_ATK_EVS,
    ITEMEFFECT_ADD_DEF_EVS,
    ITEMEFFECT_ADD_SPEED_EVS,
    ITEMEFFECT_ADD_SPATK_EVS,
    ITEMEFFECT_ADD_SPDEF_EVS,
    ITEMEFFECT_SUB_HP_EVS,
    ITEMEFFECT_SUB_ATK_EVS,
    ITEMEFFECT_SUB_DEF_EVS,
    ITEMEFFECT_SUB_SPEED_EVS,
    ITEMEFFECT_SUB_SPATK_EVS,
    ITEMEFFECT_SUB_SPDEF_EVS,
    ITEMEFFECT_EVOLVE,
    ITEMEFFECT_INCREASE_PP,
    ITEMEFFECT_MAXIMIZE_PP,
    ITEMEFFECT_RESTORE_PP,

    ITEMEFFECT_INVALID,
};

enum {
    STATUSSHIFT_SLEEP = 0,
    STATUSSHIFT_POISON,
    STATUSSHIFT_BURN,
    STATUSSHIFT_FREEZE,
    STATUSSHIFT_PARALYSIS,
    STATUSSHIFT_CONFUSION,
};

#define STATUSMASK_SLEEP     (1 << STATUSSHIFT_SLEEP)
#define STATUSMASK_POISON    (1 << STATUSSHIFT_POISON)
#define STATUSMASK_BURN      (1 << STATUSSHIFT_BURN)
#define STATUSMASK_FREEZE    (1 << STATUSSHIFT_FREEZE)
#define STATUSMASK_PARALYSIS (1 << STATUSSHIFT_PARALYSIS)
#define STATUSMASK_CONFUSION (1 << STATUSSHIFT_CONFUSION)
#define STATUSMASK_ALL       (STATUSMASK_SLEEP | STATUSMASK_POISON | STATUSMASK_BURN | STATUSMASK_FREEZE | STATUSMASK_PARALYSIS | STATUSMASK_CONFUSION)

u8 NormalizeItemEffect(u16 itemID);

void BufferUsedItemMessage(PartyMenuApplication *application, u16 itemID, u32 offset);

void PartyMenu_SetItemUseCallback(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_PrintThenWaitABPress(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_UseItem_Basic(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_UseItem_SubtractEVs(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_UpdateHPBar(PartyMenuApplication *application);

BOOL CheckItemSacredAsh(u16 itemID);

u8 FindNextFaintedMember(PartyMenuApplication *application, u8 startIndex);

enum {
    SACREDASH_STATE_START = 0,
    SACREDASH_STATE_CURE_STATUS,
    SACREDASH_STATE_RESTORE_HP,
    SACREDASH_STATE_CHECK_LOOP,
};

enum PartyMenuState PartyMenuCB_HandleSacredAsh(PartyMenuApplication *application);

enum {
    LEVELUP_STATE_START = 0,
    LEVELUP_STATE_DRAW_STAT_CHANGES,
    LEVELUP_STATE_DRAW_STAT_VALUES,
    LEVELUP_STATE_CHECK_LEARNSET,
    LEVELUP_STATE_PRINT_AND_LOOPBACK,
    LEVELUP_STATE_LEARNED_MOVE,
    LEVELUP_STATE_CHECK_EVOLUTION,
};

enum PartyMenuState PartyMenuCB_UseItem_RareCandy(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelUp(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelMove_Exit(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelMove_ForgetMove(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelMove_PromptStopTrying(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelMove_StopTrying(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_LevelMove_WantsToLearn(PartyMenuApplication *application);

u8 PartyMenu_TeachMove_Check(PartyMenuApplication *application, Pokemon *mon);

enum PartyMenuState PartyMenuCB_TeachMove(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_Exit(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_HandleInput(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_ForgetMove(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_PromptStopTrying(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_StopTrying(PartyMenuApplication *application);

enum PartyMenuState PartyMenuCB_TeachMove_WantsToLearn(PartyMenuApplication *application);

void TeachMove(PartyMenuApplication *application, Pokemon *mon, u32 moveSlot)
{
    u32 tempVar = application->partyMenu->learnedMove;
    Pokemon_SetValue(mon, MON_DATA_MOVE1 + moveSlot, &tempVar);

    tempVar = 0;
    Pokemon_SetValue(mon, MON_DATA_MOVE1_PP_UPS + moveSlot, &tempVar);

    tempVar = MoveTable_CalcMaxPP(application->partyMenu->learnedMove, 0);
    Pokemon_SetValue(mon, MON_DATA_MOVE1_PP + moveSlot, &tempVar);

    if (application->partyMenu->usedItemID != ITEM_NONE) {
        if (Item_IsHMMove(application->partyMenu->learnedMove) == FALSE) {
            Bag_TryRemoveItem(application->partyMenu->bag, application->partyMenu->usedItemID, 1, HEAP_ID_PARTY_MENU);
        }

        Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_LEARN_TMHM, (u16)GetCurrentMapLabel(application));
    }
}

u8 BufferLearnedMoveInSlot(PartyMenuApplication *application, u8 moveSlot);

void PartyMenu_MoveSelection_Display(PartyMenuApplication *application, u8 restore);

int PartyMenu_MoveSelection_HandleInput(PartyMenuApplication *application);

void PartyMenu_GiveMail(PartyMenuApplication *application);

u16 GetCurrentMapLabel(PartyMenuApplication *application);
