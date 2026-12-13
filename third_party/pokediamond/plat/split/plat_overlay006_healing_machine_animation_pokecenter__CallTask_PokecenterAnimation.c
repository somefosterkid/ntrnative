#include <nitro.h>
#include <string.h>

#include "constants/pokemon.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay006/healing_machine_animation.h"

#include "field_task.h"
#include "heap.h"
#include "map_matrix.h"
#include "party.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

#include "res/field/props/models/prop_models.naix"

typedef struct PokecenterHealingAnimation {
    VecFx32 position;
    u8 pokeballCount;
    u8 currentPokeballIndex;
    u8 pokeballTicks;
    u8 state;
    u8 pokeballLoadedPropIDs[MAX_PARTY_SIZE];
} PokecenterHealingAnimation;

BOOL FieldTask_PlayHealingAnimation_Pokecenter(FieldTask *param0);

extern VecFx32 PokecenterHealingAnimation_PokeballOffsets[MAX_PARTY_SIZE];

void FieldSystem_PlayHealingAnimation_Pokecenter(FieldSystem *fieldSystem, const u8 pokeballCount)
{
    BOOL mapPropFound;
    MapProp *healingMachine;
    int mapMatrixIndex;
    int healingMachineID = pokecenter_healing_machine_nsbmd;

    mapPropFound = FieldSystem_FindLoadedMapPropByModelID(fieldSystem, healingMachineID, &healingMachine, &mapMatrixIndex);

    if (mapPropFound) {
        PokecenterHealingAnimation *animation = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(PokecenterHealingAnimation));
        animation->pokeballCount = pokeballCount;
        animation->currentPokeballIndex = 0;
        animation->pokeballTicks = 0;
        animation->state = 0;

        VecFx32 mapOrigin;
        TerrainCollisionManager_GetMapAbsoluteOrigin(mapMatrixIndex, MapMatrix_GetWidth(fieldSystem->mapMatrix), &mapOrigin);

        animation->position = MapProp_GetPosition(healingMachine);
        animation->position.x += mapOrigin.x;
        animation->position.z += mapOrigin.z;

        FieldTask_InitCall(fieldSystem->task, FieldTask_PlayHealingAnimation_Pokecenter, animation);
    } else {
        GF_ASSERT(FALSE);
    }
}

BOOL FieldTask_PlayHealingAnimation_Pokecenter(FieldTask *param0);
