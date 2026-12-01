#ifndef POKEHEARTGOLD_GTS_PLAYER_DATA_H
#define POKEHEARTGOLD_GTS_PLAYER_DATA_H

#include "global.h"

struct JournalEntry;
struct SaveWiFiHistory;
struct GlobalTrade;
struct PokemonStorageSystem;
struct SysInfo;
struct Party;
struct Pokedex;
struct WiFiList;
struct PlayerProfile;
struct SaveData;
struct Options;
struct GameStats;

typedef struct GTSPlayerData {
    struct GlobalTrade *globalTrade;
    struct SysInfo *systemData;
    struct Party *party;
    struct PokemonStorageSystem *pcBoxes;
    struct Pokedex *pokedex;
    struct WiFiList *wiFiList;
    struct SaveWiFiHistory *wiFiHistory;
    struct PlayerProfile *trainerInfo;
    struct SaveData *saveData;
    struct Options *options;
    struct GameStats *records;
    struct JournalEntry *journalEntry;
    int natDexEnabled;
    int dwcProfileId;
    int unk_38; // layout read from the raw offsets: 0x30 is read as the s32 natDexEnabled, 0x34 as the DWC profile id
    int unk_3C;
    int unk_40;
} GTSPlayerData;

#endif // POKEHEARTGOLD_GTS_PLAYER_DATA_H
