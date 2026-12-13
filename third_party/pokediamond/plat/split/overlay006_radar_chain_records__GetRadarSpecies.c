#include "pch/global_pch.h"
#define GetRadarMon sub_0205E098
#include "overlay006/radar_chain_records.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/radar_chain_records.h"

#include "field/field_system.h"

#include "pokeradar.h"
#include "special_encounter.h"

void SortChainRecords(RadarChainRecords *param0, ChainRecord **param1);

int RadarChainRecords_GetNumFilledSlots(FieldSystem *fieldSystem);

int RadarChainRecords_GetSpecies(FieldSystem *fieldSystem, const u8 slot);

int RadarChainRecords_GetChainCount(FieldSystem *fieldSystem, const u8 slot);

int RadarChainRecords_GetActiveChain(FieldSystem *fieldSystem);

int GetRadarSpecies(FieldSystem *fieldSystem)
{
    int species, level;

    GetRadarMon(fieldSystem->chain, &species, &level);
    return species;
}

void RadarChainRecords_SortSavedRecords(RadarChainRecords *recordsData);

// Sorts RadarChainRecords data in descending order.
void SortChainRecords(RadarChainRecords *data, ChainRecord **sorted);
