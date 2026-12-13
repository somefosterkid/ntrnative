#ifndef POKEDIAMOND_UNK_02064E4C_H
#define POKEDIAMOND_UNK_02064E4C_H

#include "msgdata.h"
#include "string16.h"

void MapHeader_LoadString(struct MsgData *msgData, u16 map_sec, struct String *dest);
void MapHeader_LoadName(u32 map_no, enum HeapID heapID, struct String *dest);

#endif
