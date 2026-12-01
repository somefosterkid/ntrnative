#ifndef POKEHEARTGOLD_UNK_02023694_H
#define POKEHEARTGOLD_UNK_02023694_H

#include "constants/heap.h"

#include "billboard.h"

void BillboardLists_Create(int count, enum HeapID heapID);
void BillboardLists_Delete(void);
void BillboardLists_Draw(void);
void sub_02023910(void *arg0);
void sub_02023EA4(Billboard *billboard, u8 draw);
NNSG3dResMdl *sub_02023F90(const Billboard *billboard);

#endif // POKEHEARTGOLD_UNK_02023694_H
