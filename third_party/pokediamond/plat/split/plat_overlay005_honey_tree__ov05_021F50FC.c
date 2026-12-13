#include "overlay005/honey_tree.h"

#include <nitro.h>

#include "constants/fieldmap.h"
#include "constants/map_object.h"
#include "constants/versions.h"

#include "field/field_system.h"
#include "overlay005/land_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "heap.h"
#include "inlines.h"
#include "map_matrix.h"
#include "narc.h"
#include "player_avatar.h"
#include "save_player.h"
#include "special_encounter.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"

#include "res/field/props/models/prop_models.naix"

#define TREE_GROUP_NO_ENCOUNTER 0
#define TREE_GROUP_A            1
#define TREE_GROUP_B            2
#define TREE_GROUP_C            3

void GetTreeEncounterGroup(const BOOL isMunchlaxTree, u8 *param1);
void GetTreeEncounterSlot(u8 *slot);
void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2);
u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID);
const int GetEncounterTableFromGroup(const u8 param0);
const int GetShakesFromGroup(const u8 param0);
const BOOL GetShakingValue(const int numShakes, u8 *value);
const BOOL SixHoursSinceSlathered(const int param0);
BOOL IsMunchlaxTree(const u32 param0, const u8 param1);

extern const int sHoneyTreeMapHeaderIDs[NUM_HONEY_TREES];

// Seems they considered having version exclusive Honey Tree encounters.
extern const int sEncounterTableIndexes_DPt[3];

// These IDs ultimately point to the same encounters.
extern const int sEncounterTableIndexes_P_Unused[3];

HoneyTreeShakeList *HoneyTree_ShakeDataInit(void);

void HoneyTree_FreeShakeData(HoneyTreeShakeList **data);

BOOL HoneyTree_TryInteract(FieldSystem *fieldSystem, int *eventId);

u16 HoneyTree_GetTreeSlatherStatus(FieldSystem *fieldSystem);

void HoneyTree_SlatherTree(FieldSystem *fieldSystem);

void HoneyTree_StopShaking(FieldSystem *fieldSystem);

// Group 0 is no encounter. Group 3 is Munchlax.
// For munchlax trees the rates are 9/20/70/1.
// For normal trees the rates are 10/70/20/0.
void GetTreeEncounterGroup(const BOOL isMunchlaxTree, u8 *group);

// Rates per slot are 40, 20, 20, 10, 5, 5
void GetTreeEncounterSlot(u8 *slot);

// Return value is used to read from the encounter table NARC. This is effectively group - 1.
const int GetEncounterTableFromGroup(const u8 group);

const int GetShakesFromGroup(const u8 group);

// Related to the Honey Tree shaking animation. Not sure what exactly this value represents. Number of times the anim repeats, maybe?
const BOOL GetShakingValue(const int numShakes, u8 *value);

void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2);

// Returns NUM_HONEY_TREES if map does not have a Honey Tree.
u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID)
{
    u8 i;
    for (i = 0; i < NUM_HONEY_TREES; i++) {
        if (mapHeaderID == sHoneyTreeMapHeaderIDs[i]) {
            return i;
        }
    }

    return i;
}

const BOOL SixHoursSinceSlathered(const int minutesLeft)
{
    if ((0 < minutesLeft) && (minutesLeft <= (18 * 60))) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL IsMunchlaxTree(const u32 trainerId, const u8 treeId)
{
    u8 i, j;
    u8 munchlaxTreeIds[4];

    munchlaxTreeIds[0] = (trainerId >> 24) & 0xff;
    munchlaxTreeIds[1] = (trainerId >> 16) & 0xff;
    munchlaxTreeIds[2] = (trainerId >> 8) & 0xff;
    munchlaxTreeIds[3] = trainerId & 0xff;

    munchlaxTreeIds[0] %= NUM_HONEY_TREES;
    munchlaxTreeIds[1] %= NUM_HONEY_TREES;
    munchlaxTreeIds[2] %= NUM_HONEY_TREES;
    munchlaxTreeIds[3] %= NUM_HONEY_TREES;

    // Increments tree IDs if they are equal, so the player will always have 4 possible Munchlax trees.
    for (i = 1; i < 4; i++) {
        for (j = 0; j < i; j++) {
            if (munchlaxTreeIds[j] == munchlaxTreeIds[i]) {
                munchlaxTreeIds[i]++;

                if (munchlaxTreeIds[i] >= NUM_HONEY_TREES) {
                    munchlaxTreeIds[i] = 0;
                }
            }
        }
    }

    for (i = 0; i < 4; i++) {
        if (treeId == munchlaxTreeIds[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

int HoneyTree_GetSpecies(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    int *narcData;
    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    if ((GAME_VERSION == VERSION_DIAMOND) || (GAME_VERSION == VERSION_PLATINUM)) {
        narcData = NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, sEncounterTableIndexes_DPt[tree->encounterTableIndex], HEAP_ID_FIELD1);
    } else {
        narcData = NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, sEncounterTableIndexes_P_Unused[tree->encounterTableIndex], HEAP_ID_FIELD1);
    }

    int species = narcData[tree->encounterSlot];
    Heap_Free(narcData);

    return species;
}

void ov5_021F0030(void *param0, const int param1, MapPropManager *const mapPropManager)
{
    if (param1 < 0) {
        return;
    }

    FieldSystem *fieldSystem = (FieldSystem *)param0;
    DoTreeShakingAnimation(fieldSystem, mapPropManager, param1);
}

void HoneyTree_Unslather(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    fieldSystem->unk_A8->trees[treeId].isShaking = FALSE;

    PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

    tree->minutesRemaining = 0;
}
