/* BattleScript_GetExpTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (w15a: h1g landed body), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/PokemonStats.h"

#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "constants/dp_mon_data.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "flags.h"
#include "generated/battle_message_tags.h"
#include "generated/battle_sub_animations.h"
#include "generated/item_hold_effects.h"
#include "generated/pokemon_data_params.h"
#include "generated/pokemon_stats.h"
#include "global/pm_version.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "nitro/fs/archive.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/pad/common/pad.h"
#include "nitro/rtc/common/type.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/species.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"

void BattleScript_CalcEffortValues(Party *party, int slot, int species);
void BattleScript_FreePartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data);
void BattleScript_LoadPartyLevelUpIcon(BattleSystem *battleSys, BattleScriptTaskData *data, Pokemon *mon);

#include "res/text/bank/battle_strings.h"

enum GetExpTaskState {
    SEQ_GET_EXP_START = 0,
    SEQ_GET_EXP_WAIT_MESSAGE_PRINT,
    SEQ_GET_EXP_WAIT_MESSAGE_DELAY,
    SEQ_GET_EXP_GAUGE,
    SEQ_GET_EXP_WAIT_GAUGE,

    SEQ_GET_EXP_CHECK_LEVEL_UP,
    SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT,
    SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT,

    SEQ_GET_EXP_LEVEL_UP_SUMMARY_LOAD_ICON,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_INIT,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF_WAIT,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE,
    SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE_WAIT,
    SEQ_GET_EXP_LEVEL_UP_CLEAR,

    SEQ_GET_EXP_CHECK_LEARN_MOVE,
    SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT,
    SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT_WAIT,
    SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT,
    SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT_WAIT,
    SEQ_GET_EXP_MAKE_IT_FORGET_PROMPT,
    SEQ_GET_EXP_MAKE_IT_FORGET_ANSWER,
    SEQ_GET_EXP_MAKE_IT_FORGET_WAIT,
    SEQ_GET_EXP_MAKE_IT_FORGET_INPUT_TAKEN,
    SEQ_GET_EXP_ONE_TWO_POOF,
    SEQ_GET_EXP_ONE_TWO_POOF_WAIT,
    SEQ_GET_EXP_FORGOT_HOW_TO_USE,
    SEQ_GET_EXP_FORGOT_HOW_TO_USE_WAIT,
    SEQ_GET_EXP_AND_DOTDOTDOT,
    SEQ_GET_EXP_AND_DOTDOTDOT_WAIT,
    SEQ_GET_EXP_LEARNED_MOVE,
    SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED,
    SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED_WAIT,
    SEQ_GET_EXP_GIVE_UP_LEARNING_PROMPT,
    SEQ_GET_EXP_GIVE_UP_LEARNING_ANSWER,
    SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT,
    SEQ_GET_EXP_LEARNED_MOVE_WAIT,

    SEQ_GET_EXP_CHECK_DONE,
    SEQ_GET_EXP_DONE,
};

enum GetExpTaskDataIndex {
    GET_EXP_MSG_INDEX = 0,
    GET_EXP_MSG_DELAY,
    GET_EXP_LEARNSET_INDEX,
    GET_EXP_NEW_EXP,
    GET_EXP_MOVE,
    GET_EXP_MOVE_SLOT,
    GET_EXP_PARTY_SLOT
};

#define DP_MON_DATA_LEVEL    160
#define DP_MON_DATA_HP       162
#define DP_MON_DATA_MAX_HP   163
#define DP_MON_DATA_ATK      164
#define DP_MON_DATA_DEF      165
#define DP_MON_DATA_SPEED    166
#define DP_MON_DATA_SP_ATK   167
#define DP_MON_DATA_SP_DEF   168

void BattleScript_GetExpTask(SysTask *task, void *inData)
{
    // must declare C89-style to match
    int i;
    int slot;
    BattleScriptTaskData *data = inData;
    Pokemon *mon;
    BattleMessage msg;
    int battler;
    int expBattler;
    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(data->battleSys);
    u32 battleType = BattleSystem_GetBattleType(data->battleSys);
    int item;
    int itemEffect;

    battler = data->battleCtx->faintedMon >> 1 & 1; // init to the side with the fainted mon
    expBattler = 0;

    // Figure out which mon we're working on
    for (slot = data->tmpData[GET_EXP_PARTY_SLOT]; slot < BattleSystem_GetPartyCount(data->battleSys, expBattler); slot++) {
        mon = BattleSystem_GetPartyPokemon(data->battleSys, expBattler, slot);
        item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        itemEffect = Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE);

        if (itemEffect == HOLD_EFFECT_EXP_SHARE || (data->battleCtx->sideGetExpMask[battler] & FlagIndex(slot))) {
            break;
        }
    }

    if (slot == BattleSystem_GetPartyCount(data->battleSys, expBattler)) {
        data->seqNum = SEQ_GET_EXP_DONE;
    } else if ((battleType & BATTLE_TYPE_DOUBLES)
        && (battleType & BATTLE_TYPE_AI) == FALSE
        && data->battleCtx->selectedPartySlot[2] == slot) {
        expBattler = 2;
    }

    switch (data->seqNum) {
    case SEQ_GET_EXP_START:
        item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        itemEffect = Item_LoadParam(item, ITEM_PARAM_HOLD_EFFECT, HEAP_ID_BATTLE);

        // Declare victory if all wild mons have been defeated
        if ((battleType & BATTLE_TYPE_TRAINER) == FALSE
            && data->battleCtx->battleMons[BATTLER_ENEMY_1].curHP + data->battleCtx->battleMons[BATTLER_ENEMY_2].curHP == 0
            && Pokemon_GetValue(mon, DP_MON_DATA_HP, NULL)
            && data->battleCtx->expJinglePlayed == FALSE) {
            Sound_PlayBGM(VICTORY_WILD_POKEMON_sseq);
            data->battleCtx->expJinglePlayed = TRUE;
            BattleSystem_SetRedHPSoundFlag(data->battleSys, 2); // turn off
        }

        u32 totalExp = 0;
        msg.id = BattleStrings_Text_PokemonGainedExpPoints; // "{0} gained {1} Exp. Points!"

        if (Pokemon_GetValue(mon, DP_MON_DATA_HP, NULL) && Pokemon_GetValue(mon, DP_MON_DATA_LEVEL, NULL) != MAX_POKEMON_LEVEL) {
            if (data->battleCtx->sideGetExpMask[battler] & FlagIndex(slot)) {
                totalExp = data->battleCtx->gainedExp;
            }

            if (itemEffect == HOLD_EFFECT_EXP_SHARE) {
                totalExp += data->battleCtx->sharedExp;
            }

            if (itemEffect == HOLD_EFFECT_EXP_UP) {
                totalExp = totalExp * 150 / 100;
            }

            if (battleType & BATTLE_TYPE_TRAINER) {
                totalExp = totalExp * 150 / 100;
            }

            if (BattleSystem_PokemonIsOT(data->battleSys, mon) == FALSE) {
                if (Pokemon_GetValue(mon, MON_DATA_LANGUAGE, NULL) != gGameLanguage) {
                    totalExp = totalExp * 170 / 100;
                } else {
                    totalExp = totalExp * 150 / 100;
                }

                msg.id = BattleStrings_Text_PokemonGainedABoostedExpPoints; // "{0} gained a boosted {1} Exp. Points!"
            }

            u32 newExp = Pokemon_GetValue(mon, MON_DATA_EXPERIENCE, NULL);
            data->tmpData[GET_EXP_NEW_EXP] = newExp - Pokemon_GetCurrentLevelBaseExp(mon);
            newExp += totalExp;

            if (slot == data->battleCtx->selectedPartySlot[expBattler]) {
                data->battleCtx->battleMons[expBattler].exp = newExp;
            }

            Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &newExp);
            BattleScript_CalcEffortValues(BattleSystem_GetParty(data->battleSys, expBattler),
                slot,
                data->battleCtx->battleMons[data->battleCtx->faintedMon].species);
        }

        if (totalExp) {
            msg.tags = TAG_NICKNAME_NUM;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = totalExp;
            data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->tmpData[GET_EXP_MSG_DELAY] = 20;
            data->seqNum++;
        } else {
            data->seqNum = SEQ_GET_EXP_CHECK_DONE;
        }

        break;

    case SEQ_GET_EXP_WAIT_MESSAGE_PRINT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_WAIT_MESSAGE_DELAY:
        if (--data->tmpData[GET_EXP_MSG_DELAY] == 0) {
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_GAUGE:
        // Only animate the gauge for an active battler
        if (slot == data->battleCtx->selectedPartySlot[expBattler]) {
            BattleController_EmitUpdateExpGauge(data->battleSys, data->battleCtx, expBattler, data->tmpData[GET_EXP_NEW_EXP]);
            data->tmpData[GET_EXP_NEW_EXP] = 0;
            data->seqNum++;
        } else {
            data->seqNum = SEQ_GET_EXP_CHECK_LEVEL_UP;
        }
        break;

    case SEQ_GET_EXP_WAIT_GAUGE:
        if (BattleIO_QueueIsEmpty(data->battleCtx)) {
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_CHECK_LEVEL_UP:
        if (Pokemon_ShouldLevelUp(mon)) {
            // Only play the special level-up animation for an active battler
            if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                BattleController_EmitPlayStatusEffect(data->battleSys, data->battleCtx, expBattler, BATTLE_ANIMATION_LEVEL_UP);
                BattleController_EmitPlayLevelUpAnimation(data->battleSys, expBattler);
            }

            data->seqNum = SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT;
        } else {
            data->seqNum = SEQ_GET_EXP_CHECK_DONE;
        }
        break;

    case SEQ_GET_EXP_WAIT_LEVEL_UP_EFFECT:
        if (BattleIO_QueueIsEmpty(data->battleCtx)) {
            int statParams[STAT_MAX] = {
                DP_MON_DATA_MAX_HP,
                DP_MON_DATA_ATK,
                DP_MON_DATA_DEF,
                DP_MON_DATA_SP_ATK,
                DP_MON_DATA_SP_DEF,
                DP_MON_DATA_SPEED
            };
            int level = Pokemon_GetValue(mon, DP_MON_DATA_LEVEL, NULL);

            // Cache the stats from the previous level for later
            data->battleCtx->tmpData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(PokemonStats));
            PokemonStats *oldStats = data->battleCtx->tmpData;
            for (i = 0; i < STAT_MAX; i++) {
                oldStats->stat[i] = Pokemon_GetValue(mon, statParams[i], NULL);
            }

            Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_LEVEL_UP, BattleSystem_GetMapHeader(data->battleSys));
            Pokemon_CalcStats(mon);

            if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                BattleSystem_ReloadPokemon(data->battleSys,
                    data->battleCtx,
                    expBattler,
                    data->battleCtx->selectedPartySlot[expBattler]);
            }

            data->battleCtx->levelUpMons |= FlagIndex(slot);
            BattleController_EmitRefreshHPGauge(data->battleSys, data->battleCtx, expBattler);

            msg.id = BattleStrings_Text_PokemonGrewToLevel; // "{0} grew to Lv. {1}!"
            msg.tags = TAG_NICKNAME_NUM;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = level;
            data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum = SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT;
        }
        break;

    case SEQ_GET_EXP_WAIT_LEVEL_UP_MESSAGE_PRINT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == 0) {
            data->seqNum = SEQ_GET_EXP_LEVEL_UP_SUMMARY_LOAD_ICON;
            data->tmpData[GET_EXP_LEARNSET_INDEX] = 0;
        }
        break;

    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_LOAD_ICON:
        // Load the Pokemon's Party icon if they are not the active battler
        if (data->battleCtx->selectedPartySlot[expBattler] != slot) {
            BattleScript_LoadPartyLevelUpIcon(data->battleSys, data, mon);
        }

        data->seqNum = SEQ_GET_EXP_LEVEL_UP_SUMMARY_INIT;
        break;

    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_INIT:
        BgConfig *bgl = BattleSystem_GetBgConfig(data->battleSys);
        Window *window = BattleSystem_GetWindow(data->battleSys, 1);
        PaletteData *paletteSys = BattleSystem_GetPaletteData(data->battleSys);

        G2_SetBG0Priority(1 + 1); // this is the background + 1; could do with a constant
        Bg_SetPriority(BG_LAYER_MAIN_1, 1);
        Bg_SetPriority(BG_LAYER_MAIN_2, 0);

        BattleSystem_SetHealthboxPriority(data->battleSys, 0 + 2); // gauge's default is 0

        LoadStandardWindowTiles(bgl, 2, 1, 0, HEAP_ID_BATTLE);
        PaletteData_LoadBufferFromFileStart(paletteSys, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetStandardWindowPaletteNARCMember(), HEAP_ID_BATTLE, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(8));
        Window_Add(bgl, window, 2, 17, 7, 14, 12, 11, 9 + 1);
        Window_FillTilemap(window, 0xFF);
        Window_DrawStandardFrame(window, 0, 1, 8);

        data->seqNum = SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF;
        break;

    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF: {
        int statTags[STAT_MAX] = { 8, 1, 2, 4, 5, 3 };
        int statParams[STAT_MAX] = {
            DP_MON_DATA_MAX_HP,
            DP_MON_DATA_ATK,
            DP_MON_DATA_DEF,
            DP_MON_DATA_SP_ATK,
            DP_MON_DATA_SP_DEF,
            DP_MON_DATA_SPEED
        };
        Window *window = BattleSystem_GetWindow(data->battleSys, 1);
        PokemonStats *oldStats = data->battleCtx->tmpData;

        for (i = 0; i < STAT_MAX; i++) {
            msg.id = BattleStrings_Text_StatName; // stat name
            msg.tags = TAG_STAT;
            msg.params[0] = statTags[i];

            BattleMessage_PrintToWindow(data->battleSys, window, msgLoader, &msg, 0, 16 * i, 0, 0, 0);

            msg.id = BattleStrings_Text_PlusStatIncrease; // "+{0}"
            msg.tags = TAG_NUMBERS;
            msg.params[0] = Pokemon_GetValue(mon, statParams[i], NULL) - oldStats->stat[i];
            msg.digits = 2;

            BattleMessage_PrintToWindow(data->battleSys, window, msgLoader, &msg, 80, 16 * i, 2, 28, 0);
        }

        data->seqNum = SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF_WAIT;
        break;
    }

    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE: {
        int statTags[STAT_MAX] = { 8, 1, 2, 4, 5, 3 }; // unused, but must be kept to match
        int statParams[STAT_MAX] = {
            DP_MON_DATA_MAX_HP,
            DP_MON_DATA_ATK,
            DP_MON_DATA_DEF,
            DP_MON_DATA_SP_ATK,
            DP_MON_DATA_SP_DEF,
            DP_MON_DATA_SPEED
        };
        Window *window = BattleSystem_GetWindow(data->battleSys, 1);

        Window_FillRectWithColor(window, 15, 80, 0, 36, 96); // clear out the diff section (keep the printed stat names)

        for (i = 0; i < STAT_MAX; i++) {
            msg.id = BattleStrings_Text_StatValue; // just a number
            msg.tags = TAG_NUMBERS;
            msg.params[0] = Pokemon_GetValue(mon, statParams[i], NULL);
            msg.digits = 3;

            BattleMessage_PrintToWindow(data->battleSys, window, msgLoader, &msg, 72, 16 * i, 2, 36, 0);
        }

        data->seqNum = SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE_WAIT;
        break;
    }

    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_DIFF_WAIT:
    case SEQ_GET_EXP_LEVEL_UP_SUMMARY_PRINT_TRUE_WAIT:
        if ((gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) || TouchScreen_Tapped()) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_LEVEL_UP_CLEAR: {
        Window *window = BattleSystem_GetWindow(data->battleSys, 1);

        Window_EraseStandardFrame(window, 0);
        Window_Remove(window);

        G2_SetBG0Priority(1);
        Bg_SetPriority(BG_LAYER_MAIN_1, 0);
        Bg_SetPriority(BG_LAYER_MAIN_2, 1);

        BattleSystem_SetHealthboxPriority(data->battleSys, 0);

        if (data->battleCtx->selectedPartySlot[expBattler] != slot) {
            BattleScript_FreePartyLevelUpIcon(data->battleSys, data);
        }

        Heap_Free(data->battleCtx->tmpData);
        data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
        break;
    }

    case SEQ_GET_EXP_CHECK_LEARN_MOVE: {
        u16 move;
        BgConfig *bgl = BattleSystem_GetBgConfig(data->battleSys); // unused, but must be kept to match

        switch (Pokemon_LevelUpMove(mon, &data->tmpData[GET_EXP_LEARNSET_INDEX], &move)) {
        case LEARNSET_MOVE_ALREADY_KNOWN:
            // go to the next move possibly learnable for a given level
            break;

        case LEARNSET_NO_MOVE_TO_LEARN:
            data->seqNum = SEQ_GET_EXP_GAUGE;
            break;

        case LEARNSET_ALL_SLOTS_FILLED:
            data->tmpData[GET_EXP_MOVE] = move;
            data->seqNum = SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT;
            break;

        default:
            if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
                BattleSystem_ReloadPokemon(data->battleSys,
                    data->battleCtx,
                    expBattler,
                    data->battleCtx->selectedPartySlot[expBattler]);
            }

            msg.id = BattleStrings_Text_PokemonLearnedMove; // "{0} learned {1}!"
            msg.tags = TAG_NICKNAME_MOVE;
            msg.params[0] = expBattler | (slot << 8);
            msg.params[1] = move;
            data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->seqNum = SEQ_GET_EXP_LEARNED_MOVE_WAIT;
            break;
        }

        break;
    }

    case SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT:
        msg.id = BattleStrings_Text_PokemonWantsToLearnMove;
        msg.tags = TAG_NICKNAME_MOVE;
        msg.params[0] = expBattler | (slot << 8);
        msg.params[1] = data->tmpData[GET_EXP_MOVE];
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT:
        msg.id = BattleStrings_Text_ButPokemonCantLearnMoreThanFourMoves2; // "But {0} can't learn more than four moves."
        msg.tags = TAG_NICKNAME;
        msg.params[0] = expBattler | (slot << 8);
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT_WAIT:
    case SEQ_GET_EXP_CANT_LEARN_MORE_MOVES_PRINT_WAIT:
    case SEQ_GET_EXP_ONE_TWO_POOF_WAIT:
    case SEQ_GET_EXP_FORGOT_HOW_TO_USE_WAIT:
    case SEQ_GET_EXP_AND_DOTDOTDOT_WAIT:
    case SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED_WAIT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_MAKE_IT_FORGET_PROMPT:

        BattleController_EmitShowYesNoMenu(data->battleSys, data->battleCtx, expBattler, BattleStrings_Text_MakeItForgetAnotherMoveYesNo, 1, 0, 0);
        data->seqNum++;
        break;

    case SEQ_GET_EXP_MAKE_IT_FORGET_ANSWER:
        if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
            if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
                data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED;
            } else {
                msg.id = BattleStrings_Text_WhichMoveShouldBeForgotten2;
                msg.tags = TAG_NONE;
                data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_WAIT;
            }
        }
        break;

    case SEQ_GET_EXP_MAKE_IT_FORGET_WAIT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
            BattleController_EmitForgetMove(data->battleSys, expBattler, data->tmpData[GET_EXP_MOVE], slot);
            data->seqNum++;
        }
        break;

    case SEQ_GET_EXP_MAKE_IT_FORGET_INPUT_TAKEN:
        if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
            data->seqNum = SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED;
        } else if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
            data->tmpData[GET_EXP_MOVE_SLOT] = data->battleCtx->ioBuffer[expBattler][0] - 1;
            data->seqNum = SEQ_GET_EXP_ONE_TWO_POOF;
        }
        break;

    case SEQ_GET_EXP_MAKE_IT_FORGET_CANCELLED:
        msg.id = BattleStrings_Text_WellThen; // "Well, then..."
        msg.tags = TAG_NONE;
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_GIVE_UP_LEARNING_PROMPT:

        BattleController_EmitShowYesNoMenu(data->battleSys, data->battleCtx, expBattler, BattleStrings_Text_ShouldPokemonGiveUpOnLearningMove, 2, data->tmpData[GET_EXP_MOVE], 0);
        data->seqNum++;
        break;

    case SEQ_GET_EXP_GIVE_UP_LEARNING_ANSWER:
        if (BattleContext_IOBufferVal(data->battleCtx, expBattler)) {
            if (BattleContext_IOBufferVal(data->battleCtx, expBattler) == PLAYER_INPUT_CANCEL) {
                data->seqNum = SEQ_GET_EXP_WANTS_TO_LEARN_MOVE_PRINT;
            } else {
                msg.id = BattleStrings_Text_PokemonDidNotLearnMove2; // "{0} did not learn {1}."
                msg.tags = TAG_NICKNAME_MOVE;
                msg.params[0] = expBattler | (slot << 8);
                msg.params[1] = data->tmpData[GET_EXP_MOVE];
                data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                data->seqNum = SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT;
            }
        }
        break;

    case SEQ_GET_EXP_GIVE_UP_LEARNING_WAIT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
            // Check for another move to learn
            data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
        }
        break;

    case SEQ_GET_EXP_ONE_TWO_POOF:
        msg.id = BattleStrings_Text_BattleOneTwoAndPoof;
        msg.tags = TAG_NONE;
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_FORGOT_HOW_TO_USE:
        msg.id = BattleStrings_Text_BattlePokemonForgotHowToUseMove;
        msg.tags = TAG_NICKNAME_MOVE;
        msg.params[0] = expBattler | (slot << 8);
        msg.params[1] = Pokemon_GetValue(mon, MON_DATA_MOVE1 + data->tmpData[GET_EXP_MOVE_SLOT], NULL);
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_AND_DOTDOTDOT:
        msg.id = BattleStrings_Text_BattleAndDotDotDot; // "And..."
        msg.tags = TAG_NONE;
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
        data->seqNum++;
        break;

    case SEQ_GET_EXP_LEARNED_MOVE:
        msg.id = BattleStrings_Text_BattlePokemonLearnedMove; // "{0} learned {1}!"
        msg.tags = TAG_NICKNAME_MOVE;
        msg.params[0] = expBattler | (slot << 8);
        msg.params[1] = data->tmpData[GET_EXP_MOVE];
        data->tmpData[GET_EXP_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));

        i = 0;
        Pokemon_SetValue(mon, MON_DATA_MOVE1_PP_UPS + data->tmpData[GET_EXP_MOVE_SLOT], &i);
        Pokemon_SetMoveSlot(mon, data->tmpData[GET_EXP_MOVE], data->tmpData[GET_EXP_MOVE_SLOT]);

        if (data->battleCtx->selectedPartySlot[expBattler] == slot) {
            BattleSystem_ReloadPokemon(data->battleSys,
                data->battleCtx,
                expBattler,
                data->battleCtx->selectedPartySlot[expBattler]);
        }

        data->seqNum = SEQ_GET_EXP_LEARNED_MOVE_WAIT;
        break;

    case SEQ_GET_EXP_LEARNED_MOVE_WAIT:
        if (Text_IsPrinterActive(data->tmpData[GET_EXP_MSG_INDEX]) == FALSE) {
            // Check for another move to learn
            data->seqNum = SEQ_GET_EXP_CHECK_LEARN_MOVE;
        }
        break;

    case SEQ_GET_EXP_CHECK_DONE:
        data->battleCtx->sideGetExpMask[battler] &= (FlagIndex(slot) ^ 0xFFFFFFFF); // this mon is done
        data->tmpData[GET_EXP_PARTY_SLOT] = slot + 1;
        data->seqNum = SEQ_GET_EXP_START; // go back to the top and get the next mon
        break;

    case SEQ_GET_EXP_DONE:
        data->battleCtx->taskData = NULL;
        Heap_Free(inData);
        SysTask_Done(task);
        break;
    }
}
