#include "ov21_02254854.h"

#include "global.h"

#include "heap.h"
#include "unk_0200CA44.h"

#include "gf_rtc.h"

u8 const ov21_02254D80[] = { 0x10, 0xAF, 0x10, 0xCF };
struct PoketchButtonManager;
struct PoketchSystem;
extern struct PoketchButtonManager *PoketchButtonManager_New(void *param0, BOOL param1, void *param2, UnkStruct02254854 *param3, u32 param4);
extern void PoketechSystem_UpdateButtonManager(struct PoketchSystem *param0, struct PoketchButtonManager *param1);

extern void ov20_02254198(struct PoketchButtonManager *param0);
extern void PoketchSystem_NotifyAppUnloaded(struct PoketchSystem *param0);

extern void PoketchSystem_NotifyAppLoaded(struct PoketchSystem *param0);

extern void Poketch_InitApp(void *func1, void *func2);

static void ov21_02254840(void) {
    Poketch_InitApp(ov21_02254854, ov21_0225496C);
}

#define NitroStaticInit ov21_02254840
#include "sinit.h"

BOOL ov21_02254854(UnkStruct02254854 **param0, struct PoketchSystem *param1, u32 param2, u32 param3) {
    UnkStruct02254854 *alloced = (UnkStruct02254854 *)Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(UnkStruct02254854));
    if (alloced != NULL) {
        if (ov21_0225489C(alloced, param1, param2, param3) && SysTask_CreateOnMainQueue((SysTaskFunc)ov21_02254930, (void *)alloced, 1)) {
            *param0 = alloced;
            return TRUE;
        }
        Heap_Free(alloced);
    }
    return FALSE;
}

BOOL ov21_0225489C(UnkStruct02254854 *param0, struct PoketchSystem *param1, u32 param2, u32 param3) {
#pragma unused(param2, param3)                                             // not sure, please check
    if (ov21_02254A6C(&param0->Unk24, &param0->timeFlag))
    {
        param0->bytearray[0] = 0;
        param0->bytearray[1] = 0;
        param0->bytearray[2] = 0;
        param0->bytearray[3] = 1;
        param0->bytearray[6] = 0;
        param0->timeFlag.flag = 0;
        GF_RTC_CopyTime(&param0->timeFlag.time);
        if (param0->timeFlag.time.hour >= 0x18) {
            param0->timeFlag.time.hour = param0->timeFlag.time.hour % 0x18;
        }
        if (param0->timeFlag.time.minute >= 0x3c) {
            param0->timeFlag.time.hour = param0->timeFlag.time.hour % 0x3c;
        }
        param0->bytearray[5] = (u8)param0->timeFlag.time.minute;
        param0->Unk10 = PoketchButtonManager_New((void *)ov21_02254D80, TRUE, ov21_02254974, param0, 8);
        if (param0->Unk10 == NULL) {
            return FALSE;
        }
        param0->Unk28 = param1;
        return TRUE;
    }
    return FALSE;
}

BOOL (*const ov21_02254D84[])(UnkStruct02254854 *) = { ov21_022549A4, ov21_022549E4, ov21_02254A38 };

void ov21_02254918(UnkStruct02254854 *param0) {
    ov21_02254B04(param0->Unk24);
    ov20_02254198(param0->Unk10);
    Heap_Free((void *)param0);
}

void ov21_02254930(SysTask *task, UnkStruct02254854 *param1) {
    if (param1->bytearray[0] >= 3) {
        return;
    }
    PoketechSystem_UpdateButtonManager(param1->Unk28, param1->Unk10);
    if (!ov21_02254D84[param1->bytearray[0]](param1)) {
        return;
    }
    ov21_02254918(param1);
    SysTask_Destroy(task);
    PoketchSystem_NotifyAppUnloaded(param1->Unk28);
}

void ov21_0225496C(UnkStruct02254854 *param0) {
    param0->bytearray[2] = 1;
}

void ov21_02254974(u32 param0, u32 param1, u32 param2, UnkStruct02254854 *param3) {
#pragma unused(param0, param1)
    switch (param2) {
    case 1:
        param3->timeFlag.flag = 1;
        param3->bytearray[6] = 1;
        return;
    case 0:
        param3->timeFlag.flag = 0;
        param3->bytearray[6] = 1;
        return;
    default:
        return;
    }
}

void ov21_02254990(UnkStruct02254854 *param0, u8 param1) {
    if (param0->bytearray[2] == 0) {
        param0->bytearray[0] = param1;
    } else {
        param0->bytearray[0] = 2;
    }
    param0->bytearray[1] = 0;
}

BOOL ov21_022549A4(UnkStruct02254854 *param0) {
    switch (param0->bytearray[1]) {
    case 0:
        ov21_02254B10(param0->Unk24, 0);
        param0->bytearray[1]++;
        break;
    case 1:
        if (ov21_02254B34(param0->Unk24, 0) == FALSE) {
            break;
        }
        PoketchSystem_NotifyAppLoaded(param0->Unk28);
        ov21_02254990(param0, 1);
        break;
    default:
        break;
    }
    return FALSE;
}

BOOL ov21_022549E4(UnkStruct02254854 *param0) {
    if (param0->bytearray[2]) {
        ov21_02254990(param0, 2);
        return FALSE;
    }
    if (param0->bytearray[6]) {
        param0->bytearray[6] = 0;
        ov21_02254B10(param0->Unk24, 2);
    }
    if (ov21_02254B34(param0->Unk24, 1)) {
        param0->bytearray[5] = (u8)param0->timeFlag.time.minute;
        GF_RTC_CopyTime(&param0->timeFlag.time);
        if (param0->bytearray[5] != param0->timeFlag.time.minute) {
            ov21_02254B10(param0->Unk24, 1);
        }
    }
    return FALSE;
}

BOOL ov21_02254A38(UnkStruct02254854 *param0) {
    switch (param0->bytearray[1]) {
    case 0:
        ov21_02254B10(param0->Unk24, 3);
        param0->bytearray[1]++;
        break;
    case 1:
        if (ov21_02254B40(param0->Unk24)) {
            return TRUE;
        }
        break;
    default:
        break;
    }
    return FALSE;
}
