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
#include "system.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_02013534.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "touch_pad_data_buffer.h"
#include "unk_02013534_font_system.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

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



void ov91_0225EA98(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EC7C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EA7C(UnkStruct_ov115_02260D78 *arg0);

void ov91_0225EA7C(UnkStruct_ov115_02260D78 *arg0) {
    if (gSystem.touchHeld == 0) {
        ov91_0225EA98(arg0);
        return;
    }
    ov91_0225EC7C(arg0);
}
