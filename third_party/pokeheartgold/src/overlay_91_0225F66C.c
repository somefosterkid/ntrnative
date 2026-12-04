#include "global.h"
#include "sprite.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "obj_char_transfer.h"
#include "pm_string.h"
#include "unk_0200A090.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct TextOBJ;
struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
struct PlayerProfile;
struct UnkStruct_02012744_t;
struct UnkStruct_02012B20_t;
struct UnkStruct_ov114_02025CAD4_t;
struct UnkStruct_ov115_02260D78_t;
typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;
void ov90_02258C38(UnkStruct_ov114_0225CAD4 *param0);
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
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
void ov91_0225D67C(UnkStruct_ov115_02261574 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0225DB0C(UnkStruct_ov115_022617E8 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0225DBE0(UnkStruct_ov115_02261ADC *param0, u32 param1);
void ov91_0225F4F8(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FA60(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FB48(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FD0C(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FEFC(UnkStruct_ov115_02261ADC *param0);
void ov91_0225FC84(UnkStruct_ov115_02261ADC *param0);
void ov91_022600FC(UnkStruct_ov115_02263DF8 *param0, NNSFndAllocator *param1);
void ov91_0226066C(UnkStruct_ov115_02261ADC *param0);
void ov91_02260CA8(UnkStruct_ov115_02264BA0 *param0);
void ov91_02260D80(UnkStruct_ov115_02261ADC *param0, UnkStruct_ov115_02264C90 *param1);
void ov91_02261070(UnkStruct_ov115_02264FA0 *param0, UnkStruct_ov115_02261ADC *param1, NNSFndAllocator *param2);
void ov91_02261790(UnkStruct_ov115_02265788 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0225F7A8(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_0226014C(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1, int param2);
void ov91_022601AC(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1, int param2);
void ov91_02260CC8(UnkStruct_ov115_02264BA0 *param0);
void ov91_022613C8(UnkStruct_ov115_022653CC *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_02261928(UnkStruct_ov115_02265788 *param0);

void ov91_0225F66C(UnkStruct_ov115_02260D78 *param0);
void ov91_0225F74C(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261ADC *param1);

void ov91_0225F66C(UnkStruct_ov115_02260D78 *param0) {
    ov91_02261790(&param0->unk_1AB4.unk_6B1C, &param0->unk_1AB4);
    ov91_0225D67C(&param0->unk_1AB4.unk_3E8, &param0->unk_1AB4);
    ov91_0225DBE0(&param0->unk_1AB4, param0->unk_10);
    ov91_0225DB0C(&param0->unk_1AB4.unk_4E8, &param0->unk_1AB4);
    ov91_0225FEFC(&param0->unk_1AB4);
    ov91_02260D80(&param0->unk_1AB4, &param0->unk_1AB4.unk_6A3C);
    ov91_02260CA8(&param0->unk_1AB4.unk_6A34);
    ov91_0226066C(&param0->unk_1AB4);
    ov91_022600FC(&param0->unk_1AB4.unk_524, &param0->unk_1AB4.unk_6BBC);
    ov91_02261070(&param0->unk_1AB4.unk_204, &param0->unk_1AB4, &param0->unk_1AB4.unk_6BBC);
    ov91_0225FC84(&param0->unk_1AB4);
    ov90_02258C38(param0->unk_1AB4.unk_754);
    ov91_0225FA60(&param0->unk_1AB4);
    ov91_0225FB48(&param0->unk_1AB4);
    ov91_0225FD0C(&param0->unk_1AB4);
    ov91_0225F4F8(&param0->unk_1AB4);

    G2_BlendNone();
    G2S_BlendNone();
}

void ov91_0225F74C(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261ADC *param1) {
    ov91_0226014C(&param1->unk_524, &param0->unk_19CC, param0->unk_00);
    ov91_022601AC(&param1->unk_524, &param0->unk_19CC, param0->unk_00);
    ov91_02260CC8(&param1->unk_6A34);
    ov91_0225F7A8(param0, param1);
    ov91_022613C8(&param1->unk_758, param1);
    ov91_02261928(&param1->unk_6B1C);
}
