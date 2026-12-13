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

void ov5_021F013C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F0188(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F01BC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F01C0(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

void ov5_021F01EC(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2);

UnkStruct_ov5_021D1BEC *ov5_021F01F0(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov5_021F0204(FieldSystem *fieldSystem);

void ov5_021F0218(UnkStruct_ov5_021D1BEC *param0);

BOOL ov5_021F0220(UnkStruct_ov5_021D1BEC *param0);

UnkStruct_ov5_021D1BEC *ov5_021F022C(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov5_021F0240(FieldSystem *fieldSystem);

BOOL ov5_021F0254(UnkStruct_ov5_021D1BEC *param0);

void ov5_021F0260(BgConfig *param0)
{
    GXRgb v0 = (GX_RGB(31, 10, 23));
    u8 *v1;

    Bg_LoadPalette(BG_LAYER_MAIN_2, &v0, sizeof(short), (6 * 32) + 2);

    v1 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(u8) * 32);
    memset(v1, 0x11, sizeof(u8) * 32);

    Bg_LoadTiles(param0, 2, v1, sizeof(u8) * 32, 1);
    Heap_Free(v1);
    Bg_FillTilemap(param0, 2, (6 << 12) | 1);
}

void ov5_021F02B8(UnkStruct_ov5_021F02B8 *param0, int param1, int param2, int param3)
{
    param0->unk_00 = param1;
    param0->unk_04 = param1;
    param0->unk_08 = param2 - param1;
    param0->unk_10 = param3;
    param0->unk_0C = 0;
}

BOOL ov5_021F02C8(UnkStruct_ov5_021F02B8 *param0)
{
    int v0 = param0->unk_08 * param0->unk_0C;
    v0 = v0 / param0->unk_10;

    param0->unk_00 = v0 + param0->unk_04;

    if ((param0->unk_0C + 1) <= param0->unk_10) {
        param0->unk_0C++;
        return 0;
    }

    param0->unk_0C = param0->unk_10;
    return 1;
}

void ov5_021F02F4(FieldSystem *fieldSystem)
{
    Bg_MaskPalette(BG_LAYER_MAIN_2, 0);
}

void ov5_021F0300(FieldSystem *fieldSystem)
{
    Bg_MaskPalette(BG_LAYER_MAIN_2, 0x7fff);
}

void ov5_021F0310(FieldSystem *fieldSystem)
{
    u16 v0 = 0x7fff;

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);

    G2_SetBG2Priority(3);

    Bg_LoadPalette(BG_LAYER_MAIN_2, &v0, 2, ((6 * 32) + 4));
    Bg_FillTilesRange(fieldSystem->bgConfig, 2, 2, 1, 2);
    Bg_FillTilemap(fieldSystem->bgConfig, 2, ((6 << 12) | 2));
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);

    ov5_021F02F4(fieldSystem);
}

void ov5_021F0374(FieldSystem *fieldSystem)
{
    u16 v0 = 0x7fff;

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);

    G2_SetBG3Priority(3);

    Bg_LoadPalette(BG_LAYER_MAIN_3, &v0, 2, ((6 * 32) + 4));
    Bg_FillTilesRange(fieldSystem->bgConfig, 3, 2, 1, 2);
    Bg_FillTilemap(fieldSystem->bgConfig, 3, ((6 << 12) | 2));
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);

    ov5_021F02F4(fieldSystem);
}

BOOL ov5_021F03D8(FieldSystem *fieldSystem);

BOOL ov5_021F0408(FieldSystem *fieldSystem);

BOOL ov5_021F0438(FieldSystem *fieldSystem);

void ov5_021F0468(UnkStruct_ov5_021F0468 *param0);

u32 ov5_021F0484(void);

BOOL ov5_021F0488(FieldTask *param0);
