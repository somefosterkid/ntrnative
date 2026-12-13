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
void GetTreeEncounterGroup(const BOOL isMunchlaxTree, u8 *group)
{
    int roll = LCRNG_RandMod(100);

    if (isMunchlaxTree) {
        if (roll < 1) {
            *group = TREE_GROUP_C;
        } else if (roll < 10) {
            *group = TREE_GROUP_NO_ENCOUNTER;
        } else if (roll < 30) {
            *group = TREE_GROUP_A;
        } else {
            *group = TREE_GROUP_B;
        }
    } else {
        if (roll < 10) {
            *group = TREE_GROUP_NO_ENCOUNTER;
        } else if (roll < 30) {
            *group = TREE_GROUP_B;
        } else {
            *group = TREE_GROUP_A;
        }
    }
}

// Rates per slot are 40, 20, 20, 10, 5, 5
void GetTreeEncounterSlot(u8 *slot)
{
    int roll = LCRNG_RandMod(100);

    if (roll < 5) {
        *slot = 5;
    } else if (roll < 10) {
        *slot = 4;
    } else if (roll < 20) {
        *slot = 3;
    } else if (roll < 40) {
        *slot = 2;
    } else if (roll < 60) {
        *slot = 1;
    } else {
        *slot = 0;
    }
}

// Return value is used to read from the encounter table NARC. This is effectively group - 1.
const int GetEncounterTableFromGroup(const u8 group)
{
    int table;

    if (group == TREE_GROUP_C) {
        table = 2;
    } else if (group == TREE_GROUP_B) {
        table = 1;
    } else {
        table = 0;
    }

    return table;
}

const int GetShakesFromGroup(const u8 group)
{
    int numShakes;
    int roll = LCRNG_RandMod(100);

    if (group == TREE_GROUP_C) {
        if (roll < 5) {
            numShakes = 2;
        } else if (roll < 6) {
            numShakes = 1;
        } else if (roll < 7) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else if (group == TREE_GROUP_B) {
        if (roll < 75) {
            numShakes = 2;
        } else if (roll < 95) {
            numShakes = 1;
        } else if (roll < 96) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else if (group == TREE_GROUP_A) {
        if (roll < 19) {
            numShakes = 2;
        } else if (roll < 79) {
            numShakes = 1;
        } else if (roll < 99) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    } else {
        if (roll < 1) {
            numShakes = 2;
        } else if (roll < 19) {
            numShakes = 1;
        } else if (roll < 99) {
            numShakes = 0;
        } else {
            numShakes = 3;
        }
    }

    return numShakes;
}

// Related to the Honey Tree shaking animation. Not sure what exactly this value represents. Number of times the anim repeats, maybe?
const BOOL GetShakingValue(const int numShakes, u8 *value)
{
    u8 unused;
    BOOL isShaking = TRUE;

    if (numShakes == 3) {
        *value = 2;
    } else if (numShakes == 2) {
        *value = 1;
    } else if (numShakes == 1) {
        *value = 0;
    } else {
        isShaking = FALSE;
    }

    return isShaking;
}

void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2);

// Returns NUM_HONEY_TREES if map does not have a Honey Tree.
u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID);

const BOOL SixHoursSinceSlathered(const int minutesLeft);

BOOL IsMunchlaxTree(const u32 trainerId, const u8 treeId);

int HoneyTree_GetSpecies(FieldSystem *fieldSystem);

void ov5_021F0030(void *param0, const int param1, MapPropManager *const mapPropManager);

void HoneyTree_Unslather(FieldSystem *fieldSystem);
