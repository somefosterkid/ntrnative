#include "overlay005/berry_patch_effects.h"

#include <nitro.h>

#include "constants/field/field_effect_renderer.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"
#include "overlay005/ov5_021ECC20.h"

#include "berry_patch_manager.h"
#include "berry_patches.h"
#include "billboard.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct BerryPatchGraphicsManager {
    FieldEffectManager *fieldEffMan;
    Simple3DRenderObj resourceData[SOIL_COUNT];
    Simple3DModel resources[SOIL_COUNT];
} BerryPatchGraphicsManager;

typedef struct BerryPatchMoistureEffectContext {
    FieldEffectManager *fieldEffMan;
    BerryPatchGraphicsManager *graphicsManager;
    MapObject *mapObject;
} BerryPatchMoistureEffectContext;

typedef struct BerryPatchMoistureEffect {
    int localID;
    enum MapHeaderID mapHeaderID;
    BOOL isHidden;
    int moistureLevel;
    BerryPatchMoistureEffectContext context;
} BerryPatchMoistureEffect;

typedef struct BerryPatchEffectCounter {
    int counter;
    BOOL isEnabled;
    FieldEffectManager *fieldEffMan;
} BerryPatchEffectCounter;

typedef struct BerryPatchSparkleEffectContext {
    FieldEffectManager *fieldEffMan;
    BerryPatchEffectCounter *effectCounter;
    MapObject *mapObject;
} BerryPatchSparkleEffectContext;

typedef struct BerryPatchSparkleEffect {
    int dummy;
    int animationFrame;
    BOOL isAnimating;
    BerryPatchSparkleEffectContext context;
    Billboard *graphicsObject;
} BerryPatchSparkleEffect;

void BerryPatchGraphicsManager_InitResources(BerryPatchGraphicsManager *manager);
void BerryPatchGraphicsManager_FreeResources(BerryPatchGraphicsManager *manager);
static void BerryPatchEffectCounter_Increment(BerryPatchEffectCounter *counter);
static void BerryPatchEffectCounter_Decrement(BerryPatchEffectCounter *counter);
static void BerryPatchEffectCounter_EnableEffects(BerryPatchEffectCounter *counter);
static void BerryPatchEffectCounter_DisableEffects(BerryPatchEffectCounter *counter);
static void BerryPatchEffectCounter_CheckEnable(BerryPatchEffectCounter *counter);
static void BerryPatchEffectCounter_CheckDisable(BerryPatchEffectCounter *counter);

extern const OverworldAnimManagerFuncs sBerryPatchMoistureEffectDefinition;
extern const OverworldAnimManagerFuncs sBerryPatchSparkleEffectDefinition;
extern const u32 sBerryPatchMoistureResourceIDs[SOIL_COUNT];
extern const BillboardAnim sBerryPatchSparkleEffectData[];

void *BerryPatchGraphicsManager_New(FieldEffectManager *fieldEffMan);

void BerryPatchGraphicsManager_Free(void *manager);

void BerryPatchGraphicsManager_InitResources(BerryPatchGraphicsManager *manager);

void BerryPatchGraphicsManager_FreeResources(BerryPatchGraphicsManager *manager);

void BerryPatchGraphics_NewMoistureEffect(MapObject *mapObject)
{
    BerryPatchMoistureEffectContext context;
    FieldEffectManager *fieldEffMan = MapObject_GetFieldEffectManager(mapObject);
    VecFx32 position;

    context.fieldEffMan = fieldEffMan;
    context.graphicsManager = FieldEffectManager_GetRendererContext(fieldEffMan, 0xd);
    context.mapObject = mapObject;

    MapObject_GetPosPtr(mapObject, &position);

    int priority = 0;
    int effectPriority = MapObject_GetTaskBasePriority(mapObject) + 1;

    FieldEffectManager_InitAnimManager(fieldEffMan, &sBerryPatchMoistureEffectDefinition, &position, priority, &context, effectPriority);
}

BOOL BerryPatchMoistureEffect_Init(OverworldAnimManager *effect, void *context);

void BerryPatchMoistureEffect_Free(OverworldAnimManager *effect, void *context);

void BerryPatchMoistureEffect_Update(OverworldAnimManager *effectTask, void *effectData);

void BerryPatchMoistureEffect_Render(OverworldAnimManager *effectTask, void *effectData);

extern const OverworldAnimManagerFuncs sBerryPatchMoistureEffectDefinition;

void *BerryPatchGraphicsManager_NewEffectCounter(FieldEffectManager *fieldEffMan);

void BerryPatchGraphicsManager_FreeEffectCounter(void *counter);

void BerryPatchEffectCounter_Increment(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_Decrement(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_EnableEffects(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_DisableEffects(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_CheckEnable(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_CheckDisable(BerryPatchEffectCounter *counter);

OverworldAnimManager *BerryPatchGraphics_NewSparkleEffect(MapObject *mapObject);

BOOL BerryPatchSparkleEffect_Init(OverworldAnimManager *effect, void *context);

void BerryPatchSparkleEffect_Free(OverworldAnimManager *effect, void *context);

void BerryPatchSparkleEffect_Update(OverworldAnimManager *effect, void *context);

void BerryPatchSparkleEffect_Render(OverworldAnimManager *effect, void *context);

extern const OverworldAnimManagerFuncs sBerryPatchSparkleEffectDefinition;

extern const u32 sBerryPatchMoistureResourceIDs[SOIL_COUNT];

// Sparkle effect configuration data for berry patches
// Each entry defines: { model_variant, animation_frame_count, effect_type }
extern const BillboardAnim sBerryPatchSparkleEffectData[2];
