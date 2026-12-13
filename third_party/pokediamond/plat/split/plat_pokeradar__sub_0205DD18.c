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

RadarChain *RadarChain_Init(const enum HeapID heapID)
{
    RadarChain *chain = Heap_Alloc(heapID, sizeof(RadarChain));
    GFXBoxTest_MakeBox(FX32_ONE * 16, FX32_ONE * 8, FX32_ONE * 16, &chain->grassPatchVolume);
    return chain;
}

void RadarChain_Free(RadarChain *chain)
{
    Heap_Free(chain);
}

void RadarChain_Clear(RadarChain *chain)
{
    chain->count = 0;
    chain->shakeType = PATCH_SHAKE_SOFT;
    chain->species = 0;
    chain->level = 0;
    chain->active = FALSE;
    chain->unk_D0 = 0;
    chain->unk_14 = 1;
    chain->unk_18 = 0;
    MI_CpuClear8(chain->patch, sizeof(GrassPatch) * NUM_GRASS_PATCHES);
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        chain->patch[patchRing].active = FALSE;
    }
}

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
