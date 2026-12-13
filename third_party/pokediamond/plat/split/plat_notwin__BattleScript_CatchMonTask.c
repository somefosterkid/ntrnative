/* BattleScript_CatchMonTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (h1g hand port), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "applications/naming_screen.h"
#include "applications/pokedex/ov21_021E8D48.h"
#include "applications/pokedex/struct_ov21_021E8E0C.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_system.h"
#include "battle/terrain.h"
#include "battle_anim/ov12_02235E94.h"
#include "battle_anim/struct_ov12_02237728.h"
#include "char_transfer.h"
#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/battle/battle_script.h"
#include "constants/colors.h"
#include "constants/dp_mon_data.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "dexmode_checker.h"
#include "flags.h"
#include "generated/battle_message_tags.h"
#include "generated/game_records.h"
#include "generated/pokemon_data_params.h"
#include "generated/pokemon_sprite_attributes.h"
#include "heap.h"
#include "message.h"
#include "nitro/pad/common/pad.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/pokemon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "unk_0201567C.h"

int CalcBallShakesOnMonCatch(BattleSystem *battleSys, BattleContext *battleCtx);

#include "res/text/bank/battle_strings.h"
#include "res/battle/scripts/sub_seq.naix"

enum CatchMonTaskState {
    SEQ_CATCH_MON_START = 0,
    SEQ_CATCH_MON_CHECK_BATTLE_TYPE,
    SEQ_CATCH_MON_CALC_SHAKES,
    SEQ_CATCH_MON_WAIT_BALL_LAND,
    SEQ_CATCH_MON_WAIT_BALL_OPEN,
    SEQ_CATCH_MON_DO_SHAKES,
    SEQ_CATCH_MON_DECREMENT_REMAINING_SHAKES,
    SEQ_CATCH_MON_WAIT_SHAKES_FINISH,
    SEQ_CATCH_MON_PRINT_POKEMON_WAS_CAUGHT,
    SEQ_CATCH_MON_WAIT_PRINT_POKEMON_WAS_CAUGHT,
    SEQ_CATCH_MON_SET_CAUGHT_SPECIES,
    SEQ_CATCH_MON_FADE_FOR_POKEDEX,
    SEQ_CATCH_MON_SET_POKEDEX_DATA,
    SEQ_CATCH_MON_START_FADE_TO_BLACK_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_CLOSE_POKEDEX,
    SEQ_CATCH_MON_SKIP_POKEDEX,
    SEQ_CATCH_MON_WAIT_FADE_FOR_ASK_NICKNAME,
    SEQ_CATCH_MON_PRINT_YES_NO_GIVE_NICKNAME,
    SEQ_CATCH_MON_PROCESS_INPUT_GIVE_NICKNAME,
    SEQ_CATCH_MON_START_NAMING_SCREEN,
    SEQ_CATCH_MON_FREE_NAMING_SCREEN,
    SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME,
    SEQ_CATCH_MON_GAVE_NICKNAME,
    SEQ_CATCH_MON_WAIT_PRINT_TRANSFERRED_TO_BOX,
    SEQ_CATCH_MON_PRINT_TRAINER_BLOCKED_BALL,
    SEQ_CATCH_MON_PRINT_DONT_BE_A_THIEF,
    SEQ_CATCH_MON_DONE_TRAINER_BLOCKED_BALL,
    SEQ_CATCH_MON_POKEMON_BREAK_FREE,
    SEQ_CATCH_MON_WAIT_SHOW_POKEMON,
    SEQ_CATCH_MON_PRINT_POKEMON_BROKE_FREE,
    SEQ_CATCH_MON_DONE_POKEMON_BROKE_FREE,
    SEQ_CATCH_MON_DONE,
};

enum CatchMonTaskDataIndex {
    CATCH_MON_MSG_INDEX = 0,
    CATCH_MON_DELAY,
    CATCH_MON_TOTAL_SHAKES,
    CATCH_MON_REMAINING_SHAKES
};


#define DP_MON_DATA_NICKNAME_STRING_AND_FLAG 119 // D/P MON_DATA index (Platinum: 120)

void BattleScript_CatchMonTask(SysTask *task, void *inData)
{
    int battler;
    BattleScriptTaskData *data = inData;
    Pokemon *mon;
    PaletteData *paletteData;
    PokemonSpriteManager *monSpriteMan;
    MessageLoader *msgLoader = BattleSystem_GetMessageLoader(data->battleSys);
    paletteData = BattleSystem_GetPaletteData(data->battleSys);
    monSpriteMan = BattleSystem_GetPokemonSpriteManager(data->battleSys);
    battler = BATTLER_ENEMY_1;

    if (data->battleCtx->battlersSwitchingMask & FlagIndex(battler)) {
        battler = BATTLER_ENEMY_2;
    }

    switch (data->seqNum) {
    case SEQ_CATCH_MON_START:
        if (data->flag == 0) {
            BallThrow ballThrow;

            ballThrow.mode = BALL_THROW_MODE_THROW;
            ballThrow.heapID = HEAP_ID_BATTLE;
            ballThrow.target = battler + 20000;
            ballThrow.ballID = data->ball;
            ballThrow.cellActorSys = BattleSystem_GetSpriteSystem(data->battleSys);
            ballThrow.paletteSys = BattleSystem_GetPaletteData(data->battleSys);
            ballThrow.bgPrio = 1;
            ballThrow.surface = 0;
            ballThrow.battleSys = data->battleSys;

            if (BattleSystem_GetBattleType(data->battleSys) & BATTLE_TYPE_DOUBLES) {
                if (battler == BATTLER_ENEMY_1) {
                    ballThrow.type = 16;
                } else {
                    ballThrow.type = 17;
                }
            } else {
                ballThrow.type = 15;
            }

            data->ballRotation = ov12_02237728(&ballThrow);
            data->seqNum = SEQ_CATCH_MON_CHECK_BATTLE_TYPE;

            Sound_PlayEffect(SEQ_SE_DP_NAGERU_sseq);
            data->battleSys->ballsThrown++;
            ov12_022368C8(data->ballRotation, 0);
        } else {
            BattlerData *battlerData = BattleSystem_GetBattlerData(data->battleSys, 0);

            if (ov12_02237890(battlerData->ballRotation) != 4) {
                data->ballRotation = battlerData->ballRotation;
                battlerData->ballRotation = NULL;
                data->seqNum = SEQ_CATCH_MON_CHECK_BATTLE_TYPE;

                Sound_PlayEffect(SEQ_SE_DP_NAGERU_sseq);
                data->battleSys->ballsThrown++;
                ov12_022368C8(data->ballRotation, 0);
            }
        }
        break;
    case SEQ_CATCH_MON_CHECK_BATTLE_TYPE:
        if (ov12_022368D0(data->ballRotation, 0) == FALSE) {
            u32 battleType = BattleSystem_GetBattleType(data->battleSys);

            if (battleType & BATTLE_TYPE_TRAINER) {
                Sound_PlayPannedEffect(SEQ_SE_DP_KON_sseq, BATTLE_SOUND_PAN_RIGHT);
                ov12_022368C8(data->ballRotation, 2);
                data->seqNum = SEQ_CATCH_MON_PRINT_TRAINER_BLOCKED_BALL;
            } else {
                Sound_PlayPannedEffect(SEQ_SE_DP_BOWA4_sseq, BATTLE_SOUND_PAN_RIGHT);
                ov12_022368C8(data->ballRotation, 1);

                data->seqNum = SEQ_CATCH_MON_CALC_SHAKES;
                data->tmpData[CATCH_MON_DELAY] = 23;
            }
        }
        break;
    case SEQ_CATCH_MON_CALC_SHAKES:
        if (--data->tmpData[CATCH_MON_DELAY] == 0) {
            BattleController_EmitOpenCaptureBall(data->battleSys, battler, data->ball);
            data->tmpData[CATCH_MON_TOTAL_SHAKES] = CalcBallShakesOnMonCatch(data->battleSys, data->battleCtx);

            if (data->tmpData[CATCH_MON_TOTAL_SHAKES] < BALL_3_SHAKES_SUCCESS) {
                data->tmpData[CATCH_MON_REMAINING_SHAKES] = data->tmpData[CATCH_MON_TOTAL_SHAKES];
            } else {
                data->tmpData[CATCH_MON_REMAINING_SHAKES] = 3;
            }

            data->seqNum = SEQ_CATCH_MON_WAIT_BALL_LAND;
        }
        break;
    case SEQ_CATCH_MON_WAIT_BALL_LAND:
        if (ov12_022368D0(data->ballRotation, 1) == FALSE && BattleIO_QueueIsEmpty(data->battleCtx)) {
            ov12_022368C8(data->ballRotation, 3);
            data->seqNum = SEQ_CATCH_MON_WAIT_BALL_OPEN;
        }
        break;
    case SEQ_CATCH_MON_WAIT_BALL_OPEN:
        if (ov12_022368D0(data->ballRotation, 3) == FALSE) {
            data->seqNum = SEQ_CATCH_MON_DO_SHAKES;
        }
        break;
    case SEQ_CATCH_MON_DO_SHAKES:
        if (data->tmpData[CATCH_MON_REMAINING_SHAKES] == 0) {
            if (data->tmpData[CATCH_MON_TOTAL_SHAKES] == BALL_3_SHAKES_SUCCESS) {
                data->seqNum = SEQ_CATCH_MON_WAIT_SHAKES_FINISH;
                data->tmpData[CATCH_MON_DELAY] = 12;
            } else {
                data->seqNum = SEQ_CATCH_MON_POKEMON_BREAK_FREE;
            }
        } else {
            ov12_022368C8(data->ballRotation, 4);
            data->seqNum = SEQ_CATCH_MON_DECREMENT_REMAINING_SHAKES;
            data->tmpData[CATCH_MON_DELAY] = 12;
        }
        break;
    case SEQ_CATCH_MON_DECREMENT_REMAINING_SHAKES:
        if (ov12_022368D0(data->ballRotation, 4) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                data->tmpData[CATCH_MON_REMAINING_SHAKES]--;
                data->seqNum = SEQ_CATCH_MON_DO_SHAKES;
            }
        }
        break;
    case SEQ_CATCH_MON_WAIT_SHAKES_FINISH:
        if (--data->tmpData[CATCH_MON_DELAY] == 0) {
            ov12_022368C8(data->ballRotation, 6);
            Sound_PlayPannedEffect(SEQ_SE_DP_GETTING_sseq, BATTLE_SOUND_PAN_RIGHT);
            data->seqNum = SEQ_CATCH_MON_PRINT_POKEMON_WAS_CAUGHT;
        }
        break;
    case SEQ_CATCH_MON_PRINT_POKEMON_WAS_CAUGHT:
        if (ov12_022368D0(data->ballRotation, 6) == FALSE) {
            BattleMessage msg;

            msg.id = BattleStrings_Text_GotchaPokemonWasCaught;
            msg.tags = TAG_NICKNAME | 0x80;
            msg.params[0] = battler;
            data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->tmpData[CATCH_MON_DELAY] = 20;
            data->seqNum = SEQ_CATCH_MON_WAIT_PRINT_POKEMON_WAS_CAUGHT;

            Sound_PlayBGM(VICTORY_WILD_POKEMON_sseq);
            BattleSystem_SetRedHPSoundFlag(data->battleSys, 2);
        }
        break;
    case SEQ_CATCH_MON_WAIT_PRINT_POKEMON_WAS_CAUGHT:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            data->seqNum = SEQ_CATCH_MON_SET_CAUGHT_SPECIES;
            ov12_022368C8(data->ballRotation, 7);
        }
        break;
    case SEQ_CATCH_MON_SET_CAUGHT_SPECIES:
        if (ov12_022368D0(data->ballRotation, 7) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                BattleSystem_SetCaughtBattlerIndex(data->battleSys, battler);
                mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);

                if (BattleSystem_GetBattleType(data->battleSys) & (BATTLE_TYPE_PAL_PARK | BATTLE_TYPE_CATCH_TUTORIAL)) {
                    mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);
                    BattleSystem_SetPokemonCatchData(data->battleSys, data->battleCtx, mon);
                    sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
                    PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_SUB_BG_F | PLTTBUF_MAIN_OBJ_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                    PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);
                    data->seqNum = SEQ_CATCH_MON_DONE;
                } else if (BattleSystem_HasCaughtSpecies(data->battleSys, Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL))) {
                    sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
                    PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                    PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);
                    data->seqNum = SEQ_CATCH_MON_SKIP_POKEDEX;
                } else {
                    BattleMessage msg;

                    msg.id = BattleStrings_Text_PokemonsDataWasAddedToThePokedex;
                    msg.tags = TAG_NICKNAME | 0x80;
                    msg.params[0] = battler;
                    data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                    data->tmpData[CATCH_MON_DELAY] = 20;
                    data->seqNum = SEQ_CATCH_MON_FADE_FOR_POKEDEX;

                    BattleSystem_TryIncrementTrainerScoreCaughtSpecies(data->battleSys);
                }
            }
        }
        break;
    case SEQ_CATCH_MON_FADE_FOR_POKEDEX:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                data->seqNum = SEQ_CATCH_MON_SET_POKEDEX_DATA;
                PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);
                sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
            }
        }
        break;
    case SEQ_CATCH_MON_SET_POKEDEX_DATA:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            PokedexEntryScreenParams dexEntryScreenParams;

            ov12_0223783C(data->ballRotation);
            PokemonSpriteManager_DeleteAll(monSpriteMan);
            BattleSystem_HideBattleScreen(data->battleSys);
            Terrain_SetVisibility(BattleSystem_GetTerrainForSide(data->battleSys, BATTLE_SIDE_PLAYER), FALSE);
            Terrain_SetVisibility(BattleSystem_GetTerrainForSide(data->battleSys, BATTLE_SIDE_ENEMY), FALSE);

            dexEntryScreenParams.bgConfig = BattleSystem_GetBgConfig(data->battleSys);
            dexEntryScreenParams.plttData = BattleSystem_GetPaletteData(data->battleSys);
            dexEntryScreenParams.monSpriteMan = monSpriteMan;
            dexEntryScreenParams.heapID = HEAP_ID_BATTLE;
            dexEntryScreenParams.mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);
            dexEntryScreenParams.hasNationalDex = IsNationalDexObtained(BattleSystem_GetPokedex(data->battleSys));
            data->tmpPtr[1] = CharTransfer_PopTaskManager();
            data->tmpPtr[0] = ov21_021E8D48(&dexEntryScreenParams);
            data->seqNum = SEQ_CATCH_MON_START_FADE_TO_BLACK_FOR_ASK_NICKNAME;
        }
        break;
    case SEQ_CATCH_MON_START_FADE_TO_BLACK_FOR_ASK_NICKNAME:
        if (ov21_021E8DEC(data->tmpPtr[0])) {
            if (gSystem.pressedKeys & PAD_BUTTON_A) {
                data->seqNum = SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME;
            } else if (TouchScreen_Tapped()) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                data->seqNum = SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME;
            }

            if (data->seqNum == SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME) {
                PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                ov21_021E8E04(data->tmpPtr[0], 0);
            }
        }
        break;
    case SEQ_CATCH_MON_MOVE_FOR_ASK_NICKNAME:
        PokemonSprite *monSprite = ov21_021E8E00(data->tmpPtr[0]);
        PokemonSprite_AddAttribute(monSprite, MON_SPRITE_X_CENTER, 4);

        if (PokemonSprite_GetAttribute(monSprite, MON_SPRITE_X_CENTER) >= 128) {
            PokemonSprite_SetAttribute(monSprite, MON_SPRITE_X_CENTER, 128);
            data->seqNum = SEQ_CATCH_MON_CLOSE_POKEDEX;
        }
        break;
    case SEQ_CATCH_MON_CLOSE_POKEDEX:
        ov21_021E8DD0(data->tmpPtr[0]);
        CharTransfer_PushTaskManager(data->tmpPtr[1]);
        BattleSystem_SetupBattleScreen(data->battleSys);
        PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 1, 16, 0, 0);
        data->seqNum = SEQ_CATCH_MON_WAIT_FADE_FOR_ASK_NICKNAME;
        break;
    case SEQ_CATCH_MON_SKIP_POKEDEX:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            PokemonSpriteTemplate monSpriteTemplate;

            mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);

            ov12_0223783C(data->ballRotation);
            PokemonSpriteManager_DeleteAll(monSpriteMan);
            BattleSystem_HideBattleScreen(data->battleSys);
            BattleSystem_SetupBattleScreen(data->battleSys);
            Pokemon_BuildSpriteTemplate(&monSpriteTemplate, mon, 2);
            PokemonSpriteManager_CreateSprite(monSpriteMan, &monSpriteTemplate, 128, 72, 0, 0, NULL, NULL);
            PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 1, 16, 0, 0);
            PokemonSpriteManager_StartFadeAll(monSpriteMan, 16, 0, 0, 0);

            data->seqNum = SEQ_CATCH_MON_WAIT_FADE_FOR_ASK_NICKNAME;
        }
        break;
    case SEQ_CATCH_MON_WAIT_FADE_FOR_ASK_NICKNAME:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            data->seqNum = SEQ_CATCH_MON_PRINT_YES_NO_GIVE_NICKNAME;
            sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 0);
            PaletteData_SetAutoTransparent(paletteData, TRUE);
        }
        break;
    case SEQ_CATCH_MON_PRINT_YES_NO_GIVE_NICKNAME:
        int v15 = battler | (data->battleCtx->selectedPartySlot[battler]);
        BattleController_EmitShowYesNoMenu(data->battleSys, data->battleCtx, 0, BattleStrings_Text_GiveANicknameToTheCaughtPokemonYesNo, 5, 0, v15);
        data->seqNum++;
        break;
    case SEQ_CATCH_MON_PROCESS_INPUT_GIVE_NICKNAME:
        if (BattleContext_IOBufferVal(data->battleCtx, 0)) {
            if (BattleContext_IOBufferVal(data->battleCtx, 0) == PLAYER_INPUT_CANCEL) {
                data->seqNum = SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME;
            } else {
                sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
                PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_SUB_BG_F | PLTTBUF_MAIN_OBJ_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);
                data->seqNum = SEQ_CATCH_MON_START_NAMING_SCREEN;
            }
        }
        break;
    case SEQ_CATCH_MON_START_NAMING_SCREEN:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            NamingScreenArgs *namingScreenArgs;

            SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
            SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

            mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);
            namingScreenArgs = NamingScreenArgs_Init(
                HEAP_ID_BATTLE,
                NAMING_SCREEN_TYPE_POKEMON,
                Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL),
                MON_NAME_LEN,
                BattleSystem_GetOptions(data->battleSys));
            data->tmpPtr[1] = namingScreenArgs;

            if (BattleSystem_GetPartyCount(data->battleSys, 0) < MAX_PARTY_SIZE) {
                namingScreenArgs->battleMsgID = 0;
            } else {
                namingScreenArgs->battleMsgID = BattleStrings_Text_PokemonWasTransferredToBoxInSomeonesPC + BattleSystem_GetMetBebe(data->battleSys);
            }

            namingScreenArgs->monForm = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
            namingScreenArgs->pcBoxes = BattleSystem_GetPCBoxes(data->battleSys);
            namingScreenArgs->monGender = Pokemon_GetValue(mon, MON_DATA_GENDER, NULL);
            data->tmpPtr[0] = ApplicationManager_New(&gNamingScreenAppTemplate, namingScreenArgs, HEAP_ID_BATTLE);
            data->seqNum = SEQ_CATCH_MON_FREE_NAMING_SCREEN;

            BattleSystem_DestroyHealthboxes(data->battleSys);


            BattleSystem_FreeGraphics(data->battleSys);
            BattleSystem_SetRenderMode(data->battleSys, 1);
        }
        break;
    case SEQ_CATCH_MON_FREE_NAMING_SCREEN:
        if (ApplicationManager_Exec(data->tmpPtr[0])) {
            NamingScreenArgs *namingScreenArgs = data->tmpPtr[1];
            mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);

            if (namingScreenArgs->returnCode == NAMING_SCREEN_CODE_OK) {
                Pokemon_SetValue(mon, DP_MON_DATA_NICKNAME_STRING_AND_FLAG, namingScreenArgs->textInputStr);
            }

            NamingScreenArgs_Free(namingScreenArgs);
            ApplicationManager_Free(data->tmpPtr[0]);
            BattleSystem_SetRenderMode(data->battleSys, 2);

            data->seqNum = SEQ_CATCH_MON_GAVE_NICKNAME;
        }
        break;
    case SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME:
    case SEQ_CATCH_MON_GAVE_NICKNAME:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            BattleMessage msg;
            Party *party = BattleSystem_GetParty(data->battleSys, 0);
            mon = BattleSystem_GetPartyPokemon(data->battleSys, battler, data->battleCtx->selectedPartySlot[battler]);

            BattleSystem_DexFlagCaught(data->battleSys, battler);
            BattleSystem_SetPokemonCatchData(data->battleSys, data->battleCtx, mon);
            BattleSystem_EnqueuePokemonHistory(data->battleSys, mon);
            BattleSystem_InitCaptureAttempt(data->battleSys, mon);
            BattleController_EmitIncrementRecord(data->battleSys, 0, 0, RECORD_CAUGHT_POKEMON);

            if (Party_AddPokemon(party, mon) == TRUE) {
                if (data->seqNum == SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME) {
                    sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
                    PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_SUB_BG_F | PLTTBUF_MAIN_OBJ_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                    PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);
                }

                data->seqNum = SEQ_CATCH_MON_DONE;
            } else {
                PCBoxes *pcBoxes = BattleSystem_GetPCBoxes(data->battleSys);
                u32 currentBoxID = PCBoxes_GetCurrentBoxID(pcBoxes);
                u32 firstEmptyBoxID = PCBoxes_FirstEmptyBox(pcBoxes);
                int i;
                int pp;

                PCBoxes_SetCurrentBox(pcBoxes, firstEmptyBoxID);

                for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                    pp = Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP + i, NULL);
                    Pokemon_SetValue(mon, MON_DATA_MOVE1_PP + i, &pp);
                }


                PCBoxes_TryStoreBoxMonInBox(pcBoxes, firstEmptyBoxID, Pokemon_GetBoxPokemon(mon));

                if (data->seqNum == SEQ_CATCH_MON_DIDNT_GIVE_NICKNAME) {
                    if (currentBoxID == firstEmptyBoxID) {
                        msg.id = BattleStrings_Text_PokemonWasTransferredToBoxInSomeonesPC + BattleSystem_GetMetBebe(data->battleSys);
                        msg.tags = TAG_NICKNAME_BOX | 0x80;
                        msg.params[0] = battler;
                        msg.params[1] = currentBoxID;
                    } else {
                        msg.id = BattleStrings_Text_BoxInSomeonesPCIsFullPokemonWasTransferredToOtherBoxInstead + BattleSystem_GetMetBebe(data->battleSys);
                        msg.tags = TAG_NICKNAME_BOX_BOX | 0x80;
                        msg.params[0] = battler;
                        msg.params[1] = currentBoxID;
                        msg.params[2] = firstEmptyBoxID;
                    }

                    data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                    data->tmpData[CATCH_MON_DELAY] = 20;
                    data->seqNum = SEQ_CATCH_MON_WAIT_PRINT_TRANSFERRED_TO_BOX;
                } else {
                    data->seqNum = SEQ_CATCH_MON_DONE;
                }
            }
        }
        break;
    case SEQ_CATCH_MON_WAIT_PRINT_TRANSFERRED_TO_BOX:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                sub_02015738(BattleSystem_GetPaletteAnimator(data->battleSys), 1);
                PaletteData_StartFade(paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_SUB_BG_F | PLTTBUF_MAIN_OBJ_F | PLTTBUF_SUB_OBJ_F, 0xFFFF, 1, 0, 16, 0);
                PokemonSpriteManager_StartFadeAll(monSpriteMan, 0, 16, 0, 0);

                data->seqNum = SEQ_CATCH_MON_DONE;
            }
        }
        break;
    case SEQ_CATCH_MON_PRINT_TRAINER_BLOCKED_BALL:
        if (ov12_022368D0(data->ballRotation, 2) == FALSE) {
            BattleMessage msg;

            ov12_0223783C(data->ballRotation);

            msg.id = BattleStrings_Text_TheTrainerBlockedTheBall;
            msg.tags = 0;

            data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->tmpData[CATCH_MON_DELAY] = 20;
            data->seqNum = SEQ_CATCH_MON_PRINT_DONT_BE_A_THIEF;
        }
        break;
    case SEQ_CATCH_MON_PRINT_DONT_BE_A_THIEF:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                BattleMessage msg;

                msg.id = BattleStrings_Text_DontBeAThief;
                msg.tags = 0;
                data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
                data->tmpData[CATCH_MON_DELAY] = 20;
                data->seqNum = SEQ_CATCH_MON_DONE_TRAINER_BLOCKED_BALL;
            }
        }
        break;
    case SEQ_CATCH_MON_DONE_TRAINER_BLOCKED_BALL:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                data->battleCtx->taskData = NULL;
                Heap_Free(inData);
                SysTask_Done(task);
            }
        }
        break;
    case SEQ_CATCH_MON_POKEMON_BREAK_FREE:
        BattleController_EmitShowPokemon(data->battleSys, battler, data->ball, 1);
        data->seqNum = SEQ_CATCH_MON_WAIT_SHOW_POKEMON;
        data->tmpData[CATCH_MON_DELAY] = 2;
        break;
    case SEQ_CATCH_MON_WAIT_SHOW_POKEMON:
        if (--data->tmpData[CATCH_MON_DELAY] == 0) {
            ov12_0223783C(data->ballRotation);
            data->seqNum = SEQ_CATCH_MON_PRINT_POKEMON_BROKE_FREE;
        }
        break;
    case SEQ_CATCH_MON_PRINT_POKEMON_BROKE_FREE:
        if (BattleIO_QueueIsEmpty(data->battleCtx)) {
            BattleMessage msg;

            msg.id = BattleStrings_Text_OhNoThePokemonBrokeFree + data->tmpData[CATCH_MON_TOTAL_SHAKES];
            msg.tags = 0;
            data->tmpData[CATCH_MON_MSG_INDEX] = BattleMessage_Print(data->battleSys, msgLoader, &msg, BattleSystem_GetTextSpeed(data->battleSys));
            data->tmpData[CATCH_MON_DELAY] = 20;
            data->seqNum = SEQ_CATCH_MON_DONE_POKEMON_BROKE_FREE;
        }
        break;
    case SEQ_CATCH_MON_DONE_POKEMON_BROKE_FREE:
        if (Text_IsPrinterActive(data->tmpData[CATCH_MON_MSG_INDEX]) == FALSE) {
            if (--data->tmpData[CATCH_MON_DELAY] == 0) {
                data->battleCtx->taskData = NULL;
                Heap_Free(inData);
                SysTask_Done(task);
            }
        }
        break;
    case SEQ_CATCH_MON_DONE:
        if (PaletteData_GetSelectedBuffersMask(paletteData) == 0) {
            if (BattleSystem_GetBattleType(data->battleSys) & (BATTLE_TYPE_PAL_PARK | BATTLE_TYPE_CATCH_TUTORIAL)) {
                ov12_0223783C(data->ballRotation);
                PokemonSpriteManager_DeleteAll(monSpriteMan);
            }

            data->battleSys->resultMask = BATTLE_RESULT_CAPTURED_MON;
            data->battleCtx->taskData = NULL;

            Heap_Free(inData);
            SysTask_Done(task);
        }
        break;
    }
}
