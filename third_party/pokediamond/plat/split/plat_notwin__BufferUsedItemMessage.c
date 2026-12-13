/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"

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

#define STATUSMASK_SLEEP     (1 << STATUSSHIFT_SLEEP)
#define STATUSMASK_POISON    (1 << STATUSSHIFT_POISON)
#define STATUSMASK_BURN      (1 << STATUSSHIFT_BURN)
#define STATUSMASK_FREEZE    (1 << STATUSSHIFT_FREEZE)
#define STATUSMASK_PARALYSIS (1 << STATUSSHIFT_PARALYSIS)
#define STATUSMASK_CONFUSION (1 << STATUSSHIFT_CONFUSION)
#define STATUSMASK_ALL       (STATUSMASK_SLEEP | STATUSMASK_POISON | STATUSMASK_BURN | STATUSMASK_FREEZE | STATUSMASK_PARALYSIS | STATUSMASK_CONFUSION)
#define CHECK_AFFECTS_EVS(stat)                                  \
    do {                                                         \
        itemParam = Item_Get(itemData, ITEM_PARAM_##stat##_EVS); \
        if (itemParam > 0) {                                     \
            Heap_Free(itemData);                                 \
            return ITEMEFFECT_ADD_##stat##_EVS;                  \
        }                                                        \
        if (itemParam < 0) {                                     \
            Heap_Free(itemData);                                 \
            return ITEMEFFECT_SUB_##stat##_EVS;                  \
        }                                                        \
    } while (0)
#define FORMAT_STRING(id, callback)                                                   \
    do {                                                                              \
        string = MessageLoader_GetNewString(application->messageLoader, id);          \
        (void)callback;                                                               \
        StringTemplate_Format(application->template, application->tmpString, string); \
        String_Free(string);                                                          \
    } while (0)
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
enum {
    SACREDASH_STATE_START = 0,
    SACREDASH_STATE_CURE_STATUS,
    SACREDASH_STATE_RESTORE_HP,
    SACREDASH_STATE_CHECK_LOOP,
};
enum {
    LEVELUP_STATE_START = 0,
    LEVELUP_STATE_DRAW_STAT_CHANGES,
    LEVELUP_STATE_DRAW_STAT_VALUES,
    LEVELUP_STATE_CHECK_LEARNSET,
    LEVELUP_STATE_PRINT_AND_LOOPBACK,
    LEVELUP_STATE_LEARNED_MOVE,
    LEVELUP_STATE_CHECK_EVOLUTION,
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

void PartyMenu_SetItemUseCallback(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UseItem_Basic(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UseItem_SubtractEVs(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UseItem_RestoreHP(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_UseItem_RareCandy(PartyMenuApplicationDP *application);
void BufferUsedItemMessage(PartyMenuApplicationDP *application, u16 itemID, u32 offset);

void BufferUsedItemMessage(PartyMenuApplicationDP *application, u16 itemID, u32 offset)
{
#define FORMAT_STRING(id, callback)                                                   \
    do {                                                                              \
        string = MessageLoader_GetNewString(application->messageLoader, id);          \
        (void)callback;                                                               \
        StringTemplate_Format(application->template, application->tmpString, string); \
        String_Free(string);                                                          \
    } while (0)

    String *string;
    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));

    switch (NormalizeItemEffect(itemID)) {
    case ITEMEFFECT_CURE_POISON:
        FORMAT_STRING(PartyMenu_Text_MonWasCuredOfPoison, NULL);
        break;

    case ITEMEFFECT_CURE_SLEEP:
        FORMAT_STRING(PartyMenu_Text_MonWokeUp, NULL);
        break;

    case ITEMEFFECT_CURE_BURN:
        FORMAT_STRING(PartyMenu_Text_MonsBurnWasHealed, NULL);
        break;

    case ITEMEFFECT_CURE_FREEZE:
        FORMAT_STRING(PartyMenu_Text_MonWasThawedOut, NULL);
        break;

    case ITEMEFFECT_CURE_PARALYSIS:
        FORMAT_STRING(PartyMenu_Text_MonWasCuredOfParalysis, NULL);
        break;

    case ITEMEFFECT_CURE_CONFUSION:
        FORMAT_STRING(PartyMenu_Text_MonSnappedOutOfConfusion, NULL);
        break;

    case ITEMEFFECT_CURE_INFATUATION:
        FORMAT_STRING(PartyMenu_Text_MonGotOverInfatuation, NULL);
        break;

    case ITEMEFFECT_CURE_ALL_STATUS:
        FORMAT_STRING(PartyMenu_Text_MonBecameHealthy, NULL);
        break;

    case ITEMEFFECT_ADD_HP_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_HP));
        break;

    case ITEMEFFECT_ADD_ATK_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_ATTACK));
        break;

    case ITEMEFFECT_ADD_DEF_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_DEFENSE));
        break;

    case ITEMEFFECT_ADD_SPEED_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPEED));
        break;

    case ITEMEFFECT_ADD_SPATK_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPECIAL_ATTACK));
        break;

    case ITEMEFFECT_ADD_SPDEF_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBaseStatRose, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPECIAL_DEFENSE));
        break;

    case ITEMEFFECT_SUB_HP_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_HP));
        break;

    case ITEMEFFECT_SUB_ATK_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_ATTACK));
        break;

    case ITEMEFFECT_SUB_DEF_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_DEFENSE));
        break;

    case ITEMEFFECT_SUB_SPEED_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPEED));
        break;

    case ITEMEFFECT_SUB_SPATK_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPECIAL_ATTACK));
        break;

    case ITEMEFFECT_SUB_SPDEF_EVS:
        FORMAT_STRING(PartyMenu_Text_MonBecameMoreFriendly + offset, StringTemplate_SetPokemonStatName(application->template, 1, STAT_SPECIAL_DEFENSE));
        break;

    case ITEMEFFECT_INCREASE_PP:
    case ITEMEFFECT_MAXIMIZE_PP:
        FORMAT_STRING(PartyMenu_Text_MovesPPIncreased, StringTemplate_SetMoveName(application->template, 0, offset));
        break;

    case ITEMEFFECT_RESTORE_PP:
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_PPWasRestored, application->tmpString);
        break;

    default:
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_ItWontHaveAnyEffect, application->tmpString);
        break;
    }
}

void PartyMenu_SetItemUseCallback(PartyMenuApplicationDP *application)
{
    switch (NormalizeItemEffect(application->partyMenu->usedItemID)) {
    case ITEMEFFECT_NONE:
    case ITEMEFFECT_INVALID:
    case ITEMEFFECT_SACRED_ASH:
    case ITEMEFFECT_EVOLVE:
        break;

    case ITEMEFFECT_RARE_CANDY:
        application->callback = PartyMenuCB_UseItem_RareCandy;
        break;

    case ITEMEFFECT_CURE_SLEEP:
    case ITEMEFFECT_CURE_POISON:
    case ITEMEFFECT_CURE_BURN:
    case ITEMEFFECT_CURE_FREEZE:
    case ITEMEFFECT_CURE_PARALYSIS:
    case ITEMEFFECT_CURE_CONFUSION:
    case ITEMEFFECT_CURE_ALL_STATUS:
    case ITEMEFFECT_CURE_INFATUATION:
    case ITEMEFFECT_ADD_HP_EVS:
    case ITEMEFFECT_ADD_ATK_EVS:
    case ITEMEFFECT_ADD_DEF_EVS:
    case ITEMEFFECT_ADD_SPEED_EVS:
    case ITEMEFFECT_ADD_SPATK_EVS:
    case ITEMEFFECT_ADD_SPDEF_EVS:
    case ITEMEFFECT_INCREASE_PP:
    case ITEMEFFECT_MAXIMIZE_PP:
    case ITEMEFFECT_RESTORE_PP:
        application->callback = PartyMenuCB_UseItem_Basic;
        break;

    case ITEMEFFECT_SUB_HP_EVS:
    case ITEMEFFECT_SUB_ATK_EVS:
    case ITEMEFFECT_SUB_DEF_EVS:
    case ITEMEFFECT_SUB_SPEED_EVS:
    case ITEMEFFECT_SUB_SPATK_EVS:
    case ITEMEFFECT_SUB_SPDEF_EVS:
        application->callback = PartyMenuCB_UseItem_SubtractEVs;
        break;

    case ITEMEFFECT_RESTORE_HP:
        application->callback = PartyMenuCB_UseItem_RestoreHP;
        break;
    }
}
