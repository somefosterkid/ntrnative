/* D/P ov06 no-twin structs (o6y): the fields the hand-decompiled functions of ov06_0223A7DC / ov06_0223ACD8 use */
#ifndef DP_NOTWIN_OV06_0223A7DC_H
#define DP_NOTWIN_OV06_0223A7DC_H

#include <nitro.h>
#include <nnsys.h>

#include "constants/heap.h"
#include "field/field_system_decl.h"
#include "struct_decls/map_object.h"

#include "gx_layers.h"

typedef struct UnkStruct_ov06_02239714 {
    FieldSystem *fieldSystem;
    GXBanks banks;
    void *unk_2C; /* MotionBlur * in Platinum's UnkStruct_ov6_0223E140 */
    int unk_30;
    int unk_34;
    u32 state;
} UnkStruct_ov06_02239714;

typedef struct UnkStruct_ov06_0223AC70 {
    u8 unk_00[0xD6];
} UnkStruct_ov06_0223AC70;

typedef struct UnkStruct_ov06_0223AA78 {
    u8 unk_00[0x10];
} UnkStruct_ov06_0223AA78;

typedef struct UnkStruct_ov06_0223A7DC {
    u32 unk_00;
    UnkStruct_ov06_02239714 unk_04;
    UnkStruct_ov06_0223AC70 unk_40;
    u16 unk_116;
    u8 unk_118[4];
    UnkStruct_ov06_0223AA78 unk_11C;
    int state;
    int taskState;
} UnkStruct_ov06_0223A7DC;

typedef struct UnkStruct_ov06_0223A350 {
    fx32 value;
    u8 unk_04[0xC];
} UnkStruct_ov06_0223A350;

typedef struct UnkStruct_ov06_0223ADD4 {
    MapObject *mapObj;
    UnkStruct_ov06_0223A350 scaleX;
    UnkStruct_ov06_0223A350 offsetY;
    int counter;
    int state;
} UnkStruct_ov06_0223ADD4;

/* same layout as notwin/ov06_0223ADD4.h (dpmatch), with the 0x10-byte value tracker typed */
typedef struct UnkStruct_ov06_0223AF7C {
    u8 unk_00[0x88];
    u8 unk_88[0x50];
    int state;
    UnkStruct_ov06_0223A350 unk_DC;
    s32 unk_EC;
    s32 unk_F0;
    s32 unk_F4;
} UnkStruct_ov06_0223AF7C;

typedef struct UnkStruct_ov06_0223ACD8 {
    int state;
    u32 unk_04;
    UnkStruct_ov06_0223ADD4 unk_08;
    UnkStruct_ov06_0223AF7C unk_34;
    NNSFndAllocator allocator;
    enum HeapID heapID;
} UnkStruct_ov06_0223ACD8;

void ov06_0223AC70(UnkStruct_ov06_0223AC70 *param0);
BOOL ov06_0223AAB0(UnkStruct_ov06_0223AC70 *param0);
void ov06_0223AA78(UnkStruct_ov06_0223AC70 *param0, UnkStruct_ov06_0223AA78 *param1);
void ov06_0223A800(UnkStruct_ov06_0223A7DC *param0);
void ov06_02239714(UnkStruct_ov06_02239714 *param0);
void ov06_022396BC(UnkStruct_ov06_02239714 *param0);
int ov06_02239728(UnkStruct_ov06_02239714 *param0);
void ov06_0223ADB4(MapObject **mapObj, u32 param1, u32 param2);
void ov06_0223AF7C(UnkStruct_ov06_0223AF7C *param0, fx32 x, fx32 y, fx32 z);

void ov06_0223A350(UnkStruct_ov06_0223A350 *param0, fx32 start, fx32 end, int frames);
BOOL ov06_0223A35C(UnkStruct_ov06_0223A350 *param0, s32 frame);
BOOL ov06_0223AFF4(UnkStruct_ov06_0223AF7C *param0);
void ov06_0223ADD4(UnkStruct_ov06_0223ADD4 *param0);
BOOL ov06_0223AE28(UnkStruct_ov06_0223ADD4 *param0);
void ov06_0223B174(UnkStruct_ov06_0223AF7C *param0);

#endif /* DP_NOTWIN_OV06_0223A7DC_H */
