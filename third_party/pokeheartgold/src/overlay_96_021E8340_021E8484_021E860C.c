#include "global.h"

#include "math_util.h"

void _s32_div_f(u16, u32);

void ov96_021E860C(u32 param_1, s8 param_2, s32 param_3, u8 *param_4);

void ov96_021E860C(u32 param_1, s8 param_2, s32 param_3, u8 *param_4) {
    u8 cVar1;
    u16 uVar2;
    u32 uVar3;
    u32 remainder;
    u32 remainder_00;
    u32 uVar4;
    u8 acStack_38[5];
    u8 acStack_33[27];
    uVar3 = 0;
    do {
        param_4[uVar3] = 0;
        uVar3 = (uVar3 + 1) & 0xff;
    } while (uVar3 < 3);
    uVar4 = 0;
    if (param_2 == 10) {
        uVar3 = 0x19;
        do {
            acStack_33[uVar4] = (s8)uVar4;
            uVar4 = (uVar4 + 1) & 0xff;
        } while (uVar4 < 0x19);
        uVar4 = 0;
        if (uVar4 < param_1) {
            do {
                uVar2 = LCRandom();
                remainder = ((s32)uVar2) % ((s32)uVar3);
                cVar1 = acStack_33[remainder & 0xff];
                param_4[uVar4] = cVar1;
                param_4[uVar4] = cVar1 + 0x19;
                uVar3 = (uVar3 - 1) & 0xff;
                acStack_33[remainder & 0xff] = acStack_33[uVar3];
                uVar4 = (uVar4 + 1) & 0xff;
            } while (uVar4 < param_1);
        }
    } else {
        uVar3 = 5;
        do {
            acStack_38[uVar4] = (s8)uVar4;
            uVar4 = (uVar4 + 1) & 0xff;
        } while (uVar4 < 5);
        uVar4 = 0;
        if (uVar4 < param_1) {
            do {
                uVar2 = LCRandom();
                remainder_00 = ((s32)uVar2) % ((s32)uVar3);
                cVar1 = acStack_38[remainder_00 & 0xff];
                param_4[uVar4] = cVar1;
                param_4[uVar4] = cVar1 + (((s8)param_2) * 5);
                uVar3 = (uVar3 - 1) & 0xff;
                acStack_38[remainder_00 & 0xff] = acStack_38[uVar3];
                uVar4 = (uVar4 + 1) & 0xff;
            } while (uVar4 < param_1);
        }
    }
    if ((param_3 != 0) && (uVar3 = 0, uVar3 < param_1)) {
        do {
            param_4[uVar3] = (param_4[uVar3]) + 0x32;
            uVar3 = (uVar3 + 1) & 0xff;
        } while (uVar3 < param_1);
    }
    uVar3 = 0;
    if (uVar3 < param_1) {
        do {
            param_4[uVar3] = (param_4[uVar3]) + 1;
            uVar3 = (uVar3 + 1) & 0xff;
        } while (uVar3 < param_1);
    }
    return;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "constants/heap.h"

#include "error_handling.h"
#include "filesystem.h"
#include "filesystem_files_def.h"
#include "msgdata.h"
#include "player_data.h"
#include "pm_string.h"
#include "pokeathlon/pokeathlon.h"
#include "pokemon.h"
#include "string_util.h"

u32 ov96_021E679C(s32 arg0, s32 arg1);

// Fills the last (4 - arg1) participants: course mon ids from ov96_021E860C, the three team species,
// player name, gender type, performance stats and species name of each.
void ov96_021E8484(PokeathlonCourseData *param_1, s32 param_2) {
    MsgData *msgData;
    NARC *perfNarc;
    NARC *teamNarc;
    String *str;
    PokeathlonParticipantData *part;
    PokeathlonMonEntry *mon;
    PlayerProfile *profile;
    PokeathlonMonPerf perf;
    u8 ids[3];
    u16 team[4]; // species[3], u8 name msg id at +6
    s32 i;
    s32 j;
    s32 k;
    u8 type;

    msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, 0x136, PokeathlonCourse_GetHeapID(param_1));
    i = 4 - param_2;
    ov96_021E860C(param_2, param_1->args->filler_A[2], param_1->args->field_F, ids);
    perfNarc = NARC_New(NARC_poketool_personal_performance, PokeathlonCourse_GetHeapID(param_1));
    teamNarc = NARC_New(NARC_a_2_5_8, PokeathlonCourse_GetHeapID(param_1));
    for (j = 0; i < 4; i++, j++) {
        part = PokeathlonCourse_GetParticipantData(param_1, i);
        part->courseMonsId = ids[j];
        if (part->courseMonsId == 0) {
            GF_AssertFail();
        }
        NARC_ReadWholeMember(teamNarc, part->courseMonsId - 1, team);
        str = NewString_ReadMsgData(msgData, ((u8 *)team)[6]);
        profile = PokeathlonCourse_GetPlayerProfileFromData(param_1, i);
        Save_Profile_PlayerName_Set(profile, String_cstr(str));
        String_Delete(str);
        mon = part->mons;
        for (k = 0; k < 3; k++, mon++) {
            mon->species = team[k];
            mon->unk_2 = 0;
            mon->unk_10 = 0;
            mon->unk_4 = 0;
            switch ((u8)GetMonBaseStat(mon->species, BASE_GENDER_RATIO)) {
            case 0:
                type = 0;
                break;
            case 254:
                type = 1;
                break;
            case 255:
                type = 2;
                break;
            default:
                type = 0;
                break;
            }
            mon->unk_11 = type;
            NARC_ReadWholeMember(perfNarc, ov96_021E679C(mon->species, 0), &perf);
            mon->kinds.statIdx[0] = perf.unk_0[0];
            mon->kinds.statIdx[1] = perf.unk_0[1];
            mon->kinds.statIdx[2] = perf.unk_0[2];
            mon->kinds.statIdx[3] = perf.unk_0[3];
            mon->kinds.statIdx[4] = perf.unk_0[4];
            str = GetSpeciesName(team[k], PokeathlonCourse_GetHeapID(param_1));
            CopyU16StringArrayN(mon->name, String_cstr(str), 11);
            String_Delete(str);
        }
    }
    NARC_Delete(teamNarc);
    NARC_Delete(perfNarc);
    DestroyMsgData(msgData);
}
#endif
