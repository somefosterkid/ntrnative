// D/P layout layer (METHOD.md "D/P layout layer"): Platinum's PlayerMonContestDTO without the isGameCompleted/isNatDexObtained/monPartySlot bytes and chatotCry,
// with the D/P fashion save data where Platinum has ImageClips (sub_02080C60 builds it at sp+4: type/rank/competition bytes, mon +8, name +0xC, profile +0x10, fashion +0x14, options +0x18).
#ifndef POKEPLATINUM_CONTEST_PLAYER_MON_DTO_H
#define POKEPLATINUM_CONTEST_PLAYER_MON_DTO_H

#include "struct_defs/image_clips.h"

#include "game_options.h"
#include "pokemon.h"
#include "savedata.h"
#include "string_gf.h"
#include "trainer_info.h"

typedef struct PlayerMonContestDTO {
    u8 contestType;
    u8 contestRank;
    u8 competitionType;
    u8 padding_03[5];
    Pokemon *mon;
    const String *trainerName;
    const TrainerInfo *trainerInfo;
    ImageClips *imageClips;
    const Options *options;
} PlayerMonContestDTO;

#ifndef __LP64__ // D/P offsets (DS ABI only)
typedef char PlayerMonContestDTO_DPSize[(sizeof(PlayerMonContestDTO) == 0x1C) ? 1 : -1];
#endif

#endif // POKEPLATINUM_CONTEST_PLAYER_MON_DTO_H
