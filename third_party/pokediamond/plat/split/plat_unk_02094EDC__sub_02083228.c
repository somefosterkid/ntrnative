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

void sub_02095380(const UnkStruct_ov6_02248BE8 *param0, Pokemon *mon, enum HeapID heapID);

PokemonSprite *sub_02095484(PokemonSpriteManager *param0, int param1, Pokemon *param2, int param3, PokemonSpriteData *pokemonSpriteData, enum HeapID heapID, int param6, int param7, int param8);

void sub_020954F0(Contest *contest, enum HeapID heapID, int param2, enum PokemonContestType contestType, enum PokemonContestRank contestRank);

s8 sub_02095734(enum MoveContestEffect contestEffect);

void Contest_LoadTwoLineContestEffectMessages(int moveContestEffectID, u32 *lineOneEffectMessageID, u32 *lineTwoEffectMessageID);

u32 sub_0209577C(int param0);

void sub_02095790(int contestMoveEffect, int param1, u32 *destMessageID, u32 *param3);

u32 Contest_GetContestRankTitleMessageID(enum PokemonContestRank contestRank, int competitionType, BOOL isLinkContest)
{
    u32 messageID;

    if (isLinkContest == TRUE) {
        return Contest_Text_Link;
    }

    switch (competitionType) {
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_PRACTICE_ACTING:
        return Contest_Text_Practice;
    }

    switch (contestRank) {
    case CONTEST_RANK_NORMAL:
        messageID = Contest_Text_NormalRank;
        break;
    case CONTEST_RANK_GREAT:
        messageID = Contest_Text_GreatRank;
        break;
    case CONTEST_RANK_ULTRA:
        messageID = Contest_Text_UltraRank;
        break;
    case CONTEST_RANK_MASTER:
    default:
        messageID = Contest_Text_MasterRank;
        break;
    }

    return messageID;
}

u32 Contest_GetRankMessageID(enum PokemonContestRank contestRank)
{
    u32 messageID;

    switch (contestRank) {
    case CONTEST_RANK_NORMAL:
        messageID = Contest_Text_NormalRank;
        break;
    case CONTEST_RANK_GREAT:
        messageID = Contest_Text_GreatRank;
        break;
    case CONTEST_RANK_ULTRA:
        messageID = Contest_Text_UltraRank;
        break;
    case CONTEST_RANK_MASTER:
        messageID = Contest_Text_MasterRank;
        break;
    case CONTEST_RANK_LINK:
    default:
        messageID = Contest_Text_Link;
        break;
    }

    return messageID;
}

u32 Contest_GetContestTypeMessageID(enum PokemonContestType contestType)
{
    return Contest_GetFullContestTypeMessageID(contestType, 2);
}

u32 Contest_GetFullContestTypeMessageID(enum PokemonContestType contestType, int competitionType)
{
    u32 messageID;

    if (competitionType == CONTEST_COMPETITION_PRACTICE_DANCE) {
        return Contest_Text_Contest;
    }

    switch (contestType) {
    case CONTEST_TYPE_COOL:
        messageID = Contest_Text_CoolContest;
        break;
    case CONTEST_TYPE_BEAUTY:
        messageID = Contest_Text_BeautyContest;
        break;
    case CONTEST_TYPE_CUTE:
        messageID = Contest_Text_CuteContest;
        break;
    case CONTEST_TYPE_SMART:
        messageID = Contest_Text_SmartContest;
        break;
    case CONTEST_TYPE_TOUGH:
    default:
        messageID = Contest_Text_ToughContest;
        break;
    }

    return messageID;
}

int Contest_ContestantIDToContestantEntryNum(int contestantID)
{
    return CONTEST_NUM_PARTICIPANTS - contestantID - 1;
}

int Contest_ContestantEntryNumToContestantID(int contestantEntryNum)
{
    return CONTEST_NUM_PARTICIPANTS - contestantEntryNum - 1;
}

BOOL Contest_IsPracticeCompetition(Contest *contest)
{
    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_PRACTICE_ACTING:
        return TRUE;
    }

    return FALSE;
}

int sub_02095928(Contest *contest, int param1);

int sub_0209598C(Contest *contest, int param1);

void SetLockTextWithAutoScroll(BOOL lockTextWithAutoScroll);

void LockTextSpeed();

u32 CalcMonDataRibbon(enum PokemonContestRank contestRank, enum PokemonContestType contestType);

u32 sub_02095A74(enum PokemonContestRank contestRank, BOOL isLinkContest);
