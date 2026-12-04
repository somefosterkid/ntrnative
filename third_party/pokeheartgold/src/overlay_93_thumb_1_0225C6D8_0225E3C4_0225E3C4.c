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

extern __attribute__((aligned(4))) const u8 ov93_02262A54[5][4];

int ov93_0225E3C4(UnkStruct_ov117_02261280_t *param0, int param1);

int ov93_0225E3C4(UnkStruct_ov117_02261280_t *param0, int param1) {
    int v0, v1, v2;
    int v3, v4;
    int v5, v6;

    v6 = sub_0203769C();
    v3 = 0xff;
    v4 = 0xff;

    for (v5 = 0; v5 < param0->unk_00->unk_30; v5++) {
        if (param0->unk_00->unk_2C[v5] == v6) {
            v4 = v5;
        }

        if (param0->unk_00->unk_2C[v5] == param1) {
            v3 = v5;
        }
    }

    ((v3 != 0xff && v4 != 0xff) ? (void)0 : GF_AssertFail());

    for (v5 = 0; v5 < param0->unk_00->unk_30; v5++) {
        if (ov93_02262A54[param0->unk_00->unk_30][v5] == v4) {
            v1 = v5;
        }

        if (ov93_02262A54[param0->unk_00->unk_30][v5] == v3) {
            v0 = v5;
        }
    }

    v2 = v0 - v1;

    if (v2 < 0) {
        v2 += param0->unk_00->unk_30;
    }

    return v2;
}
