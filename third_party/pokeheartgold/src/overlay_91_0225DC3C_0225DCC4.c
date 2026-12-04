#include "global.h"
#include "sprite_resources_header.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "constants/heap.h"
#include "pm_string.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct CharTransferAllocation;

struct G3DPipelineBuffers;

struct Sprite;

struct SpriteResource;

struct SpriteResourcesHeader;

struct TouchPadDataBuffer;

struct PlayerProfile;

struct UnkStruct_ov115_02260D78_t;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

void ov91_0225DD24(UnkStruct_ov115_02261C18 *param0, u16 param1);

void ov91_0225DD50(UnkStruct_ov115_02261C18 *param0, u16 param1);

fx32 ov91_0225E044(const UnkStruct_ov115_02261C18 *param0, u16 param1);

fx32 ov91_0225E070(const UnkStruct_ov115_02261C18 *param0, u16 param1);

u16 ov91_0225E1EC(const UnkStruct_ov115_02261C18 *param0, s32 param1, s32 param2);

u16 ov91_0225E1F4(const UnkStruct_ov115_02261C18 *param0, s32 param1, s32 param2);

u16 ov91_0225E1FC(const UnkStruct_ov115_02261C18 *param0, s32 param1, s32 param2);

void ov91_0225DCC4(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261C18 *param1);

void ov91_0225DCC4(const UnkStruct_ov115_02260D78 *param0, UnkStruct_ov115_02261C18 *param1) {
    extern u16 (*const ov91_02261C58[3])(const UnkStruct_ov115_02261C18 *, s32, s32);

    u16 v1;

    switch (param0->unk_00) {
    case 1:
        param1->unk_01 = 0;
        break;

    default:
        param1->unk_01 = 1;
        break;
    }

    v1 = ov91_02261C58[param0->unk_00](param1, param0->unk_08, param0->unk_0C);
    ov91_0225DD24(param1, v1);
    param1->unk_08 = ov91_0225E044(param1, param1->unk_04);
    param1->unk_E4 = ov91_0225E070(param1, param1->unk_04);
    ov91_0225DD50(param1, param1->unk_02 + param1->unk_06);
}
