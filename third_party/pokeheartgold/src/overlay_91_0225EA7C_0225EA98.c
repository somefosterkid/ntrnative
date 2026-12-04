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

BOOL PlaySE(u16 seqID);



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



void ov91_0225E2E4(UnkStruct_ov115_02260D78 *param0, const UnkStruct_ov115_02262134 *param1, u32 param2);

BOOL ov91_0225EE48(UnkStruct_ov115_02262CA4 *param0, NNSG2dSVec2 *param1);

BOOL ov91_0225EE64(UnkStruct_ov115_02262CA4 *param0, NNSG2dSVec2 *param1);

u32 ov91_0225EE88(UnkStruct_ov115_02262CA4 *param0);

void ov91_0225EE9C(UnkStruct_ov115_02260D78 *param0);

void ov91_02260400(s16 param0, s16 param1, VecFx32 *param2);

void ov91_0226045C(const VecFx32 *param0, VecFx32 *param1, u32 param2, u32 param3);

void ov91_02260E88(UnkStruct_ov115_02264C90 *param0, s32 param1, s32 param2);

void ov91_0225EA98(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EA98(UnkStruct_ov115_02260D78 *param0) {
    UnkStruct_ov115_02262134 v0;
    NNSG2dSVec2 v1;
    BOOL v2;
    NNSG2dSVec2 v3, v4;
    s32 v5;
    BOOL v6 = 0;
    fx32 v7;

    if (param0->unk_20.unk_00 == 0) {
        param0->unk_20.unk_28++;
        return;
    }

    v2 = ov91_0225EE48(&param0->unk_20, &v3);
    ((v2) ? (void)0 : GF_AssertFail());
    v2 = ov91_0225EE64(&param0->unk_20, &v4);
    ((v2) ? (void)0 : GF_AssertFail());
    v5 = ov91_0225EE88(&param0->unk_20);

    if (v5 >= 2) {
        v0.unk_00 = param0->unk_14;
        v0.unk_02 = 0;
        v1.x = (v3.x - v4.x) / v5;
        v1.y = (v3.y - v4.y) / v5;
        v0.unk_04.x = v1.x << 12;
        v0.unk_04.z = v1.y << 12;
        v0.unk_04.y = 0;

        v7 = VEC_Mag(&v0.unk_04);

        if (v7 < 0x8000) {
            if (v7 != 0) {
                VEC_Normalize(&v0.unk_04, &v0.unk_04);
                v0.unk_04.x = FX_MulInline(v0.unk_04.x, 0x8000);
                v0.unk_04.z = FX_MulInline(v0.unk_04.z, 0x8000);
            } else {
                v6 = 1;
            }
        } else if (v7 > (0x8000 + 0x16200)) {
            VEC_Normalize(&v0.unk_04, &v0.unk_04);
            v0.unk_04.x = FX_MulInline(v0.unk_04.x, 0x8000 + 0x16200);
            v0.unk_04.z = FX_MulInline(v0.unk_04.z, 0x8000 + 0x16200);
        }

        if (v6 == 0) {
            v0.unk_04.y = 0x26000;
            v0.unk_10 = VEC_Mag(&v0.unk_04);
            v0.unk_10 = FX_MulInline(v0.unk_10, ((fx32)(((0.6) > 0) ? ((0.6) * (1 << 12) + 0.5f) : ((0.6) * (1 << 12) - 0.5f))));

            VEC_Normalize(&v0.unk_04, &v0.unk_04);
            ov91_02260400(v4.x, v4.y, &v0.unk_14);

            v0.unk_14.y = ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f)));

            ov91_0226045C(&v0.unk_14, &v0.unk_14, v0.unk_00, param0->unk_10);
            ov91_0226045C(&v0.unk_04, &v0.unk_04, v0.unk_00, param0->unk_10);

            if (param0->unk_1C >= 5) {
                v0.unk_24 = 1;
            } else {
                v0.unk_24 = 0;
            }

            ov91_0225E2E4(param0, &v0, 1);
            PlaySE(1615);
        }
    } else {
        v6 = 1;
    }

    if (v6 == 1) {
        ov91_02260E88(&param0->unk_1AB4.unk_6A3C, v4.x, v4.y);
    }

    ov91_0225EE9C(param0);
    param0->unk_20.unk_28 = 0;
}
