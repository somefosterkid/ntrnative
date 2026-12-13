#ifndef POKEDIAMOND_ov21_02254A6C_H
#define POKEDIAMOND_ov21_02254A6C_H

#include "nitro/types.h"

#include "RTC_api.h"

typedef struct UnkStruct02254A6C UnkStruct02254A6C;

struct Ov21TimeFlag {
    RTCTime time;
    u32 flag;
};

struct UnkStruct02254A6C {
    struct Ov21TimeFlag *Unk00;
    struct BgConfig *Unk04;
    u32 Unk08[1];
    u32 Unk0C;
    u8 padding0[0x20];
    u32 Unk30[1];
};

typedef struct UnkOverlayStruct1 {
    u32 number;
    BOOL (*func)(u32 param0, void *param1);
    u32 Unk08;
} UnkOverlayStruct1; // todo should probably be in ov 20 header

BOOL ov21_02254A6C(UnkStruct02254A6C **param0, struct Ov21TimeFlag *param1);
void ov21_02254AD4(void *param0, void *param1);
void ov21_02254B04(void *param0);
void ov21_02254B10(UnkStruct02254A6C *param0, u32 param1);
BOOL ov21_02254B34(void *param0, u32 param1);
BOOL ov21_02254B40(void *param0);
BOOL ov21_02254B4C(void *param0);
BOOL ov21_02254B60(u32 param0, void *param1);
BOOL ov21_02254BF4(u32 param0, void *param1);
BOOL ov21_02254C14(u32 param0, void *param1);
BOOL ov21_02254C40(u32 param0, void *param1);
void ov21_02254C5C(UnkStruct02254A6C *param0);

#endif // POKEDIAMOND_ov21_02254A6C_H
