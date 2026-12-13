#ifndef POKEDIAMOND_UNK_0208A300_H
#define POKEDIAMOND_UNK_0208A300_H

#include "nitro/types.h"

#include "heap.h"

struct UnkStruct_0208A300 {
    u32 unk0;
    u32 unk4;
};

struct UnkStruct_0208A300 *sub_0208A300(enum HeapID heapID);
void sub_0208A320(struct UnkStruct_0208A300 *unk);
u32 sub_0208A328(struct UnkStruct_0208A300 *unk);
void PokedexMemory_SetCurrentSpecies(struct UnkStruct_0208A300 *unk, u32 a1);
u32 PokedexMemory_GetBootMode(struct UnkStruct_0208A300 *unk);
void PokedexMemory_SetBootMode(struct UnkStruct_0208A300 *unk, u32 a1);

#endif
