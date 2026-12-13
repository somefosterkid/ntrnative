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

PokemonSprite *sub_02095484(PokemonSpriteManager *param0, int param1, Pokemon *param2, int param3, PokemonSpriteData *pokemonSpriteData, enum HeapID heapID, int param6, int param7, int param8)
{
    PokemonSpriteTemplate v0;
    PokemonSprite *v1;
    int v2, v3, v4;

    Pokemon_BuildSpriteTemplate(&v0, param2, param3);

    v2 = Pokemon_SpriteYOffset(param2, param3);

    if (pokemonSpriteData != NULL) {
        GF_ASSERT(pokemonSpriteData->tiles != NULL);
        CharacterSprite_LoadSpriteFrame0(v0.narcID, v0.character, heapID, pokemonSpriteData->tiles);
        pokemonSpriteData->palette = v0.palette;
        pokemonSpriteData->narcID = v0.narcID;
    }

    v1 = PokemonSpriteManager_CreateSprite(param0, &v0, param6, param7 + v2, param8, param1, NULL, NULL);
    return v1;
}

void sub_020954F0(Contest *contest, enum HeapID heapID, int param2, enum PokemonContestType contestType, enum PokemonContestRank contestRank)
{
    int v0, v1;
    u8 v2 = 0, v3 = 0;
    u16 v4;
    int v5;
    UnkStruct_020954F0 *v6;
    u8 *v7, *v8;

    v6 = LoadMemberFromNARC(NARC_INDEX_CONTEST__DATA__CONTEST_DATA, 1, 0, heapID, 1);
    v5 = NARC_GetMemberSizeByIndexPair(NARC_INDEX_CONTEST__DATA__CONTEST_DATA, 1) / sizeof(UnkStruct_020954F0);
    v7 = Heap_AllocAtEnd(heapID, v5 + 1);
    v8 = Heap_AllocAtEnd(heapID, v5 + 1);

    for (v0 = 0; v0 < v5; v0++) {
        if (contestRank != v6[v0].unk_04_10) {
            continue;
        }

        if (contestType == CONTEST_TYPE_COOL && v6[v0].unk_04_0) {
            if (v6[v0].unk_04_0 > 1) {
                v8[v3++] = v0;
            } else {
                v7[v2++] = v0;
            }
        } else if (contestType == CONTEST_TYPE_BEAUTY && v6[v0].unk_04_2) {
            if (v6[v0].unk_04_2 > 1) {
                v8[v3++] = v0;
            } else {
                v7[v2++] = v0;
            }
        } else if (contestType == CONTEST_TYPE_CUTE && v6[v0].unk_04_4) {
            if (v6[v0].unk_04_4 > 1) {
                v8[v3++] = v0;
            } else {
                v7[v2++] = v0;
            }
        } else if (contestType == CONTEST_TYPE_SMART && v6[v0].unk_04_6) {
            if (v6[v0].unk_04_6 > 1) {
                v8[v3++] = v0;
            } else {
                v7[v2++] = v0;
            }
        } else if (contestType == CONTEST_TYPE_TOUGH && v6[v0].unk_04_8) {
            if (v6[v0].unk_04_8 > 1) {
                v8[v3++] = v0;
            } else {
                v7[v2++] = v0;
            }
        }
    }

    v7[v2] = 0xff;
    v8[v3] = 0xff;

    GF_ASSERT(v2 >= 2);

    for (v0 = 0; v0 < 2; v0++) {
        contest->unk_00.unk_C0[v0] = v6[v7[v0]];
    }

    GF_ASSERT(v3 >= 1);
    v4 = Contest_GetRNGNext(contest) % v3;
    contest->unk_00.unk_C0[2] = v6[v8[v4]];

    {
        UnkStruct_020954F0 v9;

        contest->unk_00.unk_10E = param2;
        v9 = contest->unk_00.unk_C0[param2];
        contest->unk_00.unk_C0[param2] = contest->unk_00.unk_C0[2];
        contest->unk_00.unk_C0[2] = v9;
    }

    Heap_Free(v8);
    Heap_Free(v7);
    Heap_Free(v6);
}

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
