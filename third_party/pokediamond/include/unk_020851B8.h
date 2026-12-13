#ifndef POKEDIAMOND_UNK_020851B8_H
#define POKEDIAMOND_UNK_020851B8_H

#include "nitro/types.h"

struct UnkStruct_020851B8 {
    u32 flags[2];
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
};

struct UnkStruct_020851B8 *BerryTagData_Alloc(u8 heapID);
void BerryTagData_Add(struct UnkStruct_020851B8 *param0, u16 param1, BOOL param2);
void BerryTagData_SetScroll(struct UnkStruct_020851B8 *param0, u8 param1, u8 param2, u8 param3);
void sub_02085200(struct UnkStruct_020851B8 *param0, u16 param1);
u8 BerryTagData_Contains(struct UnkStruct_020851B8 *param0, u16 param1);
void BerryTagData_GetScroll(struct UnkStruct_020851B8 *param0, u8 *param1, u8 *param2);

#endif // POKEDIAMOND_UNK_020851B8_H
