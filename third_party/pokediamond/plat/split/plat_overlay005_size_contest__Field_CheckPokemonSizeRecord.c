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

int CalcSizeFactor(Pokemon *mon);

u8 GetApproxIntervalIdx(u16 sizeFactor);

u32 CalcMillimeterSize(u16 species, u16 sizeFactor);

u8 SizeContest_CalcResultForPartyMon(FieldSystem *fieldSystem, u16 partySlot)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partySlot);
    u16 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    vu16 sizeFactor = CalcSizeFactor(mon);
    u32 newSize = CalcMillimeterSize(species, sizeFactor);
    vu16 recordSizeFactor = SystemVars_GetSizeContestRecord(SaveData_GetVarsFlags(fieldSystem->saveData));
    u32 recordSize = CalcMillimeterSize(species, recordSizeFactor);

    u32 newSizeInches = MM_TO_TENTH_OF_INCH(newSize);
    u32 recordSizeInches = MM_TO_TENTH_OF_INCH(recordSize);

    if (newSizeInches == recordSizeInches) {
        return SIZE_CONTEST_SAME_SIZE;
    } else {
        if (newSizeInches > recordSizeInches) {
            TVSegment_Save_RecordsPokemonSize(fieldSystem, newSize, mon);
            return SIZE_CONTEST_LARGER;
        } else {
            return SIZE_CONTEST_SMALLER;
        }
    }
}

void SizeContest_UpdateRecordFromPartyMon(FieldSystem *fieldSystem, u16 partySlot)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partySlot);
    vu16 sizeFactor = CalcSizeFactor(mon);

    SystemVars_SetSizeContestRecord(SaveData_GetVarsFlags(fieldSystem->saveData), sizeFactor);
}

void SetStrTemplateMonSizeParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 species, vu16 sizeFactor)
{
    StringTemplate **strTemplate = FieldSystem_GetScriptMemberPtr(fieldSystem, SCRIPT_MANAGER_STR_TEMPLATE);

    u32 size = CalcMillimeterSize(species, sizeFactor);
    size = MM_TO_TENTH_OF_INCH(size);

    StringTemplate_SetNumber(*strTemplate, intPartIdx, size / 10, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(*strTemplate, fracPartIdx, size % 10, 1, PADDING_MODE_NONE, CHARSET_MODE_EN);
}

void SizeContest_SetRecordSizeStrParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 species)
{
    vu16 recordSizeFactor = SystemVars_GetSizeContestRecord(SaveData_GetVarsFlags(fieldSystem->saveData));
    SetStrTemplateMonSizeParams(fieldSystem, intPartIdx, fracPartIdx, species, recordSizeFactor);
}

void SizeContest_SetPartyMonSizeStrParams(FieldSystem *fieldSystem, u8 intPartIdx, u8 fracPartIdx, u16 partySlot)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), partySlot);
    u16 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    vu16 sizeFactor = CalcSizeFactor(mon);

    SetStrTemplateMonSizeParams(fieldSystem, intPartIdx, fracPartIdx, species, sizeFactor);
}
