#include "overlay005/ov5_021F55CC.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "fx_util.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"
#include "sound_playback.h"

#include "res/graphics/field_effects/field_effects.naix"

typedef struct {
    FieldEffectManager *unk_00;
    Simple3DModel unk_04;
    Simple3DAnimation unk_18;
} UnkStruct_ov5_021F55F8;

typedef struct {
    FieldEffectManager *unk_00;
    UnkStruct_ov5_021F55F8 *unk_04;
} UnkStruct_ov5_021F5634;

typedef struct {
    Simple3DAnimation unk_00;
    Simple3DRenderObj unk_24;
    UnkStruct_ov5_021F5634 unk_78;
} UnkStruct_ov5_021F5684;

void ov5_021F55F8(UnkStruct_ov5_021F55F8 *param0);
void ov5_021F5620(UnkStruct_ov5_021F55F8 *param0);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C;

void *ov5_021F55CC(FieldEffectManager *param0);

void ov5_021F55E8(void *param0)
{
    UnkStruct_ov5_021F55F8 *v0 = param0;

    ov5_021F5620(v0);
    FieldEffectManager_HeapFree(v0);
}

void ov5_021F55F8(UnkStruct_ov5_021F55F8 *param0);

void ov5_021F5620(UnkStruct_ov5_021F55F8 *param0);

void ov5_021F5634(FieldSystem *fieldSystem, int x, int unused, int z);

int ov5_021F5684(OverworldAnimManager *param0, void *param1);

void ov5_021F56BC(OverworldAnimManager *param0, void *param1);

void ov5_021F56C8(OverworldAnimManager *param0, void *param1);

void ov5_021F56F0(OverworldAnimManager *param0, void *param1);

extern const OverworldAnimManagerFuncs Unk_ov5_02200B1C;
