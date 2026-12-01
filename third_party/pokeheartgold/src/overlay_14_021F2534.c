#include "global.h"
#include "overlay_14.h"
struct UnkStruct_ov14_boxapp;

#include "sys_task.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "map_object.h"

s32 ov14_021F3488(void *, s32, s32);

void ov14_021F43F4(void *arg0, s32 arg1);

static void ov14_021F2534(void *arg0);

static void ov14_021F2534(void *arg0) {
    u32 v0;

    v0 = ((UnkStruct_ov14_boxapp *)arg0)->unk_0->unk8;
    switch (v0) {
    case 0:
        ov14_021F3488(arg0, 2, 1);
        return;
    case 1:
    case 2:
    case 3:
        ov14_021F43F4(((UnkStruct_ov14_boxapp *)arg0)->sys, 0);
        ov14_021F3488(arg0, 1, 1);
    default:
        return;
    }
}

s32 ov14_021F0254(void *, s16);

void ov14_021F2A18(struct UnkStruct_ov14_boxsys *param_1, s32 param_2, s32 param_3);

s32 ov14_021F66E8(void *, s32, s32);

int ov14_021F2574(struct UnkStruct_ov14_boxapp *arg0);

int ov14_021F2574(UnkStruct_ov14_boxapp *arg0) {
    ov14_021F2A18(arg0->sys, 9, 0);
    ov14_021F66E8(arg0, 0x25, 1);
    ov14_021F2534(arg0);
    return ov14_021F0254(arg0, 3);
}

int ov14_021F259C(struct UnkStruct_ov14_boxapp *arg0);

int ov14_021F259C(UnkStruct_ov14_boxapp *arg0) {
    ov14_021F2A18(arg0->sys, 9, 0);
    ov14_021F66E8(arg0, 0x25, 0);
    ov14_021F2534(arg0);
    return ov14_021F0254(arg0, 4);
}

void ov14_021E76B8(void *);

s32 ov14_021F0AD8(UnkStruct_ov14_boxapp *);

int ov14_021F25C4(void *arg0);

int ov14_021F25C4(void *arg0) {
    ov14_021E76B8(arg0);
    return ov14_021F0AD8(arg0);
}

s32 ov14_021F0C88(UnkStruct_ov14_boxapp *);

int ov14_021F25D4(UnkStruct_ov14_boxapp *arg0);

int ov14_021F25D4(UnkStruct_ov14_boxapp *arg0) {
    ov14_021E76B8(arg0);
    return ov14_021F0C88(arg0);
}

int ov14_021F1100(UnkStruct_ov14_boxapp *param_1, u8 param_2);

void ov14_021F40E8(UnkStruct_ov14_boxapp *param_1, s32 param_2);

int ov14_021F25E4(struct UnkStruct_ov14_boxapp *param_1);

int ov14_021F25E4(UnkStruct_ov14_boxapp *param_1) {
    ov14_021F40E8(param_1, 0);
    *((u8 *)&param_1->unk23[1]) = 1;
    *((u8 *)&param_1->unk26[3]) = 0;
    ov14_021F2A18(param_1->sys, 9, 0);
    return ov14_021F1100(param_1, 0x2f);
}

struct MapObject;

struct ObjectEventGfxRenderDetailsEntry;

typedef struct MapObject MapObject;

int ov14_021F027C(UnkStruct_ov14_boxapp *app, s8 param1);

int ov14_021F2610(UnkStruct_ov14_boxapp *app);

int ov14_021F2610(UnkStruct_ov14_boxapp *app) {
    return ov14_021F027C(app, 0);
}

int ov14_021F0910(UnkStruct_ov14_boxapp *param_1);

int ov14_021F261C(UnkStruct_ov14_boxapp *param_1);

int ov14_021F261C(UnkStruct_ov14_boxapp *param_1) {
    return ov14_021F0910(param_1);
}

int ov14_021F0A80(void *arg0);

int ov14_021F2624(void *arg0);

int ov14_021F2624(void *arg0) {
    return ov14_021F0A80(arg0);
}

int ov14_021F09BC(void *arg0);

int ov14_021F262C(void *arg0);

int ov14_021F262C(void *arg0) {
    return ov14_021F09BC(arg0);
}
