#include "global.h"
#include "sprite_resources_header.h"
#include "overlay_91_unk_struct_ov115_02261_c18.h"
#include "overlay_91_unk_struct_ov115_02261_adc.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"
#include "pm_string.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "touch_pad_data_buffer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"

struct CameraPerspective;

struct CameraPositionHistory;

struct CharTransferAllocation;

struct G3DPipelineBuffers;

struct MessageBank;

struct MessageBankEntry;

struct Sprite;

struct SpriteResource;

struct SpriteResourcesHeader;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct TouchPadDataBuffer;

struct PlayerProfile;

struct UnkStruct_ov115_02260D78_t;

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

typedef struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
} G3DPipelineBuffers;

u32 MTRandom(void);

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

typedef struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
} StringTemplateArgHeader;

typedef struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
} StringTemplateArg;

extern void ov91_0225E728(const UnkStruct_ov115_022622F8 *param0, VecFx32 *param1);

extern void ov91_0225EA54(UnkStruct_ov115_022622F8 *param0, const VecFx32 *param1);

void ov91_0225E7E8(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2, fx32 param3, BOOL param4);

void ov91_0225E7E8(UnkStruct_ov115_022622F8 *param0, UnkStruct_ov115_02260D78 *param1, BOOL param2, fx32 param3, BOOL param4) {
    fx32 v1;
    VecFx32 v2;
    u32 v3;

    if (param2) {
        param0->unk_04.unk_04.x = -param0->unk_04.unk_04.x;
        param0->unk_04.unk_04.z = -param0->unk_04.unk_04.z;

        if (param4) {
            v3 = MTRandom();

            if ((((param0->unk_04.unk_04.x) < 0) ? (-(param0->unk_04.unk_04.x)) : (param0->unk_04.unk_04.x)) <= (((param0->unk_04.unk_04.z) < 0) ? (-(param0->unk_04.unk_04.z)) : (param0->unk_04.unk_04.z))) {
                v1 = FX_MulInline(param0->unk_04.unk_04.z, ((fx32)(((1.0f) > 0) ? ((1.0f) * (1 << 12) + 0.5f) : ((1.0f) * (1 << 12) - 0.5f))));

                if ((v3 % 2) == 1) {
                    param0->unk_04.unk_04.x = -v1;
                } else {
                    param0->unk_04.unk_04.x = v1;
                }
            } else {
                v1 = FX_MulInline(param0->unk_04.unk_04.x, ((fx32)(((1.0f) > 0) ? ((1.0f) * (1 << 12) + 0.5f) : ((1.0f) * (1 << 12) - 0.5f))));

                if ((v3 % 2) == 1) {
                    param0->unk_04.unk_04.z = -v1;
                } else {
                    param0->unk_04.unk_04.z = v1;
                }
            }
        }
    }

    param0->unk_04.unk_10 = FX_MulInline(param0->unk_04.unk_10, param3);
    param0->unk_02 = 0;
    param0->unk_00 = 5;

    ov91_0225E728(param0, &v2);
    ov91_0225EA54(param0, &v2);

    param0->unk_02++;
}
