#include "global.h"

#include "constants/heap.h"
#include "overlay_49_unk_struct_ov70_02269800.h"
#include "filesystem.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_49_unk_struct_ov70_02269204.h"

typedef enum HeapID HeapID;

struct Field3DModelAnimation;

struct Field3dModel;

struct Field3dObject;

struct NARC;

struct UnkStruct_ov66_0222DFF8_t;

struct UnkStruct_ov70_0225C894_t;

struct UnkStruct_ov70_0225CA20_t;

struct UnkStruct_ov70_0225CC54_t;

struct UnkStruct_ov70_02260AD4_t;

struct UnkStruct_ov70_02269204_t;

typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;

typedef struct UnkStruct_ov70_02269204_t UnkStruct_ov70_02269204;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

void *GfGfxLoader_LoadFromOpenNarc(NARC *narc, u32 narcMemberIdx, BOOL compressed, enum HeapID heapID, BOOL allocAtEnd);

UnkStruct_ov70_02269204 *ov70_02269190(WiFiPlazaSystem *param0, UnkStruct_ov70_0225C894 *param1, UnkStruct_ov70_02260AD4 *param2, UnkStruct_ov70_0225CA20 *param3, enum HeapID heapID, u32 heapID2);

void ov49_02265698(UnkStruct_ov70_02269204 *param0, NARC *param1, u32 heapID);

void ov49_02265698(UnkStruct_ov70_02269204 *param0, NARC *param1, u32 heapID) {
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        param0->unk_10550[v0].dataRaw = (void *)(GfGfxLoader_LoadFromOpenNarc(param1, 129 + v0, 0, (HeapID)(heapID), 0));
        param0->unk_10550[v0].modelSet = NNS_G3dGetMdlSet(param0->unk_10550[v0].dataRaw);
        param0->unk_10550[v0].model = NNS_G3dGetMdlByIdx(param0->unk_10550[v0].modelSet, 0);
        param0->unk_10550[v0].texture = 0L;

        NNS_G3dMdlSetMdlEmiAll(param0->unk_10550[v0].model, ((GXRgb)(((31) << (0)) | ((31) << (5)) | ((31) << (10)))));
    }
}
