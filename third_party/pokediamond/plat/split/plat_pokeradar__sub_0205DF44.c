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

void FieldSystem_CreateShakingRadarPatches(FieldSystem *fieldSystem, RadarChain *chain)
{
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        if (chain->patch[patchRing].active) {
            int v1 = chain->patch[patchRing].x;
            int v2 = chain->patch[patchRing].z;
            if (chain->patch[patchRing].shiny) {
                chain->patch[patchRing].unk_18 = ov5_021F3154(fieldSystem, v1, v2, 2);
            } else {
                if (chain->patch[patchRing].shakeType == PATCH_SHAKE_SOFT) {
                    chain->patch[patchRing].unk_18 = ov5_021F3154(fieldSystem, v1, v2, 0);
                } else {
                    chain->patch[patchRing].unk_18 = ov5_021F3154(fieldSystem, v1, v2, 1);
                }
            }
        } else {
            chain->patch[patchRing].unk_18 = NULL;
        }
    }
}

BOOL sub_02069690(RadarChain *chain)
{
    u8 v0 = 0;

    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        if (chain->patch[patchRing].unk_18 != NULL) {
            if (ov5_021F31A8(chain->patch[patchRing].unk_18)) {
                OverworldAnimManager_Finish(chain->patch[patchRing].unk_18);
                chain->patch[patchRing].unk_18 = NULL;
                v0++;
            }
        } else {
            v0++;
        }
    }

    if (v0 >= 4) {
        return TRUE;
    }

    return FALSE;
}

BOOL PokeRadar_ShouldDoRadarEncounter(const int playerX, const int playerZ, FieldSystem *fieldSystem, RadarChain *chain, int *shake, BOOL *preserveChain, BOOL *isShiny)
{
    u8 patchRing;
    *preserveChain = 0;
    *isShiny = 0;

    if (!PlayerStandingInPatch(chain, playerX, playerZ, &patchRing)) {
        return FALSE;
    }

    chain->unk_18 = 1;
    BOOL continueChain = chain->patch[patchRing].continueChain;
    int shakeType = chain->patch[patchRing].shakeType;

    if (chain->unk_14 == 0) {
        if (continueChain) {
            IncWithCap(&(chain->count));
            *shake = shakeType;
            *preserveChain = 1;
            TryReplaceLowestChainRecord(fieldSystem, chain);
            *isShiny = chain->patch[patchRing].shiny;
            return TRUE;
        } else {
            *shake = shakeType;
        }
    } else {
        *shake = shakeType;
        chain->unk_14 = 0;
        chain->unk_D0 = GetLowestChainRecordSlot(fieldSystem);
    }

    chain->shakeType = *shake;
    return TRUE;
}

void SetRadarMon(RadarChain *chain, const int species, const int level)
{
    GF_ASSERT(species != 0);
    chain->species = species;
    chain->level = level;
}

void GetRadarMon(RadarChain *chain, int *species, int *level)
{
    *species = chain->species;
    *level = chain->level;
}

const BOOL sub_02069798(const RadarChain *chain)
{
    return chain->unk_18;
}

void PokeRadar_ClearIfAllOutOfView(FieldSystem *fieldSystem);

BOOL GetRadarChainActive(const RadarChain *chain);

BOOL CheckTileIsGrass(FieldSystem *fieldSystem, const fx32 param1, const int param2, const int param3, const u8 param4, const u8 param5, GrassPatch *patch);

// Checks if the player is standing in any of the shaking patches.
BOOL PlayerStandingInPatch(const RadarChain *chain, const int x, const int z, u8 *patchMatch);

void TryReplaceLowestChainRecord(FieldSystem *fieldSystem, RadarChain *chain);

// Returns the index of the record with the lowest chain, or the first empty slot if there is one.
u8 GetLowestChainRecordSlot(FieldSystem *fieldSystem);

BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult);

BOOL RefreshRadarChain(FieldTask *taskMan);

BOOL CheckPatchShiny(const int chainCount);

void RadarChain_Increment(FieldSystem *fieldSystem);

int GetChainCount(FieldSystem *fieldSystem);

void RadarChargeStep(FieldSystem *fieldSystem);

void IncWithCap(int *param0);
