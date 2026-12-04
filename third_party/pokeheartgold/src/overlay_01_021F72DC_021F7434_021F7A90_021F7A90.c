#include "global.h"

#include "billboard_state.h"
#include "billboard.h"

typedef struct LocalMapObject LocalMapObject;


void sub_02023EE0(Billboard *billboard, int animNum);

int sub_02023F04(Billboard *billboard, fx32 numFrames);

void sub_02023F40(Billboard *billboard, fx32 animFrameNum);

int ov01_021F9344(const LocalMapObject *param0);


int ov01_021FA44C(int param0);


void ov01_021F7A90(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

typedef struct {
    fx32 a[7];
} ov01_02208A64_Array;

extern const ov01_02208A64_Array ov01_02208A64;

void ov01_021F7A90(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3) {
    if (param3 != param2->unk_02) {
        int v0 = ov01_021FA44C(param3);

        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);

        param2->unk_00 = 0;
    }

    if (param2->unk_03 != 0x6) {
        param2->unk_00 = 0;
    }

    if (ov01_021F9344(mapObj) == 0) {
        ov01_02208A64_Array v1 = ov01_02208A64;

        sub_02023F04(param1, v1.a[param2->unk_00]);
        param2->unk_00++;

        if (v1.a[param2->unk_00] == 0) {
            param2->unk_00 = 0;
        }
    }
}

void ov01_021F7B14(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

typedef struct {
    fx32 a[4];
} ov01_02208A08_Array;

extern const ov01_02208A08_Array ov01_02208A08;

void ov01_021F7B14(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3) {
    if (param3 != param2->unk_02) {
        int v0 = ov01_021FA44C(param3);

        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);

        param2->unk_00 = 0;
    }

    if (param2->unk_03 != 0x7) {
        param2->unk_00 = 0;
    }

    if (ov01_021F9344(mapObj) == 0) {
        ov01_02208A08_Array v1 = ov01_02208A08;

        sub_02023F04(param1, v1.a[param2->unk_00]);
        param2->unk_00++;

        if (v1.a[param2->unk_00] == 0) {
            param2->unk_00 = 0;
        }
    }
}

void ov01_021F7B90(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3);

typedef struct {
    fx32 a[8];
} ov01_02208A80_Array;

extern const ov01_02208A80_Array ov01_02208A80;

void ov01_021F7B90(LocalMapObject *mapObj, Billboard *param1, UnkStruct_ov5_021EB2EC *param2, int param3) {
    if (param3 != param2->unk_02) {
        int v0 = ov01_021FA44C(param3);

        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);

        param2->unk_00 = 0;
    }

    if (param2->unk_03 != 0x8) {
        param2->unk_00 = 0;
    }

    if (ov01_021F9344(mapObj) == 0) {
        ov01_02208A80_Array v1 = ov01_02208A80;

        sub_02023F04(param1, v1.a[param2->unk_00]);

        param2->unk_00++;
        if (v1.a[param2->unk_00] == 0) {
            param2->unk_00 = 0;
        }
    }
}
