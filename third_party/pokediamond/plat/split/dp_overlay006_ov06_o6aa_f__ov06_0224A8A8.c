#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d.h"
#include "map_object.h"
#include "notwin/ov06_0224A6FC.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

extern const VecFx32 ov06_02251B40;
extern const MtxFx33 ov06_02251BB8;
extern const VecFx32 ov06_02251B4C;
extern const MtxFx33 ov06_02251B94;

void ov06_0224A8A8(DPFieldEffectSingleModelResources *resources)
{
    ov05_021E51EC(resources->fieldEffMan, 79, FALSE, &resources->renderObj, &resources->model, &resources->modelData);
}

int ov06_0224A918(OverworldAnimManager *animMan, void *context);

void ov06_0224A948(OverworldAnimManager *animMan, void *context);

void ov06_0224A9A0(OverworldAnimManager *animMan, void *context);

int ov06_0224AA84(OverworldAnimManager *animMan, void *context);

void ov06_0224AAB4(OverworldAnimManager *animMan, void *context);

void ov06_0224AB0C(OverworldAnimManager *animMan, void *context);

void ov06_0224AB80(DPFieldEffectSingleModelResources *resources);
