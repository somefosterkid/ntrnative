#ifndef POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_02260D78_H
#define POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_02260D78_H

#include "global.h"
#include "sprite.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260be4.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"

typedef struct {
    u16 unk_00;
    u16 unk_02;
    VecFx32 unk_04;
    fx32 unk_10;
    VecFx32 unk_14;
    s32 unk_20;
    BOOL unk_24;
} UnkStruct_ov115_02262134;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    UnkStruct_ov115_02262134 unk_04;
    VecFx32 unk_2C;
    s16 unk_38;
    u16 unk_3A;
    BOOL unk_3C;
    fx32 unk_40;
} UnkStruct_ov115_022622F8;

typedef struct {
    u32 unk_00;
    NNSG2dSVec2 unk_04[8];
    u16 unk_24;
    u16 unk_26;
    u32 unk_28;
} UnkStruct_ov115_02262CA4;

typedef struct {
    UnkStruct_ov115_02262DC4 unk_00;
    UnkStruct_ov115_02262DC4 unk_18;
    UnkStruct_ov115_02262DC4 unk_30;
    s32 unk_48;
} UnkStruct_ov115_02262E64;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 padding_02[2];
} UnkStruct_ov115_022612BC;

typedef struct {
    SpriteResource *unk_00[4];
    SpriteResourcesHeader unk_10;
    Sprite *unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    s32 unk_3C;
} UnkStruct_ov115_02263130;

typedef struct {
    u32 unk_00[4];
    u32 unk_10;
    u32 unk_14;
} UnkStruct_ov115_022632C8;

typedef struct {
    u16 unk_00;
    u8 unk_02;
    s8 unk_03;
} UnkStruct_ov115_022658E0;

typedef struct UnkStruct_ov115_02260D78_t {
    u32 unk_00;
    BOOL unk_04;
    s32 unk_08;
    s32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    UnkStruct_ov115_02262CA4 unk_20;
    UnkStruct_ov115_022622F8 unk_4C[96];
    UnkStruct_ov115_02261C18 unk_19CC;
    UnkStruct_ov115_02261ADC unk_1AB4;
    UnkStruct_ov115_02265AD4 unk_86DC;
    TouchPadDataBuffer unk_86EC;
    UnkStruct_ov115_02262E64 unk_8730;
    const UnkStruct_ov115_02262F50 *unk_877C;
    u16 unk_8780;
    u16 unk_8782;
    UnkStruct_ov115_022612BC unk_8784;
    BOOL unk_8788;
    UnkStruct_ov115_02263130 unk_878C;
    UnkStruct_ov115_022632C8 unk_87CC;
    UnkStruct_ov115_022658E0 unk_87E4;
} UnkStruct_ov115_02260D78;

#ifndef SDK_PORT
// DS layout check: the pointer fields are 4 bytes there (the PC build's pointers are wider)
typedef char UnkStruct_ov115_02260D78_unk_00_check[(offsetof(UnkStruct_ov115_02260D78, unk_00) == 0x0) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_20_check[(offsetof(UnkStruct_ov115_02260D78, unk_20) == 0x20) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_4C_check[(offsetof(UnkStruct_ov115_02260D78, unk_4C) == 0x4C) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_19CC_check[(offsetof(UnkStruct_ov115_02260D78, unk_19CC) == 0x19CC) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_1AB4_check[(offsetof(UnkStruct_ov115_02260D78, unk_1AB4) == 0x1AB4) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_86DC_check[(offsetof(UnkStruct_ov115_02260D78, unk_86DC) == 0x86DC) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_86EC_check[(offsetof(UnkStruct_ov115_02260D78, unk_86EC) == 0x86EC) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_8730_check[(offsetof(UnkStruct_ov115_02260D78, unk_8730) == 0x8730) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_877C_check[(offsetof(UnkStruct_ov115_02260D78, unk_877C) == 0x877C) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_8780_check[(offsetof(UnkStruct_ov115_02260D78, unk_8780) == 0x8780) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_8782_check[(offsetof(UnkStruct_ov115_02260D78, unk_8782) == 0x8782) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_8784_check[(offsetof(UnkStruct_ov115_02260D78, unk_8784) == 0x8784) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_8788_check[(offsetof(UnkStruct_ov115_02260D78, unk_8788) == 0x8788) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_878C_check[(offsetof(UnkStruct_ov115_02260D78, unk_878C) == 0x878C) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_87CC_check[(offsetof(UnkStruct_ov115_02260D78, unk_87CC) == 0x87CC) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_unk_87E4_check[(offsetof(UnkStruct_ov115_02260D78, unk_87E4) == 0x87E4) ? 1 : -1];
typedef char UnkStruct_ov115_02260D78_size_check[(sizeof(UnkStruct_ov115_02260D78) == 0x87E8) ? 1 : -1];
#endif

#endif
