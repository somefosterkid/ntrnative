#include "unk_02094EDC.h"

#include <nitro.h>
#include <string.h>

#include "constants/contests.h"
#include "generated/move_contest_effects.h"
#include "generated/pokemon_contest_ranks.h"
#include "generated/pokemon_contest_types.h"

#include "struct_defs/struct_020951B0.h"
#include "struct_defs/struct_020954F0.h"
#include "struct_defs/struct_020F568C.h"

#include "battle/pokemon_sprite_data.h"
#include "overlay006/struct_ov6_02248BE8.h"

#include "character_sprite.h"
#include "contest.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_text.h"
#include "string_gf.h"
#include "unk_020298BC.h"

#include "res/text/bank/contest_effects.h"
#include "res/text/bank/contest_text.h"

extern const UnkStruct_020F568C Unk_020F568C[CONTEST_EFFECT_MAX];

BOOL sub_02094EDC(Contest *contest);

void sub_02094F04(Contest *contest, enum HeapID heapID, int param2, enum PokemonContestType contestType, enum PokemonContestRank contestRank, int competitionType, BOOL isGameCompleted, BOOL isNatDexObtained);

void sub_020951B0(Contest *contest, enum HeapID heapID);

void sub_02095338(Contest *contest);

void sub_02095380(const UnkStruct_ov6_02248BE8 *param0, Pokemon *mon, enum HeapID heapID)
{
    int i;
    u16 v1;
    u32 personality = sub_02074128(param0->unk_14, param0->unk_20_12, 0);
    Pokemon_InitWith(mon, param0->unk_14, 10, INIT_IVS_RANDOM, TRUE, personality, OTID_NOT_SHINY, 0xf0f0f0f);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        v1 = param0->unk_0C[i];
        Pokemon_SetValue(mon, MON_DATA_MOVE1 + i, &v1);
    }

    MessageLoader *contestOpponentNames = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0xc0, heapID);
    String *monNickname = MessageLoader_GetNewString(contestOpponentNames, param0->unk_16);
    String *monOTName = MessageLoader_GetNewString(contestOpponentNames, param0->unk_18);

    Pokemon_SetValue(mon, 0x76, monNickname);
    Pokemon_SetValue(mon, 0x90, monOTName);

    String_Free(monNickname);
    String_Free(monOTName);
    MessageLoader_Free(contestOpponentNames);

    u8 cool, beauty, cute, smart, tough, sheen;

    cool = param0->cool;
    beauty = param0->beauty;
    cute = param0->cute;
    smart = param0->smart;
    tough = param0->tough;
    sheen = param0->sheen;

    Pokemon_SetValue(mon, MON_DATA_COOL, &cool);
    Pokemon_SetValue(mon, MON_DATA_BEAUTY, &beauty);
    Pokemon_SetValue(mon, MON_DATA_CUTE, &cute);
    Pokemon_SetValue(mon, MON_DATA_SMART, &smart);
    Pokemon_SetValue(mon, MON_DATA_TOUGH, &tough);
    Pokemon_SetValue(mon, MON_DATA_SHEEN, &sheen);
}

PokemonSprite *sub_02095484(PokemonSpriteManager *param0, int param1, Pokemon *param2, int param3, PokemonSpriteData *pokemonSpriteData, enum HeapID heapID, int param6, int param7, int param8);

void sub_020954F0(Contest *contest, enum HeapID heapID, int param2, enum PokemonContestType contestType, enum PokemonContestRank contestRank);

s8 sub_02095734(enum MoveContestEffect contestEffect);

void Contest_LoadTwoLineContestEffectMessages(int moveContestEffectID, u32 *lineOneEffectMessageID, u32 *lineTwoEffectMessageID);

u32 sub_0209577C(int param0);

void sub_02095790(int contestMoveEffect, int param1, u32 *destMessageID, u32 *param3);

u32 Contest_GetContestRankTitleMessageID(enum PokemonContestRank contestRank, int competitionType, BOOL isLinkContest);

u32 Contest_GetRankMessageID(enum PokemonContestRank contestRank);

u32 Contest_GetContestTypeMessageID(enum PokemonContestType contestType);

u32 Contest_GetFullContestTypeMessageID(enum PokemonContestType contestType, int competitionType);

int Contest_ContestantIDToContestantEntryNum(int contestantID);

int Contest_ContestantEntryNumToContestantID(int contestantEntryNum);

BOOL Contest_IsPracticeCompetition(Contest *contest);

int sub_02095928(Contest *contest, int param1);

int sub_0209598C(Contest *contest, int param1);

void SetLockTextWithAutoScroll(BOOL lockTextWithAutoScroll);

void LockTextSpeed();

u32 CalcMonDataRibbon(enum PokemonContestRank contestRank, enum PokemonContestType contestType);

u32 sub_02095A74(enum PokemonContestRank contestRank, BOOL isLinkContest);
