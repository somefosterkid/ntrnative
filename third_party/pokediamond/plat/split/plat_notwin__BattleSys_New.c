/* BattleSys_New: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (w14n hand port from Platinum + asm), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_io_command.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "field_battle_data_transfer.h"
#include "generated/battle_context_params.h"
#include "generated/pokemon_data_params.h"
#include "global/assert.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/pokemon.h"
#include "trainer_info.h"
#include "unk_0207A6DC.h"
#include "dp_mon_data.h"

extern const u8 sSingleBattleBattlerTypes[2];
extern const u8 sLinkSingleBattleBattlerTypes[2][MAX_BATTLERS / 2];
extern const u8 sDoubleBattleBattlerTypes[4];
extern const u8 sLinkDoubleBattleBattlerTypes[2][MAX_BATTLERS];
extern const u8 sLink2vs2BattleBattlerTypes[4][MAX_BATTLERS];
BOOL TrainerIsGymLeaderE4OrChampion(u16 trainerClass);
void BattleMain_AssignRecordingRoles(BattleSystem *battleSys, FieldBattleDTO *dto);

void BattleSys_New(BattleSystem *battleSys, FieldBattleDTO *dto)
{
    int i, slot;
    BattlerInitData battlerInitData;
    Pokemon *mon;

    battleSys->battleType = dto->battleType;

    for (i = 0; i < MAX_BATTLERS; i++) {
        battleSys->trainerInfo[i] = TrainerInfo_New(HEAP_ID_BATTLE);
        TrainerInfo_Copy(dto->trainerInfo[i], battleSys->trainerInfo[i]);
        battleSys->chatotCries[i] = dto->chatotCries[i];
    }

    battleSys->bag = Bag_New(HEAP_ID_BATTLE);
    Bag_Copy(dto->bag, battleSys->bag);
    battleSys->pokedex = Pokedex_New(HEAP_ID_BATTLE);
    Pokedex_Copy(dto->pokedex, battleSys->pokedex);

    battleSys->pcBoxes = dto->pcBoxes;
    battleSys->options = dto->options;
    battleSys->palPad = dto->palPad;
    battleSys->bagCursor = dto->bagCursor;
    battleSys->poketch = dto->poketch;
    battleSys->mapEvolutionMethod = dto->mapEvolutionMethod;
    battleSys->captureAttempt = dto->captureAttempt;
    battleSys->safariBalls = dto->countSafariBalls;
    battleSys->terrain = dto->terrain;
    battleSys->background = dto->background;
    battleSys->mapHeader = dto->mapLabelTextID;
    battleSys->time = dto->timeOfDay;
    battleSys->battleStatusMask = dto->battleStatusMask;
    battleSys->rulesetMask = dto->rulesetMask;
    battleSys->visitedContestHall = dto->visitedContestHall;
    battleSys->metBebe = dto->metBebe;
    battleSys->fieldWeather = dto->fieldWeather;
    battleSys->records = dto->records;

    GF_ASSERT(dto->records != NULL);

    for (i = 0; i < MAX_BATTLERS; i++) {
        battleSys->trainerIDs[i] = dto->trainerIDs[i];
        battleSys->trainers[i] = dto->trainer[i];
    }

    battleSys->battleCtx = BattleContext_New(battleSys);

    for (i = 0; i < MAX_BATTLERS; i++) {
        battleSys->parties[i] = Party_New(HEAP_ID_BATTLE);
    }

    if (battleSys->battleType & BATTLE_TYPE_LINK) {
        sub_0207A6DC(battleSys);
        u8 networkID = CommSys_CurNetId();

        BattleMain_AssignRecordingRoles(battleSys, dto);

        if (battleSys->battleType & BATTLE_TYPE_FRONTIER) {
            for (i = 0; i < MAX_BATTLERS; i++) {
                battlerInitData.battler = i;
                battlerInitData.battlerType = sDoubleBattleBattlerTypes[i];
                battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            }

            battleSys->maxBattlers = i;

            for (i = 0; i < MAX_BATTLERS; i++) {
                BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
                Party_Copy(dto->parties[i], battleSys->parties[i]);
            }

            for (i = 0; i < battleSys->maxBattlers; i++) {
                for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i]); slot++) {
                    mon = Party_GetPokemonBySlotIndex(battleSys->parties[i], slot);

                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                }

                BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
            }

            BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        } else if (battleSys->battleType & BATTLE_TYPE_2vs2) {
            for (i = 0; i < MAX_BATTLERS; i++) {
                battlerInitData.battler = i;
                battlerInitData.battlerType = sLink2vs2BattleBattlerTypes[sub_020362F4(networkID)][sub_020362F4(i)];
                battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            }

            battleSys->maxBattlers = i;

            for (i = 0; i < MAX_BATTLERS; i++) {
                BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
                Party_Copy(dto->parties[i], battleSys->parties[i]);
            }

            for (i = 0; i < battleSys->maxBattlers; i++) {
                for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i]); slot++) {
                    mon = Party_GetPokemonBySlotIndex(battleSys->parties[i], slot);

                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                }

                BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
            }

            BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        } else if (battleSys->battleType & BATTLE_TYPE_DOUBLES) {
            for (i = 0; i < MAX_BATTLERS; i++) {
                battlerInitData.battler = i;
                battlerInitData.battlerType = sLinkDoubleBattleBattlerTypes[networkID][i];
                battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
                BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
            }

            battleSys->maxBattlers = i;

            for (i = 0; i < MAX_BATTLERS; i++) {
                Party_Copy(dto->parties[i], battleSys->parties[i]);
            }

            for (i = 0; i < battleSys->maxBattlers; i++) {
                for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i & 1]); slot++) {
                    mon = Party_GetPokemonBySlotIndex(battleSys->parties[i & 1], slot);

                    if (i > BATTLER_ENEMY_1) {
                        if ((BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i & 1) != slot)
                            && Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                            && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                            && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                            break;
                        }
                    } else {
                        if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                            && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                            && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                            break;
                        }
                    }
                }

                BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
            }
        } else {
            for (i = 0; i < MAX_BATTLERS / 2; i++) {
                battlerInitData.battler = i;
                battlerInitData.battlerType = sLinkSingleBattleBattlerTypes[networkID][i];
                battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
                BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
            }

            battleSys->maxBattlers = i;

            for (i = 0; i < MAX_BATTLERS; i++) {
                Party_Copy(dto->parties[i], battleSys->parties[i]);

                for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i]); slot++) {
                    mon = Party_GetPokemonBySlotIndex(battleSys->parties[i], slot);

                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                }

                BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
            }
        }

        BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
    } else if (battleSys->battleType & BATTLE_TYPE_TAG) {
        int playerSlot;

        for (i = 0; i < MAX_BATTLERS; i++) {
            battlerInitData.battler = i;
            battlerInitData.battlerType = sDoubleBattleBattlerTypes[i];
            battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
        }

        battleSys->maxBattlers = i;

        for (i = 0; i < MAX_BATTLERS; i++) {
            Party_Copy(dto->parties[i], battleSys->parties[i]);
        }

        for (i = 0; i < battleSys->maxBattlers; i++) {
            for (slot = 0; slot < BattleSystem_GetPartyCount(battleSys, i); slot++) {
                mon = BattleSystem_GetPartyPokemon(battleSys, i, slot);

                if (i == BATTLER_PLAYER_2) {
                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)
                        && playerSlot != slot) {
                        break;
                    }
                } else {
                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                }
            }

            BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);

            if (i == BATTLER_PLAYER_1) {
                playerSlot = slot;
            }
        }

        BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        battleSys->battleInitialized = 1;
    } else if (battleSys->battleType & BATTLE_TYPE_2vs2) {
        for (i = 0; i < MAX_BATTLERS; i++) {
            battlerInitData.battler = i;
            battlerInitData.battlerType = sDoubleBattleBattlerTypes[i];
            battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
        }

        battleSys->maxBattlers = i;

        for (i = 0; i < MAX_BATTLERS; i++) {
            Party_Copy(dto->parties[i], battleSys->parties[i]);
        }

        for (i = 0; i < battleSys->maxBattlers; i++) {
            for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i]); slot++) {
                mon = Party_GetPokemonBySlotIndex(battleSys->parties[i], slot);

                if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                    && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                    && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                    break;
                }
            }

            BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
        }

        BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        battleSys->battleInitialized = 1;
    } else if (battleSys->battleType & BATTLE_TYPE_DOUBLES) {
        for (i = 0; i < MAX_BATTLERS; i++) {
            battlerInitData.battler = i;
            battlerInitData.battlerType = sDoubleBattleBattlerTypes[i];
            battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
        }

        battleSys->maxBattlers = i;

        for (i = 0; i < MAX_BATTLERS; i++) {
            Party_Copy(dto->parties[i], battleSys->parties[i]);
        }

        for (i = 0; i < battleSys->maxBattlers; i++) {
            for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i & 1]); slot++) {
                mon = Party_GetPokemonBySlotIndex(battleSys->parties[i & 1], slot);

                if (i > BATTLER_ENEMY_1) {
                    if (BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i & 1) != slot
                        && Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                } else {
                    if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                        && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                        && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                        break;
                    }
                }
            }

            BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
        }

        BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        battleSys->battleInitialized = 1;
    } else {
        for (i = 0; i < MAX_BATTLERS / 2; i++) {
            battlerInitData.battler = i;
            battlerInitData.battlerType = sSingleBattleBattlerTypes[i];
            battleSys->battlers[i] = BattlerData_New(battleSys, &battlerInitData);
            BattlerData_SetTaskFuncs(battleSys, battleSys->battlers[i]);
        }

        battleSys->maxBattlers = i;

        for (i = 0; i < MAX_BATTLERS; i++) {
            Party_Copy(dto->parties[i], battleSys->parties[i]);

            for (slot = 0; slot < Party_GetCurrentCount(battleSys->parties[i]); slot++) {
                mon = Party_GetPokemonBySlotIndex(battleSys->parties[i], slot);

                if (Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)
                    && Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == FALSE
                    && Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                    break;
                }
            }

            BattleContext_Set(battleSys, battleSys->battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, i, slot);
        }

        BattleSystem_InitPartyOrder(battleSys, battleSys->battleCtx);
        battleSys->battleInitialized = 1;
    }

    if (battleSys->battleType & BATTLE_TYPE_PAL_PARK) {
        mon = Party_GetPokemonBySlotIndex(battleSys->parties[BATTLER_ENEMY_1], 0);
        Pokemon_GetValue(mon, MON_DATA_OT_NAME, (u8 *)&battleSys->trainers[BATTLER_ENEMY_1].name);
    }

    if (battleSys->battleType & BATTLE_TYPE_TRAINER) {
        if (TrainerIsGymLeaderE4OrChampion(battleSys->trainers[BATTLER_ENEMY_1].header.trainerType) == TRUE
            || TrainerIsGymLeaderE4OrChampion(battleSys->trainers[BATTLER_ENEMY_2].header.trainerType) == TRUE) {
            for (i = 0; i < Party_GetCurrentCount(battleSys->parties[BATTLER_PLAYER_1]); i++) {
                mon = Party_GetPokemonBySlotIndex(battleSys->parties[BATTLER_PLAYER_1], i);
                Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_BEAT_GYM_LEADER_E4_OR_CHAMPION, battleSys->mapHeader);
            }

            for (i = 0; i < Party_GetCurrentCount(battleSys->parties[BATTLER_PLAYER_2]); i++) {
                mon = Party_GetPokemonBySlotIndex(battleSys->parties[BATTLER_PLAYER_2], i);
                Pokemon_UpdateFriendship(mon, FRIENDSHIP_EVENT_BEAT_GYM_LEADER_E4_OR_CHAMPION, battleSys->mapHeader);
            }
        }
    }
}
