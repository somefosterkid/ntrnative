#ifndef POKEHEARTGOLD_TV_BROADCAST_H
#define POKEHEARTGOLD_TV_BROADCAST_H

#include "global.h"

typedef struct {
    u8 unk_00;
    u8 padding_01;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 hasNickname;
    u16 nickname[10 + 1];
    u8 nature;
    u8 unk_1F;
    u8 unk_20;
    u8 padding_21;
    u16 unk_22;
} UnkStruct_0202E7E4;

typedef struct {
    u8 unk_00;
    u8 unk_01;
} UnkStruct_0202E7F0;

typedef struct {
    u8 unk_00;
    u8 win;
    u16 winStreak;
} UnkStruct_0202E7FC;

typedef struct {
    u8 dummy;
    u8 padding_01;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 numPokemonCaught;
} UnkStruct_0202E808;

typedef struct {
    u8 unk_00;
    u8 padding_01;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 hasNickname;
    u16 nickname[10 + 1];
} UnkStruct_0202E810;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 gender;
    u8 language;
    u8 unk_04;
    u8 padding_05;
    u16 unk_06[8];
} UnkStruct_0202E81C;

typedef struct {
    u8 dummy;
    u8 padding_01[3];
    u32 battlePoints;
} TVBroadcast_BattlePointData;

typedef struct {
    u8 dummy;
    u8 padding_01;
    u16 tradedCount;
} TVBroadcast_GTSData;

typedef struct TVSegment_ContestHall_ShowcasedPokemon {
    u8 unk_00;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 contestRank;
    u8 contestType;
    u8 contestPlacement;
} TVSegment_ContestHall_ShowcasedPokemon;

typedef struct TVSegmentInstance {
    u8 segmentID;
    u8 timesPlayed;
    u32 timestamp;
    u8 segment[40];
} TVSegmentInstance;

typedef struct TVWifiEpisode {
    u32 trainerID;
    u8 gender;
    u8 gameVersion;
    u8 language;
    u16 name[8];
    TVSegmentInstance details;
} TVWifiEpisode;

typedef struct TVBroadcast {
    u8 playedSegments[4];
    int timeSlotMinutesRemaining;
    u8 programFinished;
    TVSegmentInstance unk_0C[4];
    TVSegmentInstance unk_CC[4];
    TVSegmentInstance unk_18C[4];
    TVWifiEpisode unk_24C[16];
    TVWifiEpisode unk_6CC[8];
    TVWifiEpisode unk_90C[8];
    TVSegment_ContestHall_ShowcasedPokemon showcasedPokemon;
    UnkStruct_0202E7E4 unk_B56;
    UnkStruct_0202E7F0 unk_B7A;
    UnkStruct_0202E7FC unk_B7C;
    UnkStruct_0202E808 safariGame;
    UnkStruct_0202E810 unk_B88;
    UnkStruct_0202E81C unk_BA6;
    TVBroadcast_BattlePointData battlePointData;
    TVBroadcast_GTSData gtsData;
} TVBroadcast;

#endif //POKEHEARTGOLD_TV_BROADCAST_H
