#include "overlay005/villa_furniture.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/map_prop.h"

#include "field_system.h"
#include "heap.h"
#include "map_object.h"
#include "persisted_map_features.h"
#include "savedata_misc.h"
#include "script_manager.h"
#include "system_flags.h"
#include "vars_flags.h"

#include "res/field/props/models/prop_models.naix"

#define FURNITURE_SLOTS       23
#define COLLISION_BOUNDS_NONE { 0, 0, 0, 0 }

typedef struct FurnitureCollisionBoundingBox {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
} FurnitureCollisionBoundingBox;

typedef struct VillaFurniture {
    u16 furnitureType;
    u16 isCollisionEnabled;
    VecFx32 position;
    FurnitureCollisionBoundingBox collisionBounds;
} VillaFurniture;

typedef struct VillaFurnitureProp {
    u16 isLoaded;
    u16 propIdx;
    u32 modelID;
    MapProp *mapProp;
} VillaFurnitureProp;

typedef struct VillaDynamicMapData {
    FieldSystem *fieldSystem;
    VillaPersistedData *persistedData;
    VillaFurnitureProp furnitureProps[FURNITURE_SLOTS];
} VillaDynamicMapData;

void LoadFurniturePropModel(VillaDynamicMapData *villaDynamicData, const enum VillaFurnitureType furnitureType);
static BOOL FieldSystem_OwnsVillaFurniture(FieldSystem *fieldSystem, enum VillaFurnitureType furnitureType);
static BOOL CheckFurnitureCollision(int tileX, int tileZ, const VillaFurniture *furniture, FieldSystem *fieldSystem);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VillaFurniture sVillaFurnitures[FURNITURE_SLOTS] __asm__("dp_plat_overlay005_villa_furniture_sVillaFurnitures");
#else
extern const VillaFurniture sVillaFurnitures[FURNITURE_SLOTS];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 sVillaFurnitureModelIDs[VILLA_FURNITURE_MAX] __asm__("dp_plat_overlay005_villa_furniture_sVillaFurnitureModelIDs");
#else
extern const u32 sVillaFurnitureModelIDs[VILLA_FURNITURE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 sVillaFurnitureScriptIDs[VILLA_FURNITURE_MAX] __asm__("dp_plat_overlay005_villa_furniture_sVillaFurnitureScriptIDs");
#else
extern const u32 sVillaFurnitureScriptIDs[VILLA_FURNITURE_MAX];
#endif

void Villa_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void Villa_DynamicMapFeaturesFree(FieldSystem *fieldSystem)
{
    VillaDynamicMapData *villaDynamicData = fieldSystem->unk_04->dynamicMapFeaturesData;

    Heap_Free(villaDynamicData);
    fieldSystem->unk_04->dynamicMapFeaturesData = NULL;
}

BOOL Villa_DynamicMapFeaturesCheckCollision(FieldSystem *fieldSystem, const int tileX, const int tileZ, const fx32 height, BOOL *isColliding);

BOOL FieldSystem_TrySetVillaFurnitureScript(FieldSystem *fieldSystem, const int tileX, const int tileZ, const int direction);

void LoadFurniturePropModel(VillaDynamicMapData *villaDynamicData, const enum VillaFurnitureType furnitureType);

BOOL FieldSystem_OwnsVillaFurniture(FieldSystem *fieldSystem, enum VillaFurnitureType furnitureType);

BOOL CheckFurnitureCollision(int tileX, int tileZ, const VillaFurniture *furniture, FieldSystem *fieldSystem);

extern const VillaFurniture sVillaFurnitures[FURNITURE_SLOTS];

extern const u32 sVillaFurnitureModelIDs[VILLA_FURNITURE_MAX];

// TODO: generate script IDs and replace magic numbers with generated script IDs
extern const u32 sVillaFurnitureScriptIDs[VILLA_FURNITURE_MAX];
