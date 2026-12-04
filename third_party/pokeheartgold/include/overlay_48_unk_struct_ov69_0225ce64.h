#ifndef POKEHEARTGOLD_OVERLAY_48_UNK_STRUCT_OV69_0225CE64_H
#define POKEHEARTGOLD_OVERLAY_48_UNK_STRUCT_OV69_0225CE64_H

#include "global.h"

#include "bg_window.h"
#include "camera.h"
#include "options.h"
#include "overlay_45_wifi_plaza_system.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"

typedef struct {
    u32 unk_00_0 : 1;
    u32 unk_00_1 : 1;
    u32 : 30;
    u32 unk_04_0 : 31;
    u32 : 1;
} UnkStruct_ov69_0225DA74;
typedef struct {
    VecFx32 unk_00;
    VecFx32 unk_0C;
    VecFx32 unk_18;
    Field3dObject unk_24;
    Field3dModel unk_9C;
} UnkStruct_ov69_0225D71C;
typedef struct {
    Camera *camera;
    CameraAngle unk_04;
    fx32 unk_0C;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov69_0225DAEC;
typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    Window unk_1C;
} UnkStruct_ov69_0225DC48;
typedef struct UnkStruct_ov69_0225CE64 {
    u16 unk_00;
    u16 unk_02;
    UnkStruct_ov69_0225DA74 unk_04;
    struct WiFiHistory *wiFiHistory;
    Options *options;
    int unk_14;
    int unk_18;
    UnkStruct_ov66_02231428 unk_1C;
    UnkStruct_ov69_0225D35C unk_20;
    UnkStruct_ov69_0225EF54 unk_1CC;
    UnkStruct_ov69_0225D71C unk_1DC;
    UnkStruct_ov69_0225CA7C unk_288;
    UnkStruct_ov69_0225DAEC unk_BC30;
    UnkStruct_ov69_0225DC48 unk_BC44;
    UnkStruct_ov69_0225E084 unk_BC70;
    UnkStruct_ov69_0225DDC8 unk_BF64;
} UnkStruct_ov69_0225CE64;

#ifdef __MWERKS__
#include <stddef.h>
typedef char UnkStruct_ov69_0225CE64_1DC_check[(offsetof(UnkStruct_ov69_0225CE64, unk_1DC) == 0x178) ? 1 : -1];
typedef char UnkStruct_ov69_0225CE64_288_check[(offsetof(UnkStruct_ov69_0225CE64, unk_288) == 0x224) ? 1 : -1];
#endif

#endif
