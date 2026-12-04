#include "global.h"

typedef struct LocalMapObject LocalMapObject;

s32 sub_020632B0(LocalMapObject *, s32, s32, s16, s8, s16, u16);

s32 MapObjectMovementCmd105_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd105_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 1, 5, 1, 0xF, 3);
    return 1;
}

s32 MapObjectMovementCmd105_Step2(LocalMapObject *arg0);

s32 MapObjectMovementCmd105_Step2(LocalMapObject *arg0) {
    sub_020632B0(arg0, 4, 0, 0, 3, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd105_Step4(LocalMapObject *arg0);

s32 MapObjectMovementCmd105_Step4(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, -5, 0, 0xF, 3);
    return 1;
}

s32 MapObjectMovementCmd105_Step6(LocalMapObject *arg0);

s32 MapObjectMovementCmd105_Step6(LocalMapObject *arg0) {
    sub_020632B0(arg0, -2, 0, -3, 0, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd105_Step8(LocalMapObject *arg0);

s32 MapObjectMovementCmd105_Step8(LocalMapObject *arg0) {
    sub_020632B0(arg0, -4, 1, -4, 2, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd106_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd106_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 2, 1, 0, 3, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd106_Step2(LocalMapObject *arg0);

s32 MapObjectMovementCmd106_Step2(LocalMapObject *arg0) {
    sub_020632B0(arg0, -1, 0, 5, 1, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd106_Step4(LocalMapObject *arg0);

s32 MapObjectMovementCmd106_Step4(LocalMapObject *arg0) {
    sub_020632B0(arg0, -3, 0, 0, 2, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd106_Step6(LocalMapObject *arg0);

s32 MapObjectMovementCmd106_Step6(LocalMapObject *arg0) {
    sub_020632B0(arg0, -3, 0, 0, 2, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 3, 1, -1, 3, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step2(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step2(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, 4, 1, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step4(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step4(LocalMapObject *arg0) {
    sub_020632B0(arg0, -4, 0, 0, 2, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step6(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step6(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, -1, -4, 0, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step8(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step8(LocalMapObject *arg0) {
    sub_020632B0(arg0, 1, 1, -3, 0, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step10(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step10(LocalMapObject *arg0) {
    sub_020632B0(arg0, 3, 0, 0, 3, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd107_Step12(LocalMapObject *arg0);

s32 MapObjectMovementCmd107_Step12(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, 4, 1, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd109_Step12(LocalMapObject *arg0);

s32 MapObjectMovementCmd109_Step12(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, 5, 1, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd108_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd108_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 2, 1, 5, 1, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd110_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd110_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 2, 1, 4, 1, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd108_Step2(LocalMapObject *arg0);

s32 MapObjectMovementCmd108_Step2(LocalMapObject *arg0) {
    sub_020632B0(arg0, 1, 0, 5, 1, 0xC, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step0(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, 2, 1, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step2(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step2(LocalMapObject *arg0) {
    sub_020632B0(arg0, 2, 0, 0, 3, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step4(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step4(LocalMapObject *arg0) {
    sub_020632B0(arg0, 3, 0, 0, 3, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step6(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step6(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, 2, 1, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step10(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step10(LocalMapObject *arg0) {
    sub_020632B0(arg0, -3, 0, 0, 2, 9, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step14(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step14(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, -2, 0, 6, 3);
    return 1;
}

s32 MapObjectMovementCmd111_Step16(LocalMapObject *arg0);

s32 MapObjectMovementCmd111_Step16(LocalMapObject *arg0) {
    sub_020632B0(arg0, 0, 0, -3, 0, 9, 3);
    return 1;
}
