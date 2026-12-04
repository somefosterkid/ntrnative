#include "global.h"
#include "sprite.h"
#include "unk_0200A090.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "field/field_3d_model.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"
#include "pm_string.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"

struct BgConfig;

struct Camera;

struct CharTransferAllocation;

struct TextOBJ;

struct G3DPipelineBuffers;

struct MsgData;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct TouchPadDataBuffer;

struct PlayerProfile;

struct UnkStruct_02012744_t;

struct UnkStruct_02012B20_t;

struct UnkStruct_ov114_02025CAD4_t;

struct UnkStruct_ov115_02260D78_t;

struct Window;

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

enum TouchPadExternalBufferWriteMethod {
    TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ONLY_TOUCHES_WITH_WRAPPING = 1,
    TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_NO_WRITE,
    TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ONLY_TOUCHES_WITHOUT_WRAPPING,
    TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ALL_DATA_WITHOUT_WRAPPING,
    TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ALL_DATA_WITH_WRAPPING,
};

u32 sub_02021280(TouchPadDataBuffer *outBuffer, enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 changeThreshold);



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



void ov91_0225DCC4(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261C18 *param1);

void ov91_0225E40C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225E62C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EA7C(UnkStruct_ov115_02260D78 *param0);

BOOL ov91_0225EF70(UnkStruct_ov115_02262E64 *param0);

void ov91_0225F008(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262E64 *param1);

void ov91_0225F3D4(UnkStruct_ov115_022632C8 *param0);

u32 ov91_0225F3E4(const UnkStruct_ov115_022632C8 *param0);

BOOL ov91_0225F3E8(const UnkStruct_ov115_022632C8 *param0, u32 param1);

void ov91_0225F74C(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261ADC *param1);

void ov91_02260370(UnkStruct_ov115_02263DF8 *param0, u32 param1);

void ov91_022619E8(UnkStruct_ov115_022658E0 *param0);

void ov91_02261A00(UnkStruct_ov115_022658E0 *param0, UnkStruct_ov115_02264FA0 *param1, UnkStruct_ov115_02263DF8 *param2);

extern const u32 ov91_02261C44[3];

BOOL ov91_0225D1DC(UnkStruct_ov115_02260D78 *param0);

BOOL ov91_0225D1DC(UnkStruct_ov115_02260D78 *param0) {
    BOOL v0;

    if (param0->unk_00 < 3 - 1) {
        if (ov91_02261C44[(param0->unk_00 + 1) - 1] <= param0->unk_08) {
            param0->unk_00++;

            if (param0->unk_00 == 1) {
                ov91_022619E8(&param0->unk_87E4);
            }
        }
    }

    sub_02021280(&param0->unk_86EC, TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ONLY_TOUCHES_WITH_WRAPPING, 0);
    ov91_0225EA7C(param0);

    {
        v0 = ov91_0225EF70(&param0->unk_8730);

        if (v0 == 0) {
            ov91_0225F008(param0, &param0->unk_8730);
        }
    }

    {
        u32 v1;

        v0 = ov91_0225F3E8(&param0->unk_87CC, param0->unk_10);

        if (v0 == 1) {
            v1 = ov91_0225F3E4(&param0->unk_87CC);

            if (v1 != 0xffff) {
                ov91_02260370(&param0->unk_1AB4.unk_524, v1);
            }

            ov91_0225F3D4(&param0->unk_87CC);
        }
    }

    ov91_0225E40C(param0);
    ov91_0225DCC4(param0, &param0->unk_19CC);
    ov91_0225F74C(param0, &param0->unk_1AB4);
    ov91_0225E62C(param0);
    ov91_02261A00(&param0->unk_87E4, &param0->unk_1AB4.unk_204, &param0->unk_1AB4.unk_524);

    if (param0->unk_04 == 1) {
        param0->unk_08++;
    }

    if (param0->unk_08 >= param0->unk_0C) {
        param0->unk_08 = param0->unk_0C;
        return 1;
    }

    return 0;
}
