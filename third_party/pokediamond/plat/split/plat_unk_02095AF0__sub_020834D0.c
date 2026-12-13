#include "unk_02095AF0.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"
#include "struct_defs/struct_02029C88.h"
#include "struct_defs/struct_02095B28.h"
#include "struct_defs/struct_02095C60.h"

#include "overlay006/ov6_022489E4.h"
#include "overlay017/ov17_02252CEC.h"
#include "overlay017/struct_ov17_0224EDE0.h"

#include "communication_system.h"
#include "contest.h"
#include "heap.h"
#include "unk_020298BC.h"
#include "unk_02032798.h"

void sub_02095B2C(int param0, int param1, void *param2, void *param3);
u8 *sub_02095B04(int param0, void *param1, int param2);
static void sub_02095B30(int param0, int param1, void *param2, void *param3);
static void sub_02095B9C(int param0, int param1, void *param2, void *param3);
static void sub_02095C48(int param0, int param1, void *param2, void *param3);
static void sub_02095C98(int param0, int param1, void *param2, void *param3);
int sub_02095B24(void);
int sub_02095B28(void);

extern const CommCmdTable Unk_020F58FC[16];

void sub_02095AF0(void *param0)
{
    int v0 = sizeof(Unk_020F58FC) / sizeof(CommCmdTable);
    CommCmd_Init(Unk_020F58FC, v0, param0);
}

u8 *sub_02095B04(int param0, void *param1, int param2)
{
    Contest *v0 = param1;

    GF_ASSERT(param2 < 1024);
    return v0->unk_969[param0];
}

int sub_02095B24(void)
{
    return sizeof(UnkStruct_ov17_0224EDE0);
}

int sub_02095B28(void)
{
    return sizeof(UnkStruct_02095B28);
}

void sub_02095B2C(int param0, int param1, void *param2, void *param3)
{
    return;
}

void sub_02095B30(int param0, int param1, void *param2, void *param3);

BOOL sub_02095B5C(Contest *param0, int param1, const UnkStruct_02029C88 *param2);

void sub_02095B9C(int param0, int param1, void *param2, void *param3);

BOOL sub_02095BEC(Contest *param0, UnkStruct_02029C88 **param1);

void sub_02095C48(int param0, int param1, void *param2, void *param3);

BOOL sub_02095C60(UnkStruct_02095C60 *param0, u32 param1);

void sub_02095C98(int param0, int param1, void *param2, void *param3);

BOOL sub_02095CA8(UnkStruct_02095C60 *param0, int param1);
