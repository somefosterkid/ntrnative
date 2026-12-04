#include "global.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "msgdata.h"
#include "struct_defs/resdat_narc_structs.h"

struct CameraPositionHistory;

struct CharTransferAllocation;

struct Field3DModelAnimation;

struct Field3dModel;

struct Field3dObject;

struct MessageBank;

struct MessageBankEntry;

struct NARC;





struct SPLEmitter;


struct SPLParticle;




struct SaveBlockInfo;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct UnkStruct_ov117_02261280_t;

int ov93_0225E45C(UnkStruct_ov117_02261280_t *param0, int param1);

enum SaveBlockID {
    SAVE_BLOCK_ID_NORMAL = 0,
    SAVE_BLOCK_ID_BOXES,

    SAVE_BLOCK_ID_MAX
};

typedef struct SaveBlockInfo {
    u8 saveBlockID;
    u8 sectorStartPos;
    u8 sectorsInUse;
    u32 offset;
    u32 size;
} SaveBlockInfo;

typedef struct SavePageInfo {
    int pageID;
    u32 size;
    u32 location;
    u16 checksum;
    u16 blockID;
} SavePageInfo;

typedef struct SaveDataBody {
    u8 data[(0x1000) * 32];
} SaveDataBody;

typedef struct SaveDataState {
    BOOL fullSaveMode;
    int startBlock;
    int currentBlock;
    int endBlock;
    s32 lockID;
    int mainSequence;
    u32 globalCounterBackup;
    u32 blockCounterBackup[SAVE_BLOCK_ID_MAX];
    volatile BOOL locked;
} SaveDataState;

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

void sub_02018030(Field3dModel *model, NARC *narc, u32 memberIndex, u32 heapID);

void sub_020180BC(Field3DModelAnimation *anim, const Field3dModel *model, NARC *narc, u32 memberIndex, enum HeapID heapID, NNSFndAllocator *allocator);

void sub_020180E8(Field3DModelAnimation *anim, const Field3dModel *model, void *data, NNSFndAllocator *allocator);

void sub_02018198(Field3DModelAnimation *anim, fx32 frame);

void sub_020181B0(Field3dObject *obj, Field3dModel *model);

void sub_020182A0(Field3dObject *obj, BOOL visible);

void sub_020182A8(Field3dObject *obj, fx32 x, fx32 y, fx32 z);

void sub_020182C4(Field3dObject *obj, fx32 x, fx32 y, fx32 z);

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

u16 sub_0203769C(void);

extern const struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
} ov93_02262AF0[4];

void ov93_0225DD2C(UnkStruct_ov117_02261280_t *param0, NARC *param1);

void ov93_0225DD2C(UnkStruct_ov117_02261280_t *param0, NARC *param1) {
    int v0, v1;
    UnkStruct_ov117_02261F08 *v2 = &param0->unk_D8;
    UnkStruct_ov117_02261C2C *v3 = &param0->unk_13A0;
    int v4;
    void *v5 = 0L;

    v4 = ov93_0225E45C(param0, sub_0203769C());

    sub_02018030(&v2->unk_00, param1, ov93_02262AF0[v4].unk_00, HEAP_ID_117);
    sub_020181B0(&v2->unk_10, &v2->unk_00);
    sub_020182A8(&v2->unk_10, ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f))), ((fx32)(((-25) > 0) ? ((-25) * (1 << 12) + 0.5f) : ((-25) * (1 << 12) - 0.5f))), ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f))));
    sub_020182C4(&v2->unk_10, ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))), ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))), ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))));
    sub_020182A0(&v2->unk_10, 1);
    sub_02018030(&v2->unk_88[0], param1, ov93_02262AF0[v4].unk_04, HEAP_ID_117);
    sub_02018030(&v2->unk_88[1], param1, ov93_02262AF0[v4].unk_08, HEAP_ID_117);
    sub_02018030(&v2->unk_88[2], param1, ov93_02262AF0[v4].unk_0C, HEAP_ID_117);
    sub_02018030(&v2->unk_88[3], param1, ov93_02262AF0[v4].unk_10, HEAP_ID_117);

    for (v0 = 0; v0 < 8; v0++) {
        for (v1 = 0; v1 < 4; v1++) {
            if (v5 == 0L) {
                sub_020180BC(&v2->unk_C8[v0][v1].unk_7C, &v2->unk_88[v1], param1, 35 + v1, (enum HeapID)(117), &param0->unk_A8);
                v5 = v2->unk_C8[v0][v1].unk_7C.fileDataRaw;
            } else {
                sub_020180E8(&v2->unk_C8[v0][v1].unk_7C, &v2->unk_88[v1], v5, &param0->unk_A8);
            }

            sub_02018198(&v2->unk_C8[v0][v1].unk_7C, 0);
        }
    }

    sub_02018030(&v3->unk_00, param1, 30, HEAP_ID_117);
    sub_020181B0(&v3->unk_10, &v3->unk_00);
    sub_020182A8(&v3->unk_10, ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f))), ((fx32)(((-25) > 0) ? ((-25) * (1 << 12) + 0.5f) : ((-25) * (1 << 12) - 0.5f))), ((fx32)(((0) > 0) ? ((0) * (1 << 12) + 0.5f) : ((0) * (1 << 12) - 0.5f))));
    sub_020182C4(&v3->unk_10, ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))), ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))), ((fx32)(((1.00f) > 0) ? ((1.00f) * (1 << 12) + 0.5f) : ((1.00f) * (1 << 12) - 0.5f))));
    sub_020182A0(&v3->unk_10, 1);
}
