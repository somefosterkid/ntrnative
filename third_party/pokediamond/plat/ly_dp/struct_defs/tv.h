#ifndef POKEPLATINUM_STRUCT_DEF_TV_H
#define POKEPLATINUM_STRUCT_DEF_TV_H

/* ly_dp layer of include/struct_defs/tv.h: Diamond/Pearl TVBroadcast save block (0xB88 bytes) */

#include "constants/tv_broadcast.h"

#include "struct_defs/struct_0202E7E4.h"
#include "struct_defs/struct_0202E7F0.h"
#include "struct_defs/struct_0202E7FC.h"
#include "struct_defs/struct_0202E808.h"
#include "struct_defs/struct_0202E810.h"
#include "struct_defs/struct_0202E81C.h"
#include "struct_defs/struct_0202E828.h"
#include "struct_defs/struct_0202E834.h"
#include "struct_defs/tv_segment_contest_hall_showcased_pokemon.h"

#include "charcode.h"

#define TV_BROADCAST_MAX_PLAYED_SEGMENTS 4

typedef struct TVSegmentInstance {
    u8 segmentID;
    u8 timesPlayed;
    u32 timestamp;
    u8 segment[40];
} TVSegmentInstance;

typedef struct TVEpisode {
    u8 segmentID;
    u8 gameVersion;
    u8 language;
    u8 gender;
    charcode_t name[8];
    TVSegmentInstance *details;
} TVEpisode;

typedef struct TVWifiEpisode {
    u32 trainerID;
    u8 gender;
    u8 gameVersion;
    u8 language;
    u16 name[8];
    TVSegmentInstance details;
} TVWifiEpisode;

typedef struct TVBroadcast {
    u8 playedSegments[TV_BROADCAST_MAX_PLAYED_SEGMENTS];
    int timeSlotMinutesRemaining;
    u8 programFinished;
    TVSegmentInstance unk_0C[4];
    TVSegmentInstance unk_C4[4];
    TVSegmentInstance unk_17C[4];
    TVWifiEpisode unk_234[16];
    TVWifiEpisode unk_684[8];
    TVWifiEpisode unk_8AC[8];
    TVSegment_ContestHall_ShowcasedPokemon showcasedPokemon;
    UnkStruct_0202E7E4 unk_ADE;
    UnkStruct_0202E7F0 unk_B02;
    UnkStruct_0202E7FC unk_B04;
    UnkStruct_0202E808 safariGame;
    /* D/P ends here (0xB88 bytes): no unk_B10, unk_B2E, battlePointData, gtsData (Platinum 0xBC8) */
} TVBroadcast;

#endif // POKEPLATINUM_STRUCT_DEF_TV_H
