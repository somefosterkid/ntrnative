#include "global.h"

#include "map_object.h"
#include "overlay_01_021F944C.h"
#include "billboard.h"
#include "billboard_gfx_sequence.h"

void ov01_021F8400(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F847C(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F8374(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F82F0(LocalMapObject *mapObj);

extern const MapObjectBillboardStateFuncE ov01_02208AE4[12];

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov01_021F7F54(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F7FC8(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F801C(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F80C4(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F7C80(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

void ov01_021F79A0(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

// The asm cuts this table at ov01_02208B0C (the last two entries are that table's first two).
extern const MapObjectBillboardStateFuncE ov01_02208AE4[12];
#endif

void ov01_021F8C88(LocalMapObject *mapObj, Billboard *billboard);

void ov01_021F82F0(LocalMapObject *mapObj);

void sub_02023EE0(Billboard *billboard, int animNum);

int sub_02023F04(Billboard *billboard, fx32 numFrames);

void sub_02023F40(Billboard *billboard, fx32 animFrameNum);

typedef struct {
    int v[4];
} ov01_02208A38_t;

extern const ov01_02208A38_t ov01_02208A38;

void ov01_021F8374(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3);

int sub_02023EF4(const Billboard *billboard);

int ov01_021F9344(const LocalMapObject *param0);

int ov01_021FA464(int dir);

void ov01_021F8400(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3) {
    int v0 = ov01_021FA464(param3);

    if ((param3 != param2->unk_00) || (param2->unk_02 != 0x0)) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    } else if (param2->unk_02 != 10) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    } else if (sub_02023EF4(param1) != v0) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    }

    if (ov01_021F9344(mapObj) == 0) {
        sub_02023F04(param1, FX32_ONE / 2);
    }
}

void ov01_021F847C(LocalMapObject *mapObj, Billboard *param1, MapObjectBillboardWorkE *param2, int param3) {
    int v0 = ov01_021FA464(param3);

    if (param3 != param2->unk_00) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    } else if (param2->unk_02 != 11) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    } else if (sub_02023EF4(param1) != v0) {
        sub_02023EE0(param1, v0);
        sub_02023F40(param1, 0);
    }

    if (ov01_021F9344(mapObj) == 0) {
        sub_02023F04(param1, FX32_ONE);
    }
}

void ov01_021F84F4(LocalMapObject *mapObj);

extern const MapObjectBillboardStateFuncE ov01_022089E8[4];

void ov01_021F8708(LocalMapObject *mapObj, Billboard *billboard, int facing);

void ov01_021F84F4(LocalMapObject *mapObj);
