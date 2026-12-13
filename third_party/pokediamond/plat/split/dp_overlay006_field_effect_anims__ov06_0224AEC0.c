#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

void ov06_0224A668(DPFieldEffectAnimResources *resources);

DPFieldEffectModelResources *ov06_0224AE10(FieldEffectManager *fieldEffMan);

void ov06_0224AEC0(SysTask *task, void *param)
{
    DPFieldEffectModelResources *resources = param;

    ov05_021E5198(resources->fieldEffMan, &resources->renderObj, &resources->model, &resources->modelData);
    resources->loadTask = NULL;
    resources->modelReady = TRUE;
    SysTask_Done(task);
}

void ov06_0224B0D4(DPFieldEffectAnimResources *resources);

void ov06_0224B274(DPFieldEffectAnimResources *resources);

int ov06_0224B324(OverworldAnimManager *animMan, void *context);

void ov06_0224B39C(OverworldAnimManager *animMan, void *context);

void ov06_0224B3B0(OverworldAnimManager *animMan, void *context);

void ov06_0224B3D8(OverworldAnimManager *animMan, void *context);

void ov06_0224CE5C(DPFieldEffectMultiModelResources *resources);
