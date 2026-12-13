#include "overlay005/size_contest.h"

#include <nitro.h>
#include <string.h>

#include "constants/string.h"
#include "generated/size_contest_results.h"

#include "field/field_system.h"

#include "party.h"
#include "pokedex_heightweight.h"
#include "pokemon.h"
#include "script_manager.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_vars.h"
#include "tv_segment.h"
#include "vars_flags.h"

#define MM_TO_TENTH_OF_INCH(length) (((length * 1000) / 254 + 5) / 10)

u8 GetApproxIntervalIdx(u16 sizeFactor);

/*
 * Used to approximate a normal distribution from an uniformly distributed u16
 * variable through a piecewise approximation of the inverse error function (erf^-1)
 * from 0..65535 into 290...1725
 */
typedef struct NormalApproxIntervalParams {
    u16 base;
    u16 divisor;
    u16 intervalStart;
    u16 unused_06;
} NormalApproxIntervalParams;

// clang-format off
extern const NormalApproxIntervalParams sUniformToNormalIntervals[16];
// clang-format on

// Calculates the erf^-1 approximation.
// Using u64 is required for matching.
static inline u64 CalcMultFromSizeFactor(u16 sizeFactor)
{
    u8 approxPieceIdx = GetApproxIntervalIdx(sizeFactor);
    u64 base = sUniformToNormalIntervals[approxPieceIdx].base;
    u64 div = sUniformToNormalIntervals[approxPieceIdx].divisor;
    u64 start = sUniformToNormalIntervals[approxPieceIdx].intervalStart;
    return base + (sizeFactor - start) / div;
}

int CalcSizeFactor(Pokemon *mon)
{
    u16 personnalityLow = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL) & 0xffff;
    u16 hpIV = Pokemon_GetValue(mon, MON_DATA_HP_IV, NULL) & 0xf;
    u16 atkIV = Pokemon_GetValue(mon, MON_DATA_ATK_IV, NULL) & 0xf;
    u16 defIV = Pokemon_GetValue(mon, MON_DATA_DEF_IV, NULL) & 0xf;
    u16 speedIV = Pokemon_GetValue(mon, MON_DATA_SPEED_IV, NULL) & 0xf;
    u16 spAtkIV = Pokemon_GetValue(mon, MON_DATA_SPATK_IV, NULL) & 0xf;
    u16 spDefIV = Pokemon_GetValue(mon, MON_DATA_SPDEF_IV, NULL) & 0xf;
    u16 high = ((atkIV ^ defIV) * hpIV) ^ (personnalityLow & 0xff);
    u16 low = ((spAtkIV ^ spDefIV) * speedIV) ^ (personnalityLow >> 8);

    return high * 256 + low;
}

u8 GetApproxIntervalIdx(u16 sizeFactor)
{
    u8 i;

    for (i = 1; i < NELEMS(sUniformToNormalIntervals) - 1; i++) {
        if (sizeFactor < sUniformToNormalIntervals[i].intervalStart) {
            return i - 1;
        }
    }

    return i;
}

u32 CalcMillimeterSize(u16 species, u16 sizeFactor);

u8 SizeContest_CalcResultForPartyMon(FieldSystem *fieldSystem, u16 partySlot);

void SizeContest_UpdateRecordFromPartyMon(FieldSystem *fieldSystem, u16 partySlot);

void SetStrTemplateMonSizeParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 species, vu16 sizeFactor);

void SizeContest_SetRecordSizeStrParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 species);

void SizeContest_SetPartyMonSizeStrParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 partySlot);
