#include "global.h"

#include "battle/trainer_intro_data.h"

#include "battle/battle_system.h"

#include "heap.h"
#include "bag.h"
#include "math_util.h"
#include "party.h"
#include "player_data.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_mood.h"
#include "battle/battle_controller_player.h"
#include "battle/overlay_12_0224E4FC.h"
#include "overlay_12_02258800.h"
#include "overlay_12_field_battle_dto.h"
#include "constants/battle.h"
#include "constants/pokemon.h"
#include "overlay_12_022378C0.h"
#include "overlay_manager.h"
#include "poke_overlay.h"
#include "unk_02035900.h"
#include "unk_0203A3B0.h"

s32 ov05_0221BA00(TrainerIntroData *);

void ov12_02238A68(BattleSystem *, FieldBattleDTO *);

FS_EXTERN_OVERLAY(OVY_5);

BOOL ov12_0223A0D4(OverlayManager *man) {
    BattleSystem *battleSystem;
    u32 v0;
    u32 v1;
    u32 v2;
    u8 v4;
    FieldBattleDTO *v3;

    battleSystem = OverlayManager_CreateAndGetData(man, sizeof(BattleSystem), HEAP_ID_BATTLE);
    v3 = OverlayManager_GetArgs(man);
    MIi_CpuClearFast(0U, battleSystem, sizeof(BattleSystem));
    ov12_02238A68(battleSystem, v3);
    v0 = battleSystem->battleType;
    if (!(4 & v0) || (0x10 & battleSystem->battleSpecial) || (v0 & 0x80)) {
        sub_0203A914();
        return 0;
    }
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_5), OVY_LOAD_ASYNC);
    if (!(8 & battleSystem->battleType)) {
        return 0;
    }
    battleSystem->unk1C4 = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerIntroData));
    MIi_CpuClearFast(0U, battleSystem->unk1C4, sizeof(TrainerIntroData));
    v4 = (u8)sub_0203769C();
    v1 = (u32)sub_020378AC((s32)v4);
    switch (v1) {
    case 0:
    case 3:
        battleSystem->unk1C4->party[0] = battleSystem->trainerParty[v4];
        battleSystem->unk1C4->party[2] = battleSystem->trainerParty[BattleSystem_GetBattlerIdPartner(battleSystem, (s32)v4)];
        break;
    case 1:
    case 2:
        battleSystem->unk1C4->party[0] = battleSystem->trainerParty[BattleSystem_GetBattlerIdPartner(battleSystem, (s32)v4)];
        battleSystem->unk1C4->party[2] = battleSystem->trainerParty[v4];
        break;
    }
    battleSystem->unk1C4->heapID = HEAP_ID_BATTLE;
    battleSystem->unk1C4->mode = 0;
    v2 = (u32)sub_020378AC((s32)v4);
    switch (v2) {
    case 0:
    case 3:
        battleSystem->unk1C4->playerSide = 0;
        break;
    case 1:
    case 2:
        battleSystem->unk1C4->playerSide = 1;
        break;
    }
    ov05_0221BA00(battleSystem->unk1C4);
    return 1;
}

BOOL ov12_0223A218(OverlayManager *man) {
    s32 i;
    BattleSystem *battleSystem;
    String *name;

    battleSystem = OverlayManager_GetData(man);
    if (battleSystem->unk1C4->isDone != 0) {
        i = 0;
        do {
            name = battleSystem->unk1C4->trainerNames[i];
            if (name != NULL) {
                Heap_Free(name);
            }
            i += 1;
        } while (i < 4);
        Heap_Free(battleSystem->unk1C4);
        return 1;
    }
    return 0;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u8 ov12_0226BFD8[];
extern const u8 ov12_0226BFDC[];
extern const u8 ov12_0226BFE0[];
extern const u8 ov12_0226C008[];
extern const u8 ov12_0226C2DC[];

static BOOL ov12_02238A68_IsUsable(Pokemon *mon) {
    return GetMonData(mon, MON_DATA_SPECIES, NULL) != 0
        && GetMonData(mon, MON_DATA_IS_EGG, NULL) == 0
        && GetMonData(mon, MON_DATA_HP, NULL) != 0;
}

static int ov12_02238A68_FindLead(Party *party) {
    int j;

    for (j = 0; j < Party_GetCount(party); j++) {
        if (ov12_02238A68_IsUsable(Party_GetMonByIndex(party, j))) {
            break;
        }
    }
    return j;
}

static int ov12_02238A68_FindLeadDouble(BattleSystem *battleSystem, int slot) {
    Party *party = battleSystem->trainerParty[slot & 1];
    int j;

    for (j = 0; j < Party_GetCount(party); j++) {
        Pokemon *mon = Party_GetMonByIndex(party, j);

        if (slot > 1 && j == ov12_022581D4(battleSystem, battleSystem->ctx, 2, slot & 1)) {
            continue;
        }
        if (ov12_02238A68_IsUsable(mon)) {
            break;
        }
    }
    return j;
}

static void ov12_02238A68_AddOpponent(BattleSystem *battleSystem, int i, u8 kind) {
    u8 args[2];

    args[0] = i;
    args[1] = kind;
    battleSystem->opponentData[i] = ov12_02258D74(battleSystem, args);
}

void ov12_02238A68(BattleSystem *battleSystem, FieldBattleDTO *dto) {
    int i, j;
    u32 gender;
    u8 selfId;
    int firstIdx = 0;
    const u8 *tbl;
    BOOL flag;

    battleSystem->battleType = dto->battleType;
    for (i = 0; i < 4; i++) {
        battleSystem->playerProfile[i] = PlayerProfile_New(HEAP_ID_BATTLE);
        PlayerProfile_Copy(dto->trainerInfo[i], battleSystem->playerProfile[i]);
        battleSystem->chatotVoice[i] = dto->chatotCries[i];
    }
    battleSystem->unk2446 = dto->networkID;
    for (i = 0; i < 4; i++) {
        battleSystem->unk2464[i] = dto->linkPlayerPositions[i];
    }
    battleSystem->unk2434 = GetLCRNGSeed();
    battleSystem->rand = dto->seed;
    battleSystem->randTemp = dto->seed;
    battleSystem->battleSpecial = dto->battleStatusMask;
    battleSystem->bag = Save_Bag_New(HEAP_ID_BATTLE);
    Save_Bag_Copy(dto->bag, battleSystem->bag);
    battleSystem->pokedex = Pokedex_New(HEAP_ID_BATTLE);
    Pokedex_Copy(dto->pokedex, battleSystem->pokedex);
    battleSystem->storage = dto->pcBoxes;
    battleSystem->options = dto->options;
    battleSystem->unk1B8 = dto->palPad;
    battleSystem->bagCursor = dto->bagCursor;
    battleSystem->unk1C0 = dto->subscreenCursorOn;
    battleSystem->unk98 = dto->poketch;
    battleSystem->unk2424 = dto->timeOfDay;
    battleSystem->unk9C = dto->captureAttempt;
    battleSystem->safariBallCnt = dto->countSafariBalls;
    battleSystem->terrain = dto->background;
    battleSystem->backgroundId = dto->battleBg;
    battleSystem->location = dto->terrain;
    battleSystem->timezone = dto->mapHeaderID;
    battleSystem->unk241C = dto->rulesetMask;
    battleSystem->unk2428 = dto->mapEvolutionMethod;
    battleSystem->metBill = dto->visitedContestHall;
    battleSystem->unk2474_1 = dto->metBebe;
    battleSystem->isFishing = dto->isFishing;
    battleSystem->weather = dto->fieldWeather;
    battleSystem->gameStats = dto->records;
    GF_ASSERT(dto->records != NULL);
    battleSystem->bugContestCaughtMon = dto->bugContestMon;
    for (i = 0; i < 4; i++) {
        battleSystem->trainerId[i] = dto->trainerIDs[i];
        MI_CpuCopy8(&dto->trainer[i], &battleSystem->trainers[i], sizeof(Trainer));
    }
    battleSystem->ctx = BattleContext_New(battleSystem);
    for (i = 0; i < 4; i++) {
        battleSystem->trainerParty[i] = SaveArray_Party_Alloc(HEAP_ID_BATTLE);
        battleSystem->unk248C[i] = dto->unk1CC[i];
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < Party_GetCount(dto->parties[i]); j++) {
            Pokemon *mon = Party_GetMonByIndex(dto->parties[i], j);

            gender = GetMonGender(mon);
            SetMonData(mon, MON_DATA_GENDER, &gender);
        }
    }

    if (battleSystem->battleType & BATTLE_TYPE_LINK) {
        sub_02074E5C(battleSystem);
        selfId = (u8)ov12_0223BFC0(battleSystem);
        ov12_0223A664(battleSystem, dto);
        if (battleSystem->battleType & BATTLE_TYPE_FRONTIER) {
            tbl = ov12_0226C2DC;
            for (i = 0; i < 4; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                j = ov12_02238A68_FindLead(battleSystem->trainerParty[i]);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else if (battleSystem->battleType & BATTLE_TYPE_MULTI) {
            for (i = 0; i < 4; i++) {
                int a = ov12_0223BFCC(battleSystem, selfId);
                int b = ov12_0223BFCC(battleSystem, i);

                ov12_02238A68_AddOpponent(battleSystem, i, ov12_0226C008[a * 4 + b]);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                j = ov12_02238A68_FindLead(battleSystem->trainerParty[i]);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else if (battleSystem->battleType & BATTLE_TYPE_DOUBLES) {
            tbl = ov12_0226BFE0 + selfId * 4;
            for (i = 0; i < 4; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                j = ov12_02238A68_FindLeadDouble(battleSystem, i);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else {
            tbl = ov12_0226BFDC + selfId * 2;
            for (i = 0; i < 2; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 2;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
                j = ov12_02238A68_FindLead(battleSystem->trainerParty[i]);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        }
    } else {
        if (battleSystem->battleType & BATTLE_TYPE_TAG) {
            tbl = ov12_0226C2DC;
            for (i = 0; i < 4; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                for (j = 0; j < BattleSystem_GetPartySize(battleSystem, i); j++) {
                    Pokemon *mon = BattleSystem_GetPartyMon(battleSystem, i, j);

                    if (ov12_02238A68_IsUsable(mon)) {
                        if (i != 2 || firstIdx != j) {
                            break;
                        }
                    }
                }
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
                if (i == 0) {
                    firstIdx = j;
                }
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else if (battleSystem->battleType & BATTLE_TYPE_MULTI) {
            tbl = ov12_0226C2DC;
            for (i = 0; i < 4; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                j = ov12_02238A68_FindLead(battleSystem->trainerParty[i]);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else if (battleSystem->battleType & BATTLE_TYPE_DOUBLES) {
            tbl = ov12_0226C2DC;
            for (i = 0; i < 4; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 4;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
            }
            for (i = 0; i < battleSystem->maxBattlers; i++) {
                j = ov12_02238A68_FindLeadDouble(battleSystem, i);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        } else {
            tbl = ov12_0226BFD8;
            for (i = 0; i < 2; i++) {
                ov12_02238A68_AddOpponent(battleSystem, i, *tbl++);
                ov12_02260EA4(battleSystem, battleSystem->opponentData[i]);
            }
            battleSystem->maxBattlers = 2;
            for (i = 0; i < 4; i++) {
                Party_Copy(dto->parties[i], battleSystem->trainerParty[i]);
                j = ov12_02238A68_FindLead(battleSystem->trainerParty[i]);
                ov12_022582B8(battleSystem, battleSystem->ctx, 2, i, j);
            }
            ov12_02256F28(battleSystem, battleSystem->ctx);
        }
        battleSystem->unk23FC = 1;
    }

    if (battleSystem->battleType & BATTLE_TYPE_PAL_PARK) {
        GetMonData(Party_GetMonByIndex(battleSystem->trainerParty[0], 0), MON_DATA_OT_NAME, battleSystem->trainers[1].name);
    }
    if (battleSystem->battleType & BATTLE_TYPE_TRAINER) {
        if (ov12_022395BC(battleSystem->trainers[1].data.trainerClass) == 1 || ov12_022395BC(battleSystem->trainers[3].data.trainerClass) == 1) {
            for (i = 0; i < Party_GetCount(battleSystem->trainerParty[0]); i++) {
                Pokemon *mon = Party_GetMonByIndex(battleSystem->trainerParty[0], i);

                MonApplyFriendshipMod(mon, 3, battleSystem->location);
                ApplyMonMoodModifier(mon, 2);
            }
            for (i = 0; i < Party_GetCount(battleSystem->trainerParty[2]); i++) {
                Pokemon *mon = Party_GetMonByIndex(battleSystem->trainerParty[2], i);

                MonApplyFriendshipMod(mon, 3, battleSystem->location);
                ApplyMonMoodModifier(mon, 2);
            }
        }
    }

    battleSystem->unk2478 = 0;
    battleSystem->unk2474_2 = 0;
    flag = FALSE;
    for (i = 0; i < battleSystem->maxBattlers; i++) {
        u8 version = PlayerProfile_GetVersion(BattleSystem_GetPlayerProfile(battleSystem, i));

        if (version != GAME_VERSION) {
            flag = TRUE;
        }
        if (version != VERSION_HEARTGOLD && version != VERSION_SOULSILVER) {
            battleSystem->unk2474_2 = 1;
        }
    }
    if (battleSystem->unk23FC != 0) {
        battleSystem->unk2478 = flag;
    } else {
        battleSystem->unk2478 = 0;
    }
}
#endif
