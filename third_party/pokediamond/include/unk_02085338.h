#ifndef POKEDIAMOND_UNK_02085338_H
#define POKEDIAMOND_UNK_02085338_H

#include "easy_chat.h"
#include "pokedex.h"
#include "save.h"

struct UnkStruct_02085338 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u32 unk_08;
    struct Pokedex *unk_0c;
    struct SaveEasyChat *unk_10;
    struct EasyChatSentence unk_14;
    u16 unk_1c[2];
    u8 padding_20[4];
};

struct UnkStruct_02085338 *EasyChatArgs_New(u8 r5, u8 r7, struct SaveData *save, enum HeapID heapID);
void EasyChatArgs_Free(struct UnkStruct_02085338 *ptr);
void EasyChatArgs_SetOneWord(struct UnkStruct_02085338 *ptr, u16 a1);
void EasyChatArgs_SetTwoWords(struct UnkStruct_02085338 *ptr, u16 a1, u16 a2);
void EasyChatArgs_SetSentence(struct UnkStruct_02085338 *ptr, const struct EasyChatSentence *a1);
void sub_020853D0(struct UnkStruct_02085338 *ptr);
void sub_020853DC(struct UnkStruct_02085338 *ptr);
u8 EasyChatArgs_IsUnmodified(struct UnkStruct_02085338 *ptr);
u8 EasyChatArgs_WasUpdated(struct UnkStruct_02085338 *ptr);
u16 EasyChatArgs_GetOneWord(struct UnkStruct_02085338 *ptr);
void EasyChatArgs_CopyTwoWordsTo(struct UnkStruct_02085338 *ptr, u16 *a1);
void sub_020853FC(struct UnkStruct_02085338 *ptr, struct EasyChatSentence *a1);
u8 EasyChatArgs_GetType(struct UnkStruct_02085338 *ptr);
u8 EasyChatArgs_GetInstructionBankEntry(struct UnkStruct_02085338 *ptr);
u32 EasyChatArgs_GetFrame(struct UnkStruct_02085338 *ptr);
struct Pokedex *EasyChatArgs_GetPokedex(struct UnkStruct_02085338 *ptr);
struct SaveEasyChat *sub_0208541C(struct UnkStruct_02085338 *ptr);
u8 EasyChatArgs_IsGameCompleted(struct UnkStruct_02085338 *ptr);
u8 sub_02085424(struct UnkStruct_02085338 *ptr);
void EasyChatArgs_GetContent(struct UnkStruct_02085338 *ptr, u16 *a1, struct EasyChatSentence *a2);
BOOL EasyChatArgs_Compare(struct UnkStruct_02085338 *ptr, const u16 *a1, const struct EasyChatSentence *a2);
void EasyChatArgs_UpdateContent(struct UnkStruct_02085338 *r5, u16 *r4, struct EasyChatSentence *r6);

#endif // POKEDIAMOND_UNK_02085338_H
