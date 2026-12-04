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
#include "unk_02014DA0.h"

struct BgConfig;

struct Camera;

struct CameraPositionHistory;

struct CharTransferAllocation;

struct Field3dObject;

struct MessageBank;

struct MessageBankEntry;





struct SPLEmitter;


struct SPLParticle;




struct SaveBlockInfo;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SpriteManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct SysTask;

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

void ov93_0225E898(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022626B0 *param1);

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

void SpriteSystem_DrawSprites(SpriteManager *spriteMan);

void SpriteSystem_UpdateTransfer(void);

void ov93_0225FE80(UnkStruct_ov117_02261280_t *param0, BgConfig *param1, UnkStruct_ov117_02263DAC *param2);

void ov93_0225FFF8(UnkStruct_ov117_02261280_t *param0);

BOOL ov93_02260660(UnkStruct_ov117_02261280_t *param0);

BOOL ov93_02260A30(UnkStruct_ov117_02261280_t *param0);

void ov93_02261354(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1);

void ov93_02261D1C(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_02265C3C *param1);

void ov93_02262034(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_02265EC8 *param1);

void sub_020181EC(Field3dObject *obj);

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

void Camera_SetStaticPtr(Camera *camera);

void Camera_PushLookAtToNNSGlb(void);

void Camera_ApplyPerspectiveType(const u8 projection, Camera *camera);

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

int sub_0201543C(void);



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

void sub_020399FC(int unused_0, BgConfig *bgConfig);

void Thunk_G3X_Reset(void);

void RequestSwap3DBuffers(GXSortMode param0, GXBufferMode param1);

void ov93_0225E03C(UnkStruct_ov117_02261280_t *param0);

void ov93_0225E0A4(UnkStruct_ov117_02261280_t *param0);

void ov93_0225D07C(SysTask *param0, void *param1);

void ov93_0225D07C(SysTask *param0, void *param1) {
    UnkStruct_ov117_02261280_t *v0 = param1;
    VecFx32 v1, v2;
    MtxFx33 v3;

    v1.x = ((fx32)0x0000000000001000L);
    v1.y = ((fx32)0x0000000000001000L);
    v1.z = ((fx32)0x0000000000001000L);

    v2.x = 0;
    v2.y = 0;
    v2.z = 0;

    MTX_Identity33(&v3);

    ov93_02262034(v0, &v0->unk_15A8);
    ov93_02261354(v0, &v0->unk_1468);
    ov93_02261D1C(v0, &v0->unk_1560);
    ov93_0225FFF8(v0);
    ov93_0225FE80(v0, v0->unk_2C, &v0->unk_1428);
    ov93_02260660(v0);
    ov93_0225E03C(v0);
    ov93_02260A30(v0);

    {
        Thunk_G3X_Reset();
        Camera_SetStaticPtr(v0->camera1);
        Camera_ApplyPerspectiveType(1, v0->camera1);
        Camera_PushLookAtToNNSGlb();

        NNS_G3dGlbLightVector((GXLightId)(0), 0, -((fx32)0x0000000000001000L), 0);
        NNS_G3dGlbLightColor((GXLightId)(0), ((GXRgb)(((28) << (0)) | ((28) << (5)) | ((28) << (10)))));
        NNS_G3dGlbMaterialColorDiffAmb(((GXRgb)(((31) << (0)) | ((31) << (5)) | ((31) << (10)))), ((GXRgb)(((31) << (0)) | ((31) << (5)) | ((31) << (10)))), 0);
        NNS_G3dGlbMaterialColorSpecEmi(((GXRgb)(((31) << (0)) | ((31) << (5)) | ((31) << (10)))), ((GXRgb)(((31) << (0)) | ((31) << (5)) | ((31) << (10)))), 0);
        NNS_G3dGlbSetBaseTrans(&v2);
        NNS_G3dGlbSetBaseRot(&v3);
        NNS_G3dGlbSetBaseScale(&v1);
        NNS_G3dGlbFlush();

        ov93_0225E898(v0, v0->unk_D4);
        NNS_G3dGePushMtx();

        {
            sub_020181EC(&v0->unk_13A0.unk_10);
            sub_020181EC(&v0->unk_D8.unk_10);
            ov93_0225E0A4(v0);
        }

        NNS_G3dGePopMtx(1);
    }

    {
        int v4;

        Thunk_G3X_Reset();
        v4 = sub_0201543C();

        if (v4 > 0) {
            Thunk_G3X_Reset();
        }

        sub_02015460();
    }

    SpriteSystem_DrawSprites(v0->unk_28);
    SpriteSystem_UpdateTransfer();
    RequestSwap3DBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    sub_020399FC(117, v0->unk_2C);
}
