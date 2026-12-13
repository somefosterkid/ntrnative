#ifndef POKEDIAMOND_UNK_0200BB14_H
#define POKEDIAMOND_UNK_0200BB14_H

#include "global.h"

#include "unk_02008DEC.h"

struct Sprite;
struct SpriteList;
struct PaletteData;
struct NNSG2dCellTransferState;

struct UnkStruct_0200BB14_1 {
    enum HeapID heapID;
    u32 unk004;
    u32 unk008;
    struct NNSG2dCellTransferState *unk00c;
    u8 unk010[0x128];
};

struct UnkStruct_0200BB14_2 {
    struct SpriteList *unk00;
    struct UnkStruct_02008AA4_1 *unk04;
    struct UnkStruct_02008DEC_2 *unk08;
    struct UnkStruct_02008DEC_1 *unk0c[6];
    struct UnkStruct_02008DEC_5 *unk24[6];
    s32 unk3c[6];
    s32 unk54;
};

struct UnkStruct_0200BB14_3 {
    u32 unk00;
    s16 unk04;
    s16 unk06;
    u16 unk08;
    u16 unk0a;
    u32 unk0c;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 unk24;
};

struct UnkStruct_0200BB14_sub {
    NNSG2dImageProxy *unk00;
    NNSG2dCharacterData *unk04;
    NNSG2dImagePaletteProxy *unk08;
    NNSG2dCellDataBank *unk0C;
    NNSG2dAnimBankData *unk10;
    void *unk14;
    void *unk18;
    u32 unk1C;
    u8 unk20;
    u8 unk21[0x3];
};

struct UnkStruct_0200BB14_4 {
    struct SpriteList *unk00;
    struct UnkStruct_0200BB14_sub *unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u16 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
};

struct UnkStruct_0200BB14_5 {
    struct Sprite *unk00;
    struct UnkStruct_0200BB14_sub *unk04;
    struct UnkStruct_02008AA4_1 *unk08;
    u32 unk0c;
};

struct UnkStruct_0200BB14_1 *SpriteSystem_Alloc(enum HeapID heapID);
struct UnkStruct_0200BB14_2 *SpriteManager_New(struct UnkStruct_0200BB14_1 *param0);
void *SpriteSystem_GetRenderer(struct UnkStruct_0200BB14_1 *param0);
BOOL SpriteSystem_Init(struct UnkStruct_0200BB14_1 *param0, u32 *param1, u32 *param2, u32 param3);
BOOL SpriteSystem_InitSprites(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, u32 param2);
void Sprite_Delete2(struct Sprite *param0);
void SpriteSystem_DrawSprites(struct UnkStruct_0200BB14_2 *param0);
void SpriteSystem_TransferOam();
void SpriteSystem_UpdateTransfer();
void sub_0200BC40(struct UnkStruct_0200BB14_2 *param0);
void sub_0200BC4C(struct UnkStruct_0200BB14_2 *param0);
void sub_0200BC5C(struct UnkStruct_0200BB14_2 *param0);
void sub_0200BCB0(struct UnkStruct_0200BB14_1 *param0);
void sub_0200BCD0(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1);
void SpriteSystem_DestroySpriteManager(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1);
void SpriteSystem_Free(struct UnkStruct_0200BB14_1 *param0);
BOOL SpriteSystem_LoadResourceDataFromFilepaths(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, const char **param2);
struct Sprite *SpriteSystem_NewSpriteFromResourceHeader(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, struct UnkStruct_0200BB14_3 *param2);
struct Sprite *sub_0200BE74(struct UnkStruct_0200BB14_1 *param0,
    struct UnkStruct_0200BB14_2 *param1,
    u32 param2,
    s16 param3,
    s16 param4,
    s16 param5,
    u16 param6,
    u32 param7,
    u32 param8,
    u32 param9,
    u32 param10,
    u32 param11,
    u32 param12,
    u32 param13);
BOOL SpriteSystem_InitManagerWithCapacities(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, s32 *param2);
BOOL SpriteSystem_LoadCharResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6);
s32 SpriteSystem_LoadPlttResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    u32 param6,
    s32 param7);
u8 SpriteSystem_LoadPaletteBuffer(struct PaletteData *param0,
    u32 param1,
    enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param3,
    NarcId param4,
    s32 param5,
    BOOL param6,
    u32 param7,
    u32 param8,
    s32 param9);
BOOL SpriteSystem_LoadCellResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    s32 param5);
BOOL SpriteSystem_LoadAnimResObj(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    s32 param5);
struct UnkStruct_0200BB14_5 *SpriteSystem_NewSprite(
    struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1, u32 *param2);
NNSG2dImagePaletteProxy *SpriteManager_FindPlttResourceProxy(struct UnkStruct_0200BB14_2 *param0, s32 param1);
s32 sub_0200C344(struct UnkStruct_0200BB14_2 *param0, s32 param1, u32 param2);
BOOL SpriteManager_UnloadCharObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1);
BOOL SpriteManager_UnloadPlttObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1);
BOOL SpriteManager_UnloadCellObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1);
BOOL SpriteManager_UnloadAnimObjById(struct UnkStruct_0200BB14_2 *param0, u32 param1);
void SpriteSystem_FreeResourcesAndManager(struct UnkStruct_0200BB14_1 *param0, struct UnkStruct_0200BB14_2 *param1);
void Sprite_DeleteAndFreeResources(struct UnkStruct_0200BB14_5 *param0);
BOOL sub_0200C404(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6);
BOOL sub_0200C474(struct UnkStruct_02008DEC_5 *param0, struct UnkStruct_02008DEC_sub *param1);
BOOL sub_0200C4A8(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2);
BOOL sub_0200C4F4(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2);
BOOL sub_0200C548(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_5 *param1, u32 param2);
void Sprite_TickFrame(struct Sprite *param0);
void ManagedSprite_TickFrame(struct UnkStruct_0200BB14_5 *param0);
void ManagedSprite_TickNFrames(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void ManagedSprite_SetAnim(struct UnkStruct_0200BB14_5 *param0, u32 param1);
u32 ManagedSprite_GetActiveAnim(struct UnkStruct_0200BB14_5 *param0);
void sub_0200C5D8(struct Sprite *param0, u32 param1);
void ManagedSprite_SetAnimateFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C5EC(struct Sprite *param0, u32 param1);
void ManagedSprite_SetAnimationSpeed(struct UnkStruct_0200BB14_5 *param0, u32 param1);
u32 sub_0200C600(struct Sprite *param0);
u32 ManagedSprite_IsAnimated(struct UnkStruct_0200BB14_5 *param0);
void sub_0200C614(struct Sprite *param0, u16 param1);
void ManagedSprite_SetAnimationFrame(struct UnkStruct_0200BB14_5 *param0, u16 param1);
void sub_0200C628(struct Sprite *param0);
void ManagedSprite_GetAnimationFrame(struct UnkStruct_0200BB14_5 *param0);
void Sprite_SetDrawFlag2(struct Sprite *param0, u32 param1);
void ManagedSprite_SetDrawFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1);
u8 sub_0200C650(struct Sprite *param0);
u8 ManagedSprite_GetDrawFlag(struct UnkStruct_0200BB14_5 *param0);
void Sprite_SetExplicitPalette2(struct Sprite *param0, u32 param1);
void ManagedSprite_SetExplicitPalette(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C678(struct Sprite *param0, u32 param1);
void ManagedSprite_SetExplicitPaletteOffset(struct UnkStruct_0200BB14_5 *param0, u32 param1);
u8 ManagedSprite_GetExplicitPaletteOffset(struct UnkStruct_0200BB14_5 *param0);
void sub_0200C698(struct Sprite *param0, u32 param1);
u8 sub_0200C6A4(struct UnkStruct_0200BB14_5 *param0);
void ManagedSprite_SetExplicitPriority(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C6BC(struct Sprite *param0, u32 param1);
void sub_0200C6C4(struct UnkStruct_0200BB14_5 *param0, u32 param1);
u16 sub_0200C6D0(struct Sprite *param0);
u16 ManagedSprite_GetPriority(struct UnkStruct_0200BB14_5 *param0);
void Sprite_SetPositionXY(struct Sprite *param0, u32 param1, u32 param2);
void ManagedSprite_SetPositionXY(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2);
void sub_0200C720(struct Sprite *param0, u32 param1, u32 param2, u32 param3);
void ManagedSprite_SetPositionXYWithSubscreenOffset(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2, u32 param3);
void Sprite_GetPositionXY(struct Sprite *param0, u16 *param1, u16 *param2);
void ManagedSprite_GetPositionXY(struct UnkStruct_0200BB14_5 *param0, u16 *param1, u16 *param2);
void sub_0200C7AC(struct Sprite *param0, u16 *param1, u16 *param2, s32 param3);
void Sprite_GetPositionXYWithSubscreenOffset2(struct UnkStruct_0200BB14_5 *param0, u16 *param1, u16 *param2, s32 param3);
void Sprite_OffsetPositionXY(struct Sprite *param0, u32 param1, u32 param2);
void ManagedSprite_OffsetPositionXY(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2);
void sub_0200C838(struct Sprite *param0, u32 param1);
void ManagedSprite_SetAffineOverwriteMode(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C84C(struct Sprite *param0, f32 param1, f32 param2);
void ManagedSprite_SetAffineScale(struct UnkStruct_0200BB14_5 *param0, f32 param1, f32 param2);
void sub_0200C890(struct Sprite *param0, u16 param1);
void ManagedSprite_SetAffineZRotation(struct UnkStruct_0200BB14_5 *param0, u16 param1);
void sub_0200C8A4(struct Sprite *param0, u32 param1);
void ManagedSprite_OffsetAffineZRotation(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C8C8(struct Sprite *param0, u32 param1);
void ManagedSprite_SetFlipMode(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void ManagedSprite_SetAffineTranslation(struct UnkStruct_0200BB14_5 *param0, u32 param1, u32 param2);
void ManagedSprite_SetMosaicFlag(struct UnkStruct_0200BB14_5 *param0, u32 param1);
void sub_0200C904(struct Sprite *param0, u32 param1);
void ManagedSprite_SetExplicitOamMode(struct UnkStruct_0200BB14_5 *param0, u32 param1);
BOOL sub_0200C918(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6);
BOOL SpriteSystem_LoadCharResObjAtEndWithHardwareMappingType(enum HeapID *heapID,
    struct UnkStruct_0200BB14_2 *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    u32 param5,
    s32 param6);
void SpriteSystem_ReplaceCharResObj(
    enum HeapID *heapID, struct UnkStruct_0200BB14_2 *param1, NarcId param2, s32 param3, BOOL param4, s32 param5);
void SpriteSystem_ReplacePlttResObj(
    enum HeapID *heapID, struct UnkStruct_0200BB14_2 *param1, NarcId param2, s32 param3, BOOL param4, s32 param5);
struct SpriteList *SpriteManager_GetSpriteList(struct UnkStruct_0200BB14_2 *param0);

#endif // POKEDIAMOND_UNK_0200BB14_H
