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

BOOL sub_02094EDC(Contest *contest)
{
    if (contest->isLinkContest == FALSE || (contest->isLinkContest == TRUE && contest->unk_00.unk_10C == contest->unk_00.playerContestantID)) {
        return TRUE;
    }

    return FALSE;
}

void sub_02094F04(Contest *contest, enum HeapID heapID, int param2, enum PokemonContestType contestType, enum PokemonContestRank contestRank, int competitionType, BOOL isGameCompleted, BOOL isNatDexObtained)
{
    int v0, v1;
    u8 *v2;
    u8 v3 = 0;
    u16 v4;
    int v5 = 0;
    int v6;
    int v7, isPracticeCompetition;
    UnkStruct_ov6_02248BE8 *v9;
    int v10, v11;
    UnkStruct_ov6_02248BE8 v12;

    isPracticeCompetition = FALSE;
    v7 = FALSE;

    switch (competitionType) {
    case CONTEST_COMPETITION_PRACTICE_VISUAL:
    case CONTEST_COMPETITION_PRACTICE_DANCE:
    case CONTEST_COMPETITION_PRACTICE_ACTING:
        isPracticeCompetition = TRUE;
        break;
    case CONTEST_COMPETITION_VISUAL:
    case CONTEST_COMPETITION_DANCE:
    case CONTEST_COMPETITION_ACTING:
        v7 = TRUE;
        break;
    }

    v9 = LoadMemberFromNARC(NARC_INDEX_CONTEST__DATA__CONTEST_DATA, 0, 0, heapID, 1);
    v6 = NARC_GetMemberSizeByIndexPair(NARC_INDEX_CONTEST__DATA__CONTEST_DATA, 0) / sizeof(UnkStruct_ov6_02248BE8);
    v2 = Heap_AllocAtEnd(heapID, v6 + 1);

    if (isGameCompleted == TRUE && isNatDexObtained == TRUE) {
        v5 = 1;
    }

    for (v0 = 0; v0 < v6; v0++) {
        if (contestRank != v9[v0].unk_20_0) {
            continue;
        }

        if (v5 == 1) {
            if (v9[v0].unk_20_10 == 1) {
                continue;
            }
        } else {
            if ((v9[v0].unk_20_10 == 2) || (v9[v0].unk_20_10 == 3)) {
                continue;
            }
        }

        if (isPracticeCompetition == TRUE) {
            if (v9[v0].unk_20_9 == 0) {
                continue;
            }
        } else if (v7 == 1) {
            if (v9[v0].unk_20_8 == 0) {
                continue;
            }
        } else {
            if ((v9[v0].unk_20_9 == 1) || (v9[v0].unk_20_8 == 1)) {
                continue;
            }
        }

        if (contestType == CONTEST_TYPE_COOL && v9[v0].unk_20_3
            || contestType == CONTEST_TYPE_BEAUTY && v9[v0].unk_20_4
            || contestType == CONTEST_TYPE_CUTE && v9[v0].unk_20_5
            || contestType == CONTEST_TYPE_SMART && v9[v0].unk_20_6
            || contestType == CONTEST_TYPE_TOUGH && v9[v0].unk_20_7) {
            v2[v3++] = v0;
        }
    }

    v2[v3] = 0xff;

    if (v7 == 0) {
        GF_ASSERT(v3 >= param2);

        v10 = 0;

        for (v0 = 0; v0 < v3; v0++) {
            if (v9[v2[v0]].unk_20_10 == 3) {
                v10++;
            }
        }

        if (v10 > 0) {
            v11 = Contest_GetRNGNext(contest) % v10;

            for (v0 = 0; v0 < v3; v0++) {
                if (v9[v2[v0]].unk_20_10 == 3) {
                    if (v11 == 0) {
                        v12 = v9[v2[v0]];
                        break;
                    } else {
                        v11--;
                    }
                }
            }
        }

        for (v0 = 4 - param2; v0 < 4; v0++) {
            v4 = Contest_GetRNGNext(contest) % v3;

            if (v9[v2[v4]].unk_20_10 == 3) {
                v0--;
                continue;
            }

            contest->unk_00.unk_10[v0] = v9[v2[v4]];

            for (v1 = v4; v2[v1] != 0xff; v1++) {
                v2[v1] = v2[v1 + 1];
            }

            v3--;
        }

        if (v10 > 0) {
            v4 = 4 - param2;
            v4 += Contest_GetRNGNext(contest) % param2;
            contest->unk_00.unk_10[v4] = v12;
        }
    } else {
        GF_ASSERT(v3 >= 4);

        for (v0 = 0; v0 < 4; v0++) {
            contest->unk_00.unk_10[v0] = v9[v2[v0]];
        }
    }

    Heap_Free(v2);
    Heap_Free(v9);
}

void sub_020951B0(Contest *contest, enum HeapID heapID)
{
    int i, v1;
    UnkStruct_020951B0 *v2;
    UnkStruct_020951B0 *v3;
    int v4;
    int v5;

    v2 = LoadMemberFromNARC(NARC_INDEX_CONTEST__DATA__CONTEST_DATA, 2, FALSE, heapID, TRUE);

    switch (contest->unk_00.competitionType) {
    case CONTEST_COMPETITION_VISUAL:
    case CONTEST_COMPETITION_DANCE:
    case CONTEST_COMPETITION_ACTING:
        v4 = 0;
        break;
    default:
        v4 = contest->unk_00.connectionCount;
        break;
    }

    for (i = v4; i < CONTEST_NUM_PARTICIPANTS; i++) {
        switch (contest->unk_00.unk_112) {
        case 0:
            v5 = contest->unk_00.unk_10[i].unk_22;
            break;
        case 1:
            v5 = contest->unk_00.unk_10[i].unk_23;
            break;
        case 2:
            v5 = contest->unk_00.unk_10[i].unk_24;
            break;
        case 3:
            v5 = contest->unk_00.unk_10[i].unk_25;
            break;
        case 4:
            v5 = contest->unk_00.unk_10[i].unk_26;
            break;
        case 5:
            v5 = contest->unk_00.unk_10[i].unk_27;
            break;
        case 6:
            v5 = contest->unk_00.unk_10[i].unk_28;
            break;
        case 7:
            v5 = contest->unk_00.unk_10[i].unk_29;
            break;
        case 8:
            v5 = contest->unk_00.unk_10[i].unk_2A;
            break;
        case 9:
            v5 = contest->unk_00.unk_10[i].unk_2B;
            break;
        case 10:
            v5 = contest->unk_00.unk_10[i].unk_2C;
            break;
        case 11:
            v5 = contest->unk_00.unk_10[i].unk_2D;
            break;
        default:
            GF_ASSERT(FALSE);
            v5 = 0;
            break;
        }

        v3 = &v2[v5];

        sub_0202A25C(contest->unk_00.unk_E8[i]);
        sub_0202A3B0(contest->unk_00.unk_E8[i], contest->unk_00.contestMons[i], v3->unk_51);

        for (v1 = 0; v1 < v3->unk_50; v1++) {
            sub_0202A3EC(contest->unk_00.unk_E8[i], v1, v3->unk_00[v1].unk_00, v3->unk_00[v1].unk_01, v3->unk_00[v1].unk_02, v3->unk_00[v1].unk_03);
        }

        sub_0202A35C(contest->unk_00.unk_E8[i], v3->unk_52);
        sub_0202A378(contest->unk_00.unk_E8[i], contest->unk_00.contestRank);
    }

    Heap_Free(v2);
}

void sub_02095338(Contest *contest)
{
    int i;

    for (i = 0; i < CONTEST_NUM_PARTICIPANTS; i++) {
        sub_0202A25C(contest->unk_00.unk_E8[i]);
        sub_0202A3B0(contest->unk_00.unk_E8[i], contest->unk_00.contestMons[i], -1);
        sub_0202A35C(contest->unk_00.unk_E8[i], 0);
        sub_0202A378(contest->unk_00.unk_E8[i], contest->unk_00.contestRank);
    }
}

void sub_02095380(const UnkStruct_ov6_02248BE8 *param0, Pokemon *mon, enum HeapID heapID);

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
