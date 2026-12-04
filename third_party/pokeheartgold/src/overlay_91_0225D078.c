#include "global.h"
#include "sprite.h"
#include "unk_0200A090.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "bg_window.h"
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
void ov90_02258CB0(UnkStruct_ov114_0225CAD4 *param0);
void StartBrightnessTransition(u16 stepCount, s16 targetBrightness, s16 startBrightness, int planeMask, u32 screenSelect);
BOOL IsBrightnessTransitionActive(u32 screenSelect);
typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;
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
void ov91_0225DBE4(UnkStruct_ov115_02261ADC *param0);
BOOL ov91_0225DBF4(UnkStruct_ov115_02261ADC *param0);
BOOL ov91_0225DC24(UnkStruct_ov115_02261ADC *param0);
void ov91_0225DD50(UnkStruct_ov115_02261C18 *param0, u16 param1);
void ov91_0225E40C(UnkStruct_ov115_02260D78 *param0);
void ov91_0225E648(UnkStruct_ov115_02260D78 *param0);
void ov91_0225E6B0(UnkStruct_ov115_02260D78 *param0);
BOOL ov91_0225E6D0(const UnkStruct_ov115_02260D78 *param0);
void ov91_0225EE9C(UnkStruct_ov115_02260D78 *param0);
void ov91_0225F7A8(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261ADC *param1);
void ov91_022601AC(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1, int param2);
void ov91_022601C8(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1);
void ov91_022601F4(UnkStruct_ov115_02263DF8 *param0, const UnkStruct_ov115_02261C18 *param1);
void ov91_02261890(UnkStruct_ov115_02265788 *param0);
void ov91_02261928(UnkStruct_ov115_02265788 *param0);
void ov91_02261B10(UnkStruct_ov115_022658E0 *param0);

BOOL ov91_0225D078(UnkStruct_ov115_02260D78 *param0, u32 param1);

BOOL ov91_0225D078(UnkStruct_ov115_02260D78 *param0, u32 param1) {
    BOOL v0;
    BOOL v1 = 1;
    s32 v2;

    switch (param0->unk_1AB4.unk_504.unk_00) {
    case 0:

        ov91_0225E6B0(param0);
        ov91_0225EE9C(param0);

        StartBrightnessTransition(24, -14, 0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD, (1 << SCREEN_SUB));

        ov91_0225DBE4(&param0->unk_1AB4);
        ov90_02258CB0(param0->unk_1AB4.unk_754);
        ov91_02261B10(&param0->unk_87E4);
        ov91_02261890(&param0->unk_1AB4.unk_6B1C);

        param0->unk_1AB4.unk_504.unk_00++;
        break;
    case 1:
        v0 = 1;

        if (ov91_0225DBF4(&param0->unk_1AB4) == 0) {
            v0 = 0;
        }

        ov91_0225E40C(param0);
        ov91_0225E648(param0);

        if (ov91_0225E6D0(param0) == 1) {
            v0 = 0;
        }

        if (ov91_0225DC24(&param0->unk_1AB4) == 0) {
            v0 = 0;
        }

        if (IsBrightnessTransitionActive(1 << SCREEN_SUB) == 0) {
            v0 = 0;
        }

        if ((v0 == 1) && (param1 == 1)) {
            param0->unk_1AB4.unk_504.unk_04 = 0;
            param0->unk_1AB4.unk_504.unk_00++;
        }
        break;
    case 2:
        param0->unk_1AB4.unk_504.unk_04++;

        if (param0->unk_1AB4.unk_504.unk_04 >= 64) {
            param0->unk_1AB4.unk_504.unk_00++;
        }
        break;
    case 3:
        v1 = 0;
        break;
    }

    if (param0->unk_8784.unk_01) {
        v2 = -120;
    } else {
        v2 = 120;
    }

    ov91_0225DD50(&param0->unk_19CC, param0->unk_19CC.unk_02 + v2);
    ov91_022601C8(&param0->unk_1AB4.unk_524, &param0->unk_19CC);
    ov91_022601F4(&param0->unk_1AB4.unk_524, &param0->unk_19CC);
    ov91_022601AC(&param0->unk_1AB4.unk_524, &param0->unk_19CC, param0->unk_00);
    ov91_0225F7A8(param0, &param0->unk_1AB4);
    ov91_02261928(&param0->unk_1AB4.unk_6B1C);

    return v1;
}
