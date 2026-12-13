#include "overlay005/ov5_021F007C.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/ov5_021D5EB8.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/struct_ov6_0223E6EC.h"
#include "overlay006/wild_encounters.h"

#include "bg_window.h"
#include "field_task.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_header.h"
#include "palette.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov5_021F02B8;

typedef struct {
    UnkStruct_ov5_021F02B8 unk_00;
    BOOL unk_14;
} UnkStruct_ov5_021F013C;

typedef struct {
    void *unk_00;
    NNSG2dPaletteData *unk_04;
    u16 unk_08[16];
    UnkStruct_ov5_021F02B8 unk_28;
    BOOL unk_3C;
} UnkStruct_ov5_021F007C;

typedef struct UnkStruct_ov5_021F0468_t {
    UnkStruct_ov5_021D1BEC *unk_00;
    BOOL unk_04;
    BOOL unk_08;
    u16 unk_0C;
    s16 unk_0E;
} UnkStruct_ov5_021F0468;

void ov5_021F0260(BgConfig *param0);
void ov5_021F02B8(UnkStruct_ov5_021F02B8 *param0, int param1, int param2, int param3);
BOOL ov5_021F02C8(UnkStruct_ov5_021F02B8 *param0);

void ov5_021F007C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F00BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F00E4(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F00F0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F013C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov5_021F013C *v0 = param2;

    ov5_021F0260(fieldSystem->bgConfig);
    ov5_021F02B8(&v0->unk_00, 0, 10, 19);

    v0->unk_14 = 0;

    G2_SetBlendAlpha((GX_PLANEMASK_BG2), GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD, 0, 16 - 0);

    Bg_SetPriority(BG_LAYER_MAIN_2, 0);
    GXLayers_EngineAToggleLayers((GX_PLANEMASK_BG2), 1);
    Sound_PlayEffect(SEQ_SE_DP_FW230_sseq);
}

void ov5_021F0188(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov5_021F013C *v0 = param2;

    ov5_021F0260(fieldSystem->bgConfig);
    ov5_021F02B8(&v0->unk_00, 10, 0, 15);

    v0->unk_14 = 0;

    G2_SetBlendAlpha((GX_PLANEMASK_BG2), GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BD, 10, 16 - 10);
}

void ov5_021F01BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    return;
}

void ov5_021F01C0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    BOOL v0;
    UnkStruct_ov5_021F013C *v1 = param2;

    if (v1->unk_14 == 1) {
        return;
    }

    v0 = ov5_021F02C8(&v1->unk_00);

    if (v0) {
        v1->unk_14 = 1;
    }

    G2_ChangeBlendAlpha(v1->unk_00.unk_00, 16 - v1->unk_00.unk_00);
}

void ov5_021F01EC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    return;
}

UnkStruct_ov5_021D1BEC *ov5_021F01F0(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov5_021F0204(FieldSystem *fieldSystem);

void ov5_021F0218(UnkStruct_ov5_021D1BEC *param0);

BOOL ov5_021F0220(UnkStruct_ov5_021D1BEC *param0);

UnkStruct_ov5_021D1BEC *ov5_021F022C(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov5_021F0240(FieldSystem *fieldSystem);

BOOL ov5_021F0254(UnkStruct_ov5_021D1BEC *param0);

void ov5_021F0260(BgConfig *param0);

void ov5_021F02B8(UnkStruct_ov5_021F02B8 *param0, int param1, int param2, int param3);

BOOL ov5_021F02C8(UnkStruct_ov5_021F02B8 *param0);

void ov5_021F02F4(FieldSystem *fieldSystem);

void ov5_021F0300(FieldSystem *fieldSystem);

void ov5_021F0310(FieldSystem *fieldSystem);

void ov5_021F0374(FieldSystem *fieldSystem);

BOOL ov5_021F03D8(FieldSystem *fieldSystem);

BOOL ov5_021F0408(FieldSystem *fieldSystem);

BOOL ov5_021F0438(FieldSystem *fieldSystem);

void ov5_021F0468(UnkStruct_ov5_021F0468 *param0);

u32 ov5_021F0484(void);

BOOL ov5_021F0488(FieldTask *param0);
