#include "global.h"
#include "sprite_resources_header.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "sys_task.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"
#include "pm_string.h"
#include "bg_window.h"
#include "camera.h"
#include "sprite.h"
#include "message_format.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

struct Background;

struct BgConfig;

struct Camera;

struct CameraAngle;

struct CameraLookAt;

struct CameraPerspective;

struct CameraPositionHistory;

struct G3DPipelineBuffers;

struct MessageBank;

struct MessageBankEntry;

struct NARC;

struct GF_2DGfxRawResObj;

struct GF_2DGfxRawResMan;

struct Sprite;

struct SpriteList;

struct SpriteListTemplate;

struct SpriteResource;

struct GF_2DGfxResMan;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct SysTask;

struct SysTaskQueue;

struct Window;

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

typedef struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
} G3DPipelineBuffers;

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

Sprite *Sprite_Create(const SimpleSpriteTemplate *template);

void Sprite_SetAnimActiveFlag(Sprite *sprite, BOOL animate);

void Sprite_SetAnimSpeed(Sprite *sprite, fx32 speed);






SpriteResource *AddCellOrAnimResObjFromOpenNarc(GF_2DGfxResMan *spriteResources, NARC *narc, int memberIdx, BOOL compressed, int id, GfGfxResType type, enum HeapID heapID);

void sub_0200A740(SpriteResource *spriteRes);

void CreateSpriteResourcesHeader(SpriteResourcesHeader *resourceHeader,
    int charResourceID,
    int plttResourceID,
    int cellResourceID,
    int animResourceID,
    int mcellResourceID,
    int manimResourceID,
    BOOL vramTransfer,
    int priority,
    GF_2DGfxResMan *charResources,
    GF_2DGfxResMan *plttResources,
    GF_2DGfxResMan *cellResources,
    GF_2DGfxResMan *animResources,
    GF_2DGfxResMan *mcellResources,
    GF_2DGfxResMan *manimResources);

BOOL SpriteTransfer_CreateCharTransferTask_AllocAtEnd(const SpriteResource *resource);

BOOL SpriteTransfer_CreatePlttTransferTask(const SpriteResource *resource);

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
    u16 unk_00[2];
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
} UnkStruct_ov69_0225F118;

typedef struct {
    u32 unk_00_0 : 1;
    u32 unk_00_1 : 1;
    u32 : 30;
    u32 unk_04_0 : 31;
    u32 : 1;
} UnkStruct_ov69_0225DA74;

typedef struct {
    Camera *camera;
    CameraAngle unk_04;
    fx32 unk_0C;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov69_0225DAEC;

void ov48_0225A668(UnkStruct_ov69_0225E478 *param0, s32 param1, s32 param2);

void ov48_0225AD38(UnkStruct_ov69_0225EB60 *param0);

void ov48_02259BC0(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225DA74 param1, enum HeapID heapID);

void ov69_0225DEC0(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225EF54 *param2, enum HeapID heapID);

void ov48_0225A894(UnkStruct_ov69_0225E7DC *param0, UnkStruct_ov69_0225D35C *param1, const UnkStruct_ov69_0225F118 *param2, u16 param3, enum HeapID heapID);

void ov48_0225AAAC(UnkStruct_ov69_0225EB60 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225E478 *param2, u32 param3);

void ov48_0225AAAC(UnkStruct_ov69_0225EB60 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225E478 *param2, u32 param3) {
    int v0;
    SpriteResourcesHeader v1;
    BOOL v2;
    SimpleSpriteTemplate v3 = { 0L };

    memset(param0, 0, sizeof(UnkStruct_ov69_0225EB60));

    param0->unk_30 = 2;
    param0->unk_32 = 128;

    v3.spriteList = param1->unk_04;
    v3.header = &v1;
    v3.priority = 64;
    v3.whichScreen = NNS_G2D_VRAM_TYPE_2DSUB;
    v3.heapID = (enum HeapID)(param3);

    param0->unk_6C[0][1] = AddPlttResObjFromOpenNarc(param1->unk_194[1], param1->unk_1A8, 20, 0, 0, NNS_G2D_VRAM_TYPE_2DSUB, 12, (enum HeapID)(param3));
    v2 = SpriteTransfer_CreatePlttTransferTask(param0->unk_6C[0][1]);
    ((v2) ? (void)0 : GF_AssertFail());
    sub_0200A740(param0->unk_6C[0][1]);

    for (v0 = 0; v0 < 12; v0++) {
        param0->unk_6C[v0][0] = AddCharResObjFromOpenNarc(param1->unk_194[0], param1->unk_1A8, 21 + ((v0) * 3), 0, v0, NNS_G2D_VRAM_TYPE_2DSUB, (enum HeapID)(param3));
        param0->unk_6C[v0][2] = AddCellOrAnimResObjFromOpenNarc(param1->unk_194[2], param1->unk_1A8, 22 + ((v0) * 3), 0, v0, (GfGfxResType)(2), (enum HeapID)(param3));
        param0->unk_6C[v0][3] = AddCellOrAnimResObjFromOpenNarc(param1->unk_194[3], param1->unk_1A8, 23 + ((v0) * 3), 0, v0, (GfGfxResType)(3), (enum HeapID)(param3));

        v2 = SpriteTransfer_CreateCharTransferTask_AllocAtEnd(param0->unk_6C[v0][0]);
        ((v2) ? (void)0 : GF_AssertFail());

        sub_0200A740(param0->unk_6C[v0][0]);
        CreateSpriteResourcesHeader(&v1, v0, 0, v0, v0, 0xffffffff, 0xffffffff, 0, 1, param1->unk_194[0], param1->unk_194[1], param1->unk_194[2], param1->unk_194[3], 0L, 0L);

        param0->unk_3C[v0] = Sprite_Create(&v3);

        Sprite_SetAnimActiveFlag(param0->unk_3C[v0], 1);
        Sprite_SetAnimSpeed(param0->unk_3C[v0], ((fx32)0x0000000000001000L));
    }

    ov48_0225AD38(param0);
    ov48_0225A668(param2, 0, 0);
}
