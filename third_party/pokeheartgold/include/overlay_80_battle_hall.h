#ifndef POKEHEARTGOLD_OVERLAY_80_BATTLE_HALL_H
#define POKEHEARTGOLD_OVERLAY_80_BATTLE_HALL_H

#include "global.h"

#include "frontier_pokemon.h"
#include "overlay_80_frontier_opponent.h"
#include "save_frontier.h"

struct FieldBattleDTO;
struct Party;
struct Pokemon;
struct SaveData;


// The Battle Hall run state (DS size 0xD98), shared by all of overlay 80's Battle Hall code.
typedef struct BattleHall {
    int unused;
    u8 challengeType;
    u8 currentBattle;
    u8 saveStreak;
    u8 opponentsLevel;
    u16 currentStreak;
    u16 currentRound;
    fx32 playerLevelSqrt;
    u32 unk_10;
    int wonBattle;
    u16 trainerIDs[10 * 2];
    FrontierOpponent opponents[2];
    u8 partySlots[2];
    struct Party *party;
    u16 monIndices[10 * 2];
    FrontierPokemon opponentMons[10 * 2];
    u16 unk_6F0;
    u16 selectedTypeIdx2;
    u8 selectedType;
    u8 selectedTypeIdx;
    BattleHallSave *hallSave;
    struct SaveData *saveData;
    struct FieldBattleDTO *dto;
    u8 typeRanks[4][9];
    u16 heldItems[2];
    u16 commBuffer[44];
    u8 commHugeBuffer[512];
    u8 unk_984[2][512];
    u16 unk_D84[2];
    u8 unk_D88;
    struct Pokemon *partnersMon;
    u8 msgsReceived;
    u32 unk_D94;
} BattleHall;

#endif
