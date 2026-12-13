#include "pokeradar.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"

#include "struct_defs/radar_chain_records.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F2D20.h"
#include "overlay006/radar_chain_records.h"

#include "bag.h"
#include "field_bgm.h"
#include "field_task.h"
#include "gfx_box_test.h"
#include "heap.h"
#include "inlines.h"
#include "map_matrix.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "scrcmd.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "special_encounter.h"
#include "terrain_collision_manager.h"

typedef struct {
    int x;
    int z;
    int shakeType;
    BOOL active;
    BOOL continueChain;
    BOOL shiny;
    OverworldAnimManager *unk_18;
    VecFx32 position;
} GrassPatch;

typedef struct RadarChain {
    int shakeType;
    int count;
    int species;
    int level;
    BOOL active;
    BOOL unk_14;
    BOOL unk_18;
    GrassPatch patch[NUM_GRASS_PATCHES];
    GFXTestBox grassPatchVolume;
    u8 unk_D0;
} RadarChain;

BOOL CheckTileIsGrass(FieldSystem *fieldSystem, const fx32 param1, const int param2, const int param3, const u8 param4, const u8 param5, GrassPatch *patch);
BOOL PlayerStandingInPatch(const RadarChain *chain, const int x, const int z, u8 *patchMatch);
void TryReplaceLowestChainRecord(FieldSystem *fieldSystem, RadarChain *chain);
u8 GetLowestChainRecordSlot(FieldSystem *fieldSystem);
BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult);
BOOL CheckPatchShiny(const int param0);
void IncWithCap(int *param0);

RadarChain *RadarChain_Init(const enum HeapID heapID);

void RadarChain_Free(RadarChain *chain);

void RadarChain_Clear(RadarChain *chain);

BOOL RadarSpawnPatches(FieldSystem *fieldSystem, const int param1, const int param2, RadarChain *chain);

void SetupGrassPatches(FieldSystem *fieldSystem, const int param1, RadarChain *chain);

void FieldSystem_CreateShakingRadarPatches(FieldSystem *fieldSystem, RadarChain *chain);

BOOL sub_02069690(RadarChain *chain);

BOOL PokeRadar_ShouldDoRadarEncounter(const int playerX, const int playerZ, FieldSystem *fieldSystem, RadarChain *chain, int *shake, BOOL *preserveChain, BOOL *isShiny);

void SetRadarMon(RadarChain *chain, const int species, const int level);

void GetRadarMon(RadarChain *chain, int *species, int *level);

const BOOL sub_02069798(const RadarChain *chain);

void PokeRadar_ClearIfAllOutOfView(FieldSystem *fieldSystem);

BOOL GetRadarChainActive(const RadarChain *chain);

BOOL CheckTileIsGrass(FieldSystem *fieldSystem, const fx32 param1, const int param2, const int param3, const u8 param4, const u8 param5, GrassPatch *patch);

// Checks if the player is standing in any of the shaking patches.
BOOL PlayerStandingInPatch(const RadarChain *chain, const int x, const int z, u8 *patchMatch)
{
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        if (chain->patch[patchRing].active) {
            if ((chain->patch[patchRing].x == x) && (chain->patch[patchRing].z == z)) {
                *patchMatch = patchRing;
                return TRUE;
            }
        }
    }
    return FALSE;
}

void TryReplaceLowestChainRecord(FieldSystem *fieldSystem, RadarChain *chain)
{
    RadarChainRecords *chainRecordData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    int lowestRecord = chainRecordData->records[chain->unk_D0].chainCount;

    if (lowestRecord < chain->count) {
        chainRecordData->records[chain->unk_D0].chainCount = chain->count;
        chainRecordData->records[chain->unk_D0].species = chain->species;
        RadarChainRecords_SortSavedRecords(chainRecordData);
        if (chainRecordData->records[chain->unk_D0].chainCount <= chain->count) {
            for (int v2 = 0; v2 < NUM_RADAR_RECORDS; v2++) {
                if (chainRecordData->records[((NUM_RADAR_RECORDS - 1) - v2)].chainCount == chain->count) {
                    chain->unk_D0 = ((NUM_RADAR_RECORDS - 1) - v2);
                    return;
                }
            }
            GF_ASSERT(FALSE);
        }
    }
}

// Returns the index of the record with the lowest chain, or the first empty slot if there is one.
u8 GetLowestChainRecordSlot(FieldSystem *fieldSystem)
{
    u8 slotToReplace;
    BOOL lowerChain;
    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));

    for (slotToReplace = 0; slotToReplace < NUM_RADAR_RECORDS; slotToReplace++) {
        if (recordsData->records[slotToReplace].species == 0) {
            return slotToReplace;
        }
    }

    lowerChain = recordsData->records[0].chainCount < recordsData->records[1].chainCount ? 1 : 0;
    if (lowerChain) {
        slotToReplace = 0;
    } else {
        slotToReplace = 1;
    }

    lowerChain = recordsData->records[slotToReplace].chainCount < recordsData->records[2].chainCount ? 1 : 0;
    if (!lowerChain) {
        slotToReplace = 2;
    }

    return slotToReplace;
}

BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult);

BOOL RefreshRadarChain(FieldTask *taskMan);

BOOL CheckPatchShiny(const int chainCount);

void RadarChain_Increment(FieldSystem *fieldSystem);

int GetChainCount(FieldSystem *fieldSystem);

void RadarChargeStep(FieldSystem *fieldSystem);

void IncWithCap(int *param0);
