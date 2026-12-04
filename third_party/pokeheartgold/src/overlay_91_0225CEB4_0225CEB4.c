#include "global.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "gf_3d_loader.h"
#include "gf_3d_vramman.h"
#include "message_format.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "sprite.h"
#include "unk_02005D10.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_02013534.h"
#include "unk_020379A0.h"
#include "g2d_renderer.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"
#include "unk_02013534_font_system.h"

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;

typedef u16 charcode_t;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};


typedef struct {
    Field3dModel unk_00[5];
    Field3dModel unk_50;
    SpriteResource *unk_60[4];
    SpriteResourcesHeader unk_70;
} UnkStruct_ov115_02264A40;

typedef struct {
    Sprite *unk_00;
    Field3dObject unk_04;
    Field3dObject unk_7C;
    BOOL unk_F4;
    const UnkStruct_ov115_022622F8 *unk_F8;
    u16 unk_FC;
    u16 unk_FE;
    u16 unk_100;
    u16 unk_102;
    s16 unk_104;
} UnkStruct_ov115_022647A0;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    UnkStruct_ov115_02261304 unk_08;
} UnkStruct_ov115_02261ADC_sub1;

void ov91_0225DD50(UnkStruct_ov115_02261C18 *param0, u16 param1);

BOOL ov91_0225F25C(UnkStruct_ov115_02263130 *param0, UnkStruct_ov115_02260D78 *param1);

void ov91_022601F4(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1);

s32 ov91_0225DB18(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *);

s32 ov91_0225DB44(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *);

s32 ov91_0225DB5C(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *);

s32 ov91_0225DB7C(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *);

s32 ov91_0225DBAC(UnkStruct_ov115_022617E8 *, UnkStruct_ov115_02261ADC *);

s32 ov91_0225DBC0(UnkStruct_ov115_02261ADC *, UnkStruct_ov115_02261C18 *);

s32 ov91_0225DD20(UnkStruct_ov115_02261C18 *, s32);

s32 ov91_0225F23C(UnkStruct_ov115_02263130 *);

s32 ov91_0225F7A8(UnkStruct_ov115_02260D78 *, UnkStruct_ov115_02261ADC *);

s32 ov91_022601AC(UnkStruct_ov115_02263DF8 *, UnkStruct_ov115_02261C18 *, u32);

s32 ov91_02260218(UnkStruct_ov115_02263DF8 *, UnkStruct_ov115_02261C18 *);

s32 ov91_0226031C(UnkStruct_ov115_02263DF8 *, s32);

s32 ov91_0225CEB4(UnkStruct_ov115_02260D78 *param0, u32 param1);

s32 ov91_0225CEB4(UnkStruct_ov115_02260D78 *param0, u32 param1) {
    s32 v1;
    s32 v2;
    u32 v0;

    v2 = 1;
    if ((u32)param0->unk_1AB4.unk_4E8.unk_00 >= 4U) {
        if (param0->unk_8784.unk_01 != 0) {
            v1 = -0x78;
        } else {
            v1 = 0x78;
        }
        ov91_0225DD50(&param0->unk_19CC, (u16)(param0->unk_19CC.unk_02 + v1));
    }
    ov91_0225DBC0(&param0->unk_1AB4, &param0->unk_19CC);
    ov91_022601F4(&param0->unk_1AB4.unk_524, &param0->unk_19CC);
    ov91_02260218(&param0->unk_1AB4.unk_524, &param0->unk_19CC);
    v0 = param0->unk_1AB4.unk_4E8.unk_00;
    switch (v0) {
    case 0:
        ov91_0225F23C(&param0->unk_878C);
        param0->unk_1AB4.unk_4E8.unk_00 += 1;
        break;
    case 1:
        if (ov91_0225F25C(&param0->unk_878C, param0) == 1) {
            param0->unk_1AB4.unk_4E8.unk_00 += 1;
            sub_02037AC0(2U);
        }
        break;
    case 2:
        if (sub_02037B38(2U) != 0) {
            param0->unk_1AB4.unk_4E8.unk_00 += 1;
            param0->unk_1AB4.unk_4E8.unk_08 = 0x41;
        }
        break;
    case 3:
        param0->unk_1AB4.unk_4E8.unk_08 -= 1;
        if (param0->unk_1AB4.unk_4E8.unk_08 == 0x32) {
            PlaySE(0x619U);
        }
        if (param0->unk_1AB4.unk_4E8.unk_08 == 0x14) {
            PlaySE(0x63DU);
        }
        ov91_0226031C(&param0->unk_1AB4.unk_524, 0x1000);
        if (param0->unk_1AB4.unk_4E8.unk_08 == 0) {
            ov91_0225DB7C(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4);
            param0->unk_1AB4.unk_4E8.unk_00 = 4;
        }
        break;
    case 4:
        if (param1 == 1) {
            param0->unk_1AB4.unk_4E8.unk_00 = 5;
        }
        break;
    case 5:
        ov91_0225DB18(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4);
        PlaySE(0x5DDU);
        param0->unk_1AB4.unk_4E8.unk_00 = 6;
        break;
    case 6:
        if (ov91_0225DB44(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4) == 0) {
            param0->unk_1AB4.unk_4E8.unk_00 = 7;
        }
        break;
    case 7:
        if (ov91_0225DBAC(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4) == 0) {
            param0->unk_1AB4.unk_4E8.unk_00 = 8;
        }
        break;
    case 8:
        ov91_0225DB5C(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4);
        ov91_0225DD20(&param0->unk_19CC, 1);
        v2 = 0;
        break;
    }
    ov91_022601AC(&param0->unk_1AB4.unk_524, &param0->unk_19CC, param0->unk_00);
    ov91_0225F7A8(param0, &param0->unk_1AB4);
    return v2;
}
