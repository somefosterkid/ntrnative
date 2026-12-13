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
void BerryPatchEffectCounter_Increment(BerryPatchEffectCounter *counter);
void BerryPatchEffectCounter_Decrement(BerryPatchEffectCounter *counter);
void ov06_0224A488(BerryPatchEffectCounter *counter);
void BerryPatchEffectCounter_DisableEffects(BerryPatchEffectCounter *counter);
void BerryPatchEffectCounter_CheckEnable(BerryPatchEffectCounter *counter);
void BerryPatchEffectCounter_CheckDisable(BerryPatchEffectCounter *counter);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sBerryPatchMoistureEffectDefinition __asm__("dp_plat_overlay005_berry_patch_effects_sBerryPatchMoistureEffectDefinition");
#else
extern const OverworldAnimManagerFuncs sBerryPatchMoistureEffectDefinition;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const OverworldAnimManagerFuncs sBerryPatchSparkleEffectDefinition __asm__("dp_plat_overlay005_berry_patch_effects_sBerryPatchSparkleEffectDefinition");
#else
extern const OverworldAnimManagerFuncs sBerryPatchSparkleEffectDefinition;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u32 sBerryPatchMoistureResourceIDs[SOIL_COUNT] __asm__("dp_plat_overlay005_berry_patch_effects_sBerryPatchMoistureResourceIDs");
#else
extern const u32 sBerryPatchMoistureResourceIDs[SOIL_COUNT];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const BillboardAnim sBerryPatchSparkleEffectData[] __asm__("dp_plat_overlay005_berry_patch_effects_sBerryPatchSparkleEffectData");
#else
extern const BillboardAnim sBerryPatchSparkleEffectData[];
#endif

void *BerryPatchGraphicsManager_New(FieldEffectManager *fieldEffMan);

void BerryPatchGraphicsManager_Free(void *manager);

void BerryPatchGraphicsManager_InitResources(BerryPatchGraphicsManager *manager);

void BerryPatchGraphicsManager_FreeResources(BerryPatchGraphicsManager *manager);

void BerryPatchGraphics_NewMoistureEffect(MapObject *mapObject);

BOOL BerryPatchMoistureEffect_Init(OverworldAnimManager *effect, void *context);

void BerryPatchMoistureEffect_Free(OverworldAnimManager *effect, void *context);

void BerryPatchMoistureEffect_Update(OverworldAnimManager *effectTask, void *effectData);

void BerryPatchMoistureEffect_Render(OverworldAnimManager *effectTask, void *effectData);

extern const OverworldAnimManagerFuncs sBerryPatchMoistureEffectDefinition;

void *BerryPatchGraphicsManager_NewEffectCounter(FieldEffectManager *fieldEffMan);

void BerryPatchGraphicsManager_FreeEffectCounter(void *counter);

void BerryPatchEffectCounter_Increment(BerryPatchEffectCounter *counter);

void BerryPatchEffectCounter_Decrement(BerryPatchEffectCounter *counter);

void ov06_0224A488(BerryPatchEffectCounter *counter)
{
    if (!counter->isEnabled) {
        counter->isEnabled = TRUE;
        // Load sparkle effect graphics resources
        ov5_021DF9E0(counter->fieldEffMan, 11, berry_patch_sparkle_nsbmd);
        ov5_021DFA14(counter->fieldEffMan, 11, 128);
        ov5_021DFA3C(counter->fieldEffMan, 12, berry_patch_sparkle_nsbtx, 1);
        ov5_021DF864(counter->fieldEffMan, 13, 11, 11, 12, 0, sBerryPatchSparkleEffectData);
    }
}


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
