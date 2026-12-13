#include "overlay005/ov5_021F0EB0.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"

#include "camera.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct {
    enum HeapID heapID;
    int unk_04;
    int unk_08;
    int unk_0C;
    fx32 unk_10;
    fx32 unk_14;
    fx32 unk_18;
    u32 unk_1C;
    fx32 unk_20;
    u32 unk_24;
    fx32 unk_28;
    FieldSystem *fieldSystem;
    Camera *camera;
} UnkStruct_ov5_021F0FB8;

void ov5_021F0F2C(SysTask *param0, void *param1);
void ov5_021F0FB8(UnkStruct_ov5_021F0FB8 *param0);
void ov5_021F0FC8(UnkStruct_ov5_021F0FB8 *param0);
void ov5_021F0FE0(UnkStruct_ov5_021F0FB8 *param0);
int ov5_021F0FF8(UnkStruct_ov5_021F0FB8 *param0);

extern void (*const Unk_ov5_0220020C[4])(UnkStruct_ov5_021F0FB8 *);

SysTask *ov5_021F0EB0(FieldSystem *fieldSystem, enum HeapID heapID);

BOOL ov5_021F0EF0(SysTask *param0);

void ov5_021F0EFC(SysTask *param0);

void ov5_021F0F10(SysTask *param0, int param1, fx32 param2, u32 param3);

void ov5_021F0F2C(SysTask *param0, void *param1);

void ov5_021F0F40(UnkStruct_ov5_021F0FB8 *param0);

void ov5_021F0F48(UnkStruct_ov5_021F0FB8 *param0);

void ov5_021F0F80(UnkStruct_ov5_021F0FB8 *param0);

void ov5_021F0FB8(UnkStruct_ov5_021F0FB8 *param0);

void ov5_021F0FC8(UnkStruct_ov5_021F0FB8 *param0);

void ov5_021F0FE0(UnkStruct_ov5_021F0FB8 *param0);

int ov5_021F0FF8(UnkStruct_ov5_021F0FB8 *param0);

void (*const Unk_ov5_0220020C[4])(UnkStruct_ov5_021F0FB8 *) = {
    ov5_021F0F40,
    ov5_021F0F48,
    ov5_021F0F80,
};
