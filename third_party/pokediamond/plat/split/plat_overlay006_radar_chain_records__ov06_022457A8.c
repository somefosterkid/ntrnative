#include "overlay006/radar_chain_records.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/radar_chain_records.h"

#include "field/field_system.h"

#include "pokeradar.h"
#include "special_encounter.h"

void SortChainRecords(RadarChainRecords *param0, ChainRecord **param1);

int RadarChainRecords_GetNumFilledSlots(FieldSystem *fieldSystem)
{
    int i;
    int filledSlots;
    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));

    filledSlots = 0;

    for (i = 0; i < NUM_RADAR_RECORDS; i++) {
        if (recordsData->records[0].chainCount) {
            filledSlots++;
        }
    }

    return filledSlots;
}

int RadarChainRecords_GetSpecies(FieldSystem *fieldSystem, const u8 slot)
{
    RadarChainRecords *recordsData;
    ChainRecord *records[NUM_RADAR_RECORDS];

    GF_ASSERT(slot < NUM_RADAR_RECORDS);

    recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    SortChainRecords(recordsData, records);

    return records[slot]->species;
}

int RadarChainRecords_GetChainCount(FieldSystem *fieldSystem, const u8 slot)
{
    RadarChainRecords *recordsData;
    ChainRecord *records[NUM_RADAR_RECORDS];

    GF_ASSERT(slot < NUM_RADAR_RECORDS);
    recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));

    SortChainRecords(recordsData, records);
    return records[slot]->chainCount;
}

int RadarChainRecords_GetActiveChain(FieldSystem *fieldSystem)
{
    return GetChainCount(fieldSystem);
}

int GetRadarSpecies(FieldSystem *fieldSystem);

void RadarChainRecords_SortSavedRecords(RadarChainRecords *recordsData);

// Sorts RadarChainRecords data in descending order.
void SortChainRecords(RadarChainRecords *data, ChainRecord **sorted);
