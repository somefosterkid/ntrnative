#ifndef POKEDIAMOND_UNK_02031480_H
#define POKEDIAMOND_UNK_02031480_H

#include "global.h"

#include "MI_memory.h"
#include "heap.h"
#include "unk_0202F150.h"

void sub_02031480(enum HeapID heapID);
void sub_020314D0();
BOOL CommTool_IsInitialized();
void CommCmd_16(u8 param0, u32 param1, u8 *param2, void *param3);
void CommCmd_18(u32 param0, u32 param1, u8 *param2, void *param3);
void CommCmd_17(u32 param0, u32 param1, u8 *param2, void *param3);
void CommTiming_StartSync(u8 param0);
void sub_020315A4();
BOOL CommTiming_IsSyncState(u8 param0);
u8 CommTool_GetSyncNo(u8 index);
void sub_0203160C(u32 param0, u32 param1, u8 *param2);
u32 sub_02031628();
void sub_0203162C(u8 param0, u8 param1);
int CommList_Get(u32 param0, u8 param1);
void CommList_Refresh();
void sub_0203168C();
BOOL sub_020316AC(u32 param0, void *param1);
u8 *sub_020316E0(int param0);
void sub_02031704(u32 param0, u32 param1, void *param2);
u32 CommTool_TempDataSize();

#endif // POKEDIAMOND_UNK_02031480_H
