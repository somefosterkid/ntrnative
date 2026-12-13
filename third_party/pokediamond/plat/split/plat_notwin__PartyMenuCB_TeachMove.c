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

u8 PartyMenu_TeachMove_Check(PartyMenuApplicationDP *application, Pokemon *mon);
enum PartyMenuState PartyMenuCB_TeachMove(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_TeachMove_Exit(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_TeachMove_HandleInput(PartyMenuApplicationDP *application);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
enum PartyMenuState PartyMenuCB_TeachMove_ForgetMove(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_TeachMove_PromptStopTrying(PartyMenuApplicationDP *application);
void TeachMove(PartyMenuApplicationDP *application, Pokemon *mon, u32 moveSlot);
enum PartyMenuState PartyMenuCB_TeachMove_ForgetMove(PartyMenuApplicationDP *application);

enum PartyMenuState PartyMenuCB_TeachMove(PartyMenuApplicationDP *application)
{
    String *string;
    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    u32 checkResult = PartyMenu_TeachMove_Check(application, mon);

    StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));
    StringTemplate_SetMoveName(application->template, 1, application->partyMenu->learnedMove);

    switch (checkResult) {
    case 0:
    case 1:
    case 2:
    case 3:
        TeachMove(application, mon, checkResult);
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonLearnedMove);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;
        break;

    case TEACH_MOVE_RESULT_ALREADY_LEARNED:
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonAlreadyKnowsMove);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;
        break;

    case TEACH_MOVE_RESULT_MUST_FORGET_FIRST:
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonWantsToLearnMove);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
        application->yesnoCallbacks.onYes = PartyMenuCB_TeachMove_ForgetMove;
        application->yesnoCallbacks.onNo = PartyMenuCB_TeachMove_PromptStopTrying;
        application->stateAfterMessage = PARTY_MENU_STATE_DRAW_YES_NO_CHOICE_DP;
        break;

    case TEACH_MOVE_RESULT_CANNOT_LEARN:
        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonAndMoveAreNotCompatible);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;
        break;
    }

    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}

enum PartyMenuState PartyMenuCB_TeachMove_Exit(PartyMenuApplicationDP *application)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(mon));

    if (application->partyMenu->selectedMoveSlot == LEARNED_MOVES_MAX) {
        StringTemplate_SetMoveName(application->template, 1, application->partyMenu->learnedMove);
        return PartyMenuCB_TeachMove_PromptStopTrying(application);
    }

    StringTemplate_SetMoveName(application->template, 1, Pokemon_GetValue(mon, MON_DATA_MOVE1 + application->partyMenu->selectedMoveSlot, NULL));

    String *string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonForgotMove);
    StringTemplate_Format(application->template, application->tmpString, string);
    String_Free(string);
    PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);

    application->stateAfterMessage = PARTY_MENU_STATE_TEACH_MOVE_HANDLE_INPUT_DP;
    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}

enum PartyMenuState PartyMenuCB_TeachMove_HandleInput(PartyMenuApplicationDP *application)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
        TeachMove(application, mon, application->partyMenu->selectedMoveSlot);

        String *string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_MonLearnedMove);
        StringTemplate_SetMoveName(application->template, 1, application->partyMenu->learnedMove);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);
        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, FALSE);

        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;

        return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
    }

    return PARTY_MENU_STATE_TEACH_MOVE_HANDLE_INPUT_DP;
}

enum PartyMenuState PartyMenuCB_TeachMove_ForgetMove(PartyMenuApplicationDP *application)
{
    String *string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_WhichMoveShouldBeForgotten);

    StringTemplate_Format(application->template, application->tmpString, string);
    String_Free(string);
    PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, FALSE);

    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_OVERWRITE_MOVE_TM_HM;
    application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;

    return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}
