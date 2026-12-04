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

struct MessageBank;

struct MessageBankEntry;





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

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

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

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov117_02266BC4;

void ov93_02261538(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1, UnkStruct_ov117_02265428 *param2);

extern void ov93_02261528(UnkStruct_ov117_02265428 *param0, s8 param1);

extern void ov93_02262540(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_02265428 *param1, UnkStruct_ov117_02266344 *param2);

extern const UnkStruct_ov117_02266BC4 ov93_02262CC4[5];

void ov93_02261354(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1);

void ov93_02261354(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1) {
    int v0, v2 = 0;

    if (param1->unk_F1 == 1) {
        return;
    }

    param1->unk_EC++;

    if (param1->unk_F2 == 0) {
        param1->unk_E4 += param1->unk_E8;
        param1->unk_F3++;

        if (param1->unk_F3 >= ov93_02262CC4[param1->unk_F4].unk_00) {
            param1->unk_F3 = 0;
            param1->unk_F0++;
            param1->unk_E4 = (360 << 12) / 12 * param1->unk_F0;
            param1->unk_F2 = ov93_02262CC4[param1->unk_F4].unk_01;
        }
    } else {
        param1->unk_F2--;

        if (param1->unk_F2 == 0) {
            if (param1->unk_F0 >= 12) {
                param1->unk_F0 = 0;
                param1->unk_F4++;

                if (param1->unk_F4 >= (sizeof(ov93_02262CC4) / sizeof(*(ov93_02262CC4)))) {
                    param1->unk_F4 = (sizeof(ov93_02262CC4) / sizeof(*(ov93_02262CC4))) - 1;
                }

                param1->unk_E8 = (360 << 12) / 12 / ov93_02262CC4[param1->unk_F4].unk_00;
            }
        }
    }

    if (param1->unk_F4 == 2 - 1) {
        for (v0 = 0; v0 < 2; v0++) {
            v2 += ov93_02262CC4[v0].unk_00 * 12 + ov93_02262CC4[v0].unk_01 * 12;
        }

        if (v2 - 15 == param1->unk_EC) {
            ov93_02261528(&param1->unk_00[1], 1);
        }
    } else if (param1->unk_F4 == 3 - 1) {
        for (v0 = 0; v0 < 3; v0++) {
            v2 += ov93_02262CC4[v0].unk_00 * 12 + ov93_02262CC4[v0].unk_01 * 12;
        }

        if (v2 - 15 == param1->unk_EC) {
            ov93_02261528(&param1->unk_00[2], 1);
        }
    }

    for (v0 = 0; v0 < 3; v0++) {
        ov93_02261538(param0, param1, &param1->unk_00[v0]);
        ov93_02262540(param0, &param1->unk_00[v0], &param1->unk_00[v0].unk_30);
    }
}
