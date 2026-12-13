#include "main_menu/ov97_02238534.h"

#include <crypto.h>
#include <nitro.h>
#include <nitro/cht.h>
#include <nitro/wm.h>
#include <string.h>

#include "main_menu/funcptr_ov97_02238A4C.h"

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u32 unk_04;
    u8 unk_08[104];
} UnkStruct_ov97_02238AB4;

typedef struct {
    u8 unk_00[3840] ATTRIBUTE_ALIGN(32);
    WMbssDesc unk_F00 ATTRIBUTE_ALIGN(32);
    WMscanParam unk_1034 ATTRIBUTE_ALIGN(32);
    u8 unk_1054[104];
    int unk_10BC;
    CRYPTORC4Context unk_10C0;
    int unk_11C4;
    int unk_11C8;
    u16 unk_11CC;
    u16 unk_11CE;
    u16 unk_11D0;
    u16 unk_11D2;
    u32 unk_11D4;
    u32 unk_11D8;
    int unk_11DC;
    int unk_11E0;
    u8 unk_11E4[6];
    u16 unk_11EA;
    u8 *unk_11EC;
    UnkFuncPtr_ov97_02238A4C unk_11F0;
    u8 unk_11F4[1261];
} UnkStruct_ov97_022403F8;

typedef void (*WirelessManagerScanFunc)(WMBssDesc *);

static void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0);
static int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0);
void ov97_022388E0(void *param0);
BOOL ov97_02238908(void);
void ov97_0223893C(void *param0);
BOOL ov97_02238624(void);
void ov97_02238720(void *param0);
BOOL ov97_02238858(void);
void ov97_02238874(void *param0);
void ov97_0223888C(void *param0);
BOOL ov97_022389EC(void);
void ov97_02238A10(void *param0);

extern UnkStruct_ov97_022403F8 *Unk_ov97_022403F8;
extern void (*Unk_ov97_022403FC)(const char *, ...);

void ov97_02238534(int param0);

void ov97_02238584(int param0);

BOOL ov97_022385A0(void);

BOOL ov97_02238624(void);

void ov97_02238720(void *param0);

BOOL ov97_02238858(void)
{
    WMErrCode v0;

    v0 = WM_EndScan(ov97_02238874);

    if (v0 != WM_ERRCODE_OPERATING) {
        do {
            ov97_02238584(v0);
        } while (0);

        return 0;
    }

    return 1;
}

void ov97_02238874(void *param0)
{
    WMCallback *v0 = (WMCallback *)param0;

    if (v0->errcode != WM_ERRCODE_SUCCESS) {
        do {
            ov97_02238584(v0->errcode);
        } while (0);

        return;
    }

    ov97_02238534(1);
}

void ov97_0223888C(void *param0)
{
    WMCallback *v0 = (WMCallback *)param0;

    if (v0->errcode != WM_ERRCODE_SUCCESS) {
        ov97_02238534(10);
        return;
    }

    ov97_02238534(0);

    if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
        (*Unk_ov97_022403F8).unk_11F0(3);
    }
}

BOOL ov97_022388BC(void)
{
    (*Unk_ov97_022403F8).unk_11C8 = WM_ERRCODE_SUCCESS;

    if (!ov97_02238908()) {
        return 0;
    }

    return 1;
}

void ov97_022388E0(void *param0)
{
    WMindCallback *v0 = (WMindCallback *)param0;

    if (v0->errcode == WM_ERRCODE_FIFO_ERROR) {
        ov97_02238534(9);

        if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
            (*Unk_ov97_022403F8).unk_11F0(4);
        }
    }
}

BOOL ov97_02238908(void)
{
    WMErrCode v0;

    ov97_02238534(3);
    v0 = WM_Initialize(&((*Unk_ov97_022403F8).unk_00[0]), ov97_0223893C, 2);

    if (v0 != WM_ERRCODE_OPERATING) {
        do {
            ov97_02238584(v0);
        } while (0);

        ov97_02238534(10);
        return 0;
    }

    return 1;
}

void ov97_0223893C(void *param0)
{
    WMErrCode v0;
    WMCallback *v1 = (WMCallback *)param0;

    if (v1->errcode != WM_ERRCODE_SUCCESS) {
        do {
            ov97_02238584(v1->errcode);
        } while (0);

        ov97_02238534(10);
        return;
    }

    v0 = WM_SetIndCallback(ov97_022388E0);

    if (v0 != WM_ERRCODE_SUCCESS) {
        do {
            ov97_02238584(v0);
        } while (0);

        ov97_02238534(10);
        return;
    }

    ov97_02238534(1);
    (void)ov97_022385A0();
}

BOOL ov97_02238978(void)
{
    (void)(((*Unk_ov97_022403F8).unk_11C4 == 1) || (OS_Terminate(), 0));

    ov97_02238534(3);

    if (WM_End(ov97_0223888C) != WM_ERRCODE_OPERATING) {
        ov97_02238534(9);

        if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
            (*Unk_ov97_022403F8).unk_11F0(4);
        }

        return 0;
    }

    return 1;
}

BOOL ov97_022389C8(void)
{
    if ((*Unk_ov97_022403F8).unk_11C4 == 1) {
        return ov97_02238978();
    }

    return ov97_022389EC();
}

BOOL ov97_022389EC(void)
{
    WMErrCode v0;

    ov97_02238534(3);
    v0 = WM_Reset(ov97_02238A10);

    if (v0 != WM_ERRCODE_OPERATING) {
        do {
            ov97_02238584(v0);
        } while (0);

        return 0;
    }

    return 1;
}

void ov97_02238A10(void *param0)
{
    WMCallback *v0 = (WMCallback *)param0;

    if (v0->errcode != WM_ERRCODE_SUCCESS) {
        ov97_02238534(9);
        do {
            ov97_02238584(v0->errcode);
        } while (0);

        if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
            (*Unk_ov97_022403F8).unk_11F0(4);
        }

        return;
    }

    ov97_02238534(1);
    ov97_02238978();
}

BOOL ov97_02238A4C(void *param0, UnkFuncPtr_ov97_02238A4C param1, void *param2);

void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0);

int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0);

u16 ov97_02238C70(u8 *param0, u32 param1);

int ov97_02238CA0(void);

int ov97_02238D4C(void);

void *ov97_02238D54(void);
