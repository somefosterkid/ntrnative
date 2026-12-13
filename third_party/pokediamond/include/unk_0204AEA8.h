#ifndef POKEDIAMOND_UNK_0204AEA8_H
#define POKEDIAMOND_UNK_0204AEA8_H

#include "task.h"

struct UnkStruct_0204AEA8 {
    u32 state;
    u32 unk04;
    u32 effect;
    u32 bgm;
};

BOOL sub_0204AEA8(struct FieldTask *taskManager);
void sub_0204AEF8(struct FieldTask *taskManager, u32 a1, u32 a2);

#endif
