#ifndef POKEDIAMOND_UNK_02008DEC_H
#define POKEDIAMOND_UNK_02008DEC_H

#include "global.h"

#include "NNS_g2d.h"
#include "filesystem.h"

struct Resource;
struct ResourceCollection;

struct UnkStruct_02008DEC_sub {
    struct Resource *unk00;
    u32 unk04;
    void *unk08;
};

struct UnkStruct_02008DEC_1 {
    struct ResourceCollection *unk00;
    struct UnkStruct_02008DEC_sub *unk04;
    s32 unk08;
    u32 unk0C;
    s32 unk10;
};

struct UnkStruct_02008DEC_2 {
    union {
        struct UnkStruct_02008DEC_3 *unk00_3;
        struct UnkStruct_02008DEC_4 *unk00_4;
    };
    s32 unk04;
    u32 unk08;
    u8 unk0C;
};

struct UnkStruct_02008DEC_3 {
    s32 unk00;
    u8 unk04[0x40];
    u32 unk44;
    u32 unk48;
};

struct UnkStruct_02008DEC_4 {
    NarcId unk00;
    s32 unk04;
    BOOL unk08;
    s32 unk0C;
    u32 unk10;
    u32 unk14;
};

struct UnkStruct_02008DEC_5 {
    struct UnkStruct_02008DEC_sub **unk00;
    s32 unk04;
    s32 unk08;
};

struct CharTransferTaskTemplate {
    NNSG2dCharacterData *data;
    u32 vramType;
    u32 resourceID;
    BOOL atEnd;
};

struct PlttTransferTaskTemplate {
    NNSG2dPaletteData *data;
    u32 vramType;
    u32 plttIndex;
    u32 resourceID;
};

struct CharacterData_02008DEC {
    NNSG2dCharacterData *chData;
    u32 unk04;
};

struct PaletteData_02008DEC {
    NNSG2dPaletteData *plttData;
    u32 unk04;
    u32 unk08;
};

struct CellDataBank_02008DEC {
    NNSG2dCellDataBank *cellBank;
};

struct AnimBank_02008DEC {
    NNSG2dAnimBankData *bankData;
};

struct UnkStruct_02008DEC_1 *SpriteResourceCollection_New(u32 param0, s32 param1, enum HeapID heapID);
void SpriteResourceCollection_Delete(struct UnkStruct_02008DEC_1 *param0);
struct UnkStruct_02008DEC_sub *sub_02008E6C(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_2 *param1,
    s32 param2,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_02008F34(struct UnkStruct_02008DEC_1 *param0,
    NarcId param1,
    s32 param2,
    BOOL param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_02008F90(struct UnkStruct_02008DEC_1 *param0,
    NarcId param1,
    s32 param2,
    BOOL param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID,
    BOOL param7);
struct UnkStruct_02008DEC_sub *sub_02008FEC(struct UnkStruct_02008DEC_1 *param0,
    NarcId param1,
    s32 param2,
    BOOL param3,
    s32 param4,
    u32 param5,
    u32 param6,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_0200904C(struct UnkStruct_02008DEC_1 *param0,
    NarcId param1,
    s32 param2,
    BOOL param3,
    s32 param4,
    u32 param5,
    u32 param6,
    enum HeapID heapID,
    BOOL param8);
struct UnkStruct_02008DEC_sub *sub_020090AC(struct UnkStruct_02008DEC_1 *param0,
    NarcId param1,
    s32 param2,
    BOOL param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID);
void sub_020090FC(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_sub *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    enum HeapID heapID);
void SpriteResourceCollection_ModifyPalette(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_sub *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_020091E0(struct UnkStruct_02008DEC_1 *param0,
    NARC *param1,
    u32 param2,
    u32 param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_0200923C(struct UnkStruct_02008DEC_1 *param0,
    NARC *param1,
    u32 param2,
    u32 param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID,
    u32 param7);
struct UnkStruct_02008DEC_sub *sub_02009298(struct UnkStruct_02008DEC_1 *param0,
    NARC *param1,
    u32 param2,
    u32 param3,
    s32 param4,
    u32 param5,
    u32 param6,
    enum HeapID heapID);
struct UnkStruct_02008DEC_sub *sub_020092F8(struct UnkStruct_02008DEC_1 *param0,
    NARC *param1,
    u32 param2,
    u32 param3,
    s32 param4,
    u32 param5,
    u32 param6,
    enum HeapID heapID,
    u32 param8);
struct UnkStruct_02008DEC_sub *sub_02009358(struct UnkStruct_02008DEC_1 *param0,
    NARC *param1,
    u32 param2,
    u32 param3,
    s32 param4,
    u32 param5,
    enum HeapID heapID);
s32 SpriteResourceCollection_Extend(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_2 *param1,
    struct UnkStruct_02008DEC_5 *param2,
    enum HeapID heapID);
void sub_020093DC(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_2 *param1,
    s32 param2,
    s32 param3,
    struct UnkStruct_02008DEC_5 *param4,
    enum HeapID heapID);
struct UnkStruct_02008DEC_5 *SpriteResourceList_New(s32 param0, enum HeapID heapID);
void SpriteResourceList_Delete(struct UnkStruct_02008DEC_5 *param0);
u32 SpriteResourceCollection_IsIDUnused(struct UnkStruct_02008DEC_1 *param0, s32 param1);
void SpriteResource_ReleaseData(struct UnkStruct_02008DEC_sub *param0);
void SpriteResourceCollection_Remove(struct UnkStruct_02008DEC_1 *param0, struct UnkStruct_02008DEC_sub *param1);
void sub_020094C4(struct UnkStruct_02008DEC_1 *param0);
struct UnkStruct_02008DEC_sub *SpriteResourceCollection_Find(struct UnkStruct_02008DEC_1 *param0, s32 param1);
s32 SpriteResource_GetID(struct UnkStruct_02008DEC_sub *param0);
NNSG2dCharacterData *sub_02009544(struct UnkStruct_02008DEC_sub *param0);
NNSG2dPaletteData *SpriteResource_GetPaletteFade(struct UnkStruct_02008DEC_sub *param0);
NNSG2dCellDataBank *sub_02009574(struct UnkStruct_02008DEC_sub *param0);
NNSG2dAnimBankData *sub_0200958C(struct UnkStruct_02008DEC_sub *param0);
void *sub_020095A4(struct UnkStruct_02008DEC_sub *param0);
void *sub_020095BC(struct UnkStruct_02008DEC_sub *param0);
u32 sub_020095D4(struct UnkStruct_02008DEC_sub *param0);
u32 sub_020095E4(struct UnkStruct_02008DEC_sub *param0);
u32 sub_02009610(struct UnkStruct_02008DEC_sub *param0);
void sub_02009630(struct UnkStruct_02008DEC_sub *param0, u32 param1);
u32 SpriteResourceTable_Size(void);
struct UnkStruct_02008DEC_2 *SpriteResourceTable_GetArrayElement(struct UnkStruct_02008DEC_2 *param0, s32 param1);
void SpriteResourceTable_LoadFromBinary(u32 *param0, struct UnkStruct_02008DEC_2 *param1, enum HeapID heapID);
void SpriteResourceTable_Clear(struct UnkStruct_02008DEC_2 *param0);
s32 SpriteResourceTable_GetCount(struct UnkStruct_02008DEC_2 *param0);
s32 SpriteResourceTable_GetEntryID(struct UnkStruct_02008DEC_2 *param0, s32 param1);
s32 SpriteResourceTable_GetNARCEntryMemberIndex(struct UnkStruct_02008DEC_2 *param0, s32 param1);
BOOL SpriteResourceTable_IsNARCEntryCompressed(struct UnkStruct_02008DEC_2 *param0, s32 param1);
u32 SpriteResourceTable_GetEntryVRAMType(struct UnkStruct_02008DEC_2 *param0, s32 param1);
u32 SpriteResourceTable_GetPaletteIndex(struct UnkStruct_02008DEC_2 *param0, s32 param1);
struct UnkStruct_02008DEC_sub *sub_020097D0(struct UnkStruct_02008DEC_1 *param0);
void sub_020097FC(
    struct UnkStruct_02008DEC_sub *param0, u32 param1, u32 param2, u32 param3, enum HeapID heapID);
struct CharacterData_02008DEC *sub_0200986C(void *param0, u32 param1, enum HeapID heapID);
struct PaletteData_02008DEC *sub_0200988C(void *param0, u32 param1, u32 param2, enum HeapID heapID);
struct CellDataBank_02008DEC *sub_020098B0(void *param0, enum HeapID heapID);
struct AnimBank_02008DEC *sub_020098CC(void *param0, enum HeapID heapID);
void *sub_020098E8(void *param0, enum HeapID heapID);
void *sub_02009904(void *param0, enum HeapID heapID);
void sub_02009920(struct UnkStruct_02008DEC_sub *param0);
void *sub_02009934(struct UnkStruct_02008DEC_sub *param0);
void sub_0200994C(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_sub *param1,
    void *param2,
    s32 param3,
    u32 param4,
    u32 param5,
    u32 param6,
    enum HeapID heapID);
void sub_02009978(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_sub *param1,
    NarcId param2,
    s32 param3,
    BOOL param4,
    s32 param5,
    u32 param6,
    u32 param7,
    u32 param8,
    enum HeapID heapID,
    BOOL param10);
void sub_020099B0(struct UnkStruct_02008DEC_1 *param0,
    struct UnkStruct_02008DEC_sub *param1,
    NARC *param2,
    u32 param3,
    u32 param4,
    s32 param5,
    u32 param6,
    u32 param7,
    u32 param8,
    enum HeapID heapID,
    u32 param10);
s32 sub_020099E8(struct UnkStruct_02008DEC_4 *param0);
void *sub_02009A04(NARC *param0, u32 param1, u32 param2, enum HeapID heapID, u32 param4);
u32 SpriteTransfer_RequestChar(struct UnkStruct_02008DEC_sub *param0);
void sub_02009A90(struct UnkStruct_02008DEC_5 *param0);
u32 sub_02009AC4(struct UnkStruct_02008DEC_sub *param0);
u32 SpriteTransfer_RequestCharAtEnd(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_RequestCharListAtEnd(struct UnkStruct_02008DEC_5 *param0);
u32 SpriteTransfer_RequestCharAtEndWithHardwareMappingType(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_ReplaceCharData(struct UnkStruct_02008DEC_sub *param0, struct UnkStruct_02008DEC_sub *param1);
void sub_02009BE8(struct UnkStruct_02008DEC_sub *param0);
void sub_02009C0C(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_ResetCharTransferList(struct UnkStruct_02008DEC_5 *param0);
NNSG2dImageProxy *sub_02009C5C(struct UnkStruct_02008DEC_sub *param0);
NNSG2dImageProxy *sub_02009C80(struct UnkStruct_02008DEC_sub *param0, struct UnkStruct_02008DEC_sub *param1);
void SpriteTransfer_DeleteCharTransfer(NNSG2dImageProxy *param0);
u32 SpriteTransfer_RequestPlttWholeRange(struct UnkStruct_02008DEC_sub *param0);
void sub_02009D34(struct UnkStruct_02008DEC_5 *param0);
u32 SpriteTransfer_RequestPlttFreeSpace(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_RequestPlttFreeSpaceList(struct UnkStruct_02008DEC_5 *param0);
void SpriteTransfer_ReplacePlttData(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_ResetPlttTransfer(struct UnkStruct_02008DEC_sub *param0);
void SpriteTransfer_ResetPlttTransferList(struct UnkStruct_02008DEC_5 *param0);
NNSG2dImagePaletteProxy *SpriteTransfer_GetPaletteProxy(struct UnkStruct_02008DEC_sub *param0, NNSG2dImageProxy *param1);
s32 SpriteTransfer_GetPlttOffset(struct UnkStruct_02008DEC_sub *param0, u32 param1);

#endif // POKEDIAMOND_UNK_02008DEC_H
