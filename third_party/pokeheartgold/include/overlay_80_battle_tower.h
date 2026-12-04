#ifndef POKEHEARTGOLD_OVERLAY_80_BATTLE_TOWER_H
#define POKEHEARTGOLD_OVERLAY_80_BATTLE_TOWER_H

#include "global.h"
#include "constants/heap.h"
#include "location_def.h"
#include "overlay_12_field_battle_dto.h"
#include "overlay_80_frontier_opponent.h"
#include "save_frontier.h"

// Battle Tower challenge work: allocated by FrontierFieldSystem_New (FieldSystem.frontierFsys), also the
// Frontier_GetData object of the overlay 80 tower scripts.
typedef struct BattleTower {
    int sentinel;
    enum HeapID heapID;
    u32 rng;
    u8 nextOpponentNum;
    u8 currentBattle;
    u8 partySize;
    u8 challengeMode;
    u8 defeatedSevenTrainers : 1;
    u8 beatPalmer : 2;
    u8 isRetiring : 1;
    u8 ribbonsEarned : 1;
    u8 partnerID : 3;
    u8 playerGender;
    u8 partnerGender;
    u16 linkAllyRound; // takes precedence over roomNum in link mode if it is higher
    u16 linkAllyMonSpecies[2];
    u16 startingStreak;
    u16 roomNum;
    u32 victoryRecord;
    u16 unk_24;
    u16 unk_26;
    u16 unk_28;
    u8 partySlots[4];
    u16 selectedSpecies[4];
    u16 selectedItems[4];
    u16 trainerIDs[7 * 2];
    Location unused;
    BattleTowerSave *towerSave;
    WifiBattleTowerRecord *wifiRecord;
    FrontierOpponent opponents[2];
    FrontierOpponent partners[5];
    BattleTowerPartnerData partnerData[5];
    u8 partnerConflicts[5];
    u16 commPayload[35];
    u16 commBuffer[35];
    int wonBattle;
    FieldBattleDTO *dto;
    u8 msgsReceived;
    u8 unk_8D5;
    u8 unk_8D6;
    u8 unused2;
    u16 unk_8D8;
    u16 unk_8DA;
} BattleTower;

#endif // POKEHEARTGOLD_OVERLAY_80_BATTLE_TOWER_H
