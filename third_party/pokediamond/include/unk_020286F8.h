#ifndef POKEDIAMOND_UNK_020286F8_H
#define POKEDIAMOND_UNK_020286F8_H

#include "nitro/types.h"

#include "save.h"
#include "string16.h"

struct UnkSaveStruct_020286F8 {
    u16 unk_0[8];
    u16 unk_10[8];
    u8 unk_20;
    u8 unk_21;
    u8 filler_22[2];
    u32 unk_24;
    u32 unk_28;
};

u32 sub_020286F8(void);
void sub_02028700(struct UnkSaveStruct_020286F8 *ptr, int a, int b);
void sub_02028724(struct UnkSaveStruct_020286F8 *ptr);
void sub_02028754(struct UnkSaveStruct_020286F8 *ptr, u32 n);
u32 RecordMixedRNG_GetEntrySeed(struct UnkSaveStruct_020286F8 *ptr, u32 i);
void sub_02028788(struct UnkSaveStruct_020286F8 *ptr, u32 i, u32 j);
u32 RecordMixedRNG_GetRand(struct UnkSaveStruct_020286F8 *ptr);
u16 *RecordMixedRNG_GetEntryName(struct UnkSaveStruct_020286F8 *ptr, u32 i, u32 j);
void RecordMixedRNG_GetEntryNameAsString(struct UnkSaveStruct_020286F8 *ptr, u32 i, u32 j, struct String *k);
void sub_020287EC(struct UnkSaveStruct_020286F8 *ptr, u32 i, u32 j);
u8 sub_020287F8(struct UnkSaveStruct_020286F8 *ptr, u32 i);
u8 sub_02028804(struct UnkSaveStruct_020286F8 *ptr, u32 i);
void sub_02028810(struct UnkSaveStruct_020286F8 *ptr, u32 i, u32 j);
struct UnkSaveStruct_020286F8 *SaveData_GetRecordMixedRNG(struct SaveData *save);
BOOL RecordMixedRNG_IsEntryValid(struct UnkSaveStruct_020286F8 *ptr, u32 i);
BOOL sub_02028840(struct UnkSaveStruct_020286F8 *ptr, int i);
BOOL RecordMixedRNG_DoesCollectionContainGroup(struct UnkSaveStruct_020286F8 *ptr, const u16 *str);
BOOL RecordMixedRNG_IsEntryEmpty(struct UnkSaveStruct_020286F8 *ptr);
BOOL RecordMixedRNG_AreEntriesEqual(struct UnkSaveStruct_020286F8 *ptr, struct UnkSaveStruct_020286F8 *ptr2);

#endif // POKEDIAMOND_UNK_020286F8_H
