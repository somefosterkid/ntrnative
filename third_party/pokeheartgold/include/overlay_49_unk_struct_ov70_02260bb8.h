#ifndef POKEHEARTGOLD_OVERLAY_49_UNK_STRUCT_OV70_02260BB8_H
#define POKEHEARTGOLD_OVERLAY_49_UNK_STRUCT_OV70_02260BB8_H

#include "global.h"

#include "field/field_3d_model.h"

struct UnkStruct_ov70_02260BB8_t;
struct UnkStruct_ov70_02260E8C_t;
struct UnkStruct_ov70_022610B8_t;
typedef struct UnkStruct_ov70_02260BB8_t UnkStruct_ov70_02260BB8;
typedef struct UnkStruct_ov70_02260E8C_t UnkStruct_ov70_02260E8C;
typedef struct UnkStruct_ov70_022610B8_t UnkStruct_ov70_022610B8;

void ov49_0225D214(UnkStruct_ov70_02260BB8 *param0, UnkStruct_ov70_022610B8 *param1, u8 param2, int param3);

typedef struct UnkStruct_ov70_022615A4 {
    Field3dModel unk_00[2];
    Field3DModelAnimation unk_20[5];
    BOOL unk_84[5];
} UnkStruct_ov70_022615A4;

typedef struct UnkStruct_ov70_022615E8 {
    BOOL unk_00;
    Field3dObject unk_04[2];
    u32 unk_F4[5];
    fx32 unk_108[5];
} UnkStruct_ov70_022615E8;

// sizeof(UnkStruct_ov70_02260BB8) == 0x4a4
struct UnkStruct_ov70_02260BB8_t {
    UnkStruct_ov70_022615E8 unk_00;
    UnkStruct_ov70_02260E8C *unk_11C;
    UnkStruct_ov70_022610B8 *unk_120;
    u8 unk_124;
    u8 unk_125;
    u8 unk_126;
    u8 unk_127;
    BOOL unk_128;
    UnkStruct_ov70_022615A4 unk_12C;
    struct {
        Field3dModel unk_00[2];
        void *unk_20[2][3];
        Field3DModelAnimation unk_38[2][4];
    } unk_1C4;
    struct {
        Field3dModel unk_00[18];
        void *unk_120[18][3];
    } unk_29C;
    NNSFndAllocator unk_494;
};

#endif
