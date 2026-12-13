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

static void GetTreeEncounterGroup(const BOOL isMunchlaxTree, u8 *param1);
static void GetTreeEncounterSlot(u8 *slot);
void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2);
u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID);
static const int GetEncounterTableFromGroup(const u8 param0);
static const int GetShakesFromGroup(const u8 param0);
const BOOL GetShakingValue(const int numShakes, u8 *value);
const BOOL SixHoursSinceSlathered(const int param0);
static BOOL IsMunchlaxTree(const u32 param0, const u8 param1);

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

void DoTreeShakingAnimation(FieldSystem *fieldSystem, MapPropManager *param1, const int param2)
{
    u16 mapId = MapMatrix_GetMapHeaderIDAtIndex(fieldSystem->mapMatrix, param2);
    u8 treeId = GetTreeIDFromMapHeaderID(mapId);

    if (treeId != NUM_HONEY_TREES) {
        PlayerHoneyTreeStates *treeDat = SpecialEncounter_GetPlayerHoneyTreeStates(SaveData_GetSpecialEncounters(fieldSystem->saveData));
        HoneyTree *tree = SpecialEncounter_GetHoneyTree(treeId, treeDat);

        if (SixHoursSinceSlathered(tree->minutesRemaining)) {
            u8 shakeValue;
            BOOL isShaking = GetShakingValue(tree->numShakes, &shakeValue);
            if (!isShaking) {
                return;
            }

            MapProp *v4 = MapPropManager_FindLoadedPropByModelID(param1, honey_tree_nsbmd);

            if (v4 != NULL) {
                NNSG3dRenderObj *v7 = MapProp_GetRenderObj(v4);

                MapPropAnimationManager_RemoveAnimationFromRenderObj(fieldSystem->mapPropAnimMan, v7, honey_tree_nsbmd, fieldSystem->unk_A8->trees[treeId].shakeValue);

                fieldSystem->unk_A8->trees[treeId].shakeValue = shakeValue;
                fieldSystem->unk_A8->trees[treeId].isShaking = isShaking;

                MapPropAnimationManager_AddAnimationToRenderObj(honey_tree_nsbmd, shakeValue, 1, v7, fieldSystem->mapPropAnimMan);
            }
        }
    }
}

// Returns NUM_HONEY_TREES if map does not have a Honey Tree.
u8 GetTreeIDFromMapHeaderID(const enum MapHeaderID mapHeaderID);

const BOOL SixHoursSinceSlathered(const int minutesLeft);

BOOL IsMunchlaxTree(const u32 trainerId, const u8 treeId);

int HoneyTree_GetSpecies(FieldSystem *fieldSystem);

void ov5_021F0030(void *param0, const int param1, MapPropManager *const mapPropManager);

void HoneyTree_Unslather(FieldSystem *fieldSystem);
