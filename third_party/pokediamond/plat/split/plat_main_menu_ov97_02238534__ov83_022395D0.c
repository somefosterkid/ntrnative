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

void ov97_02238584(int param0)
{
    if (((*Unk_ov97_022403F8).unk_11C4 == 9) || ((*Unk_ov97_022403F8).unk_11C4 == 10)) {
        return;
    }

    (*Unk_ov97_022403F8).unk_11C8 = param0;
}

BOOL ov97_022385A0(void)
{
    Unk_ov97_022403F8->unk_11C4 != 4 ? (void)0 : OS_Terminate();

    ov97_02238534(2);

    *(u16 *)(&((*Unk_ov97_022403F8).unk_1034).bssid[4]) = 0xffff;
    *(u16 *)(&((*Unk_ov97_022403F8).unk_1034).bssid[2]) = 0xffff;
    *(u16 *)(&((*Unk_ov97_022403F8).unk_1034).bssid[0]) = 0xffff;

    if (!ov97_02238624()) {
        ov97_02238534(9);

        if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
            (*Unk_ov97_022403F8).unk_11F0(4);
        }

        return 0;
    }

    (*Unk_ov97_022403F8).unk_11CC = 2;

    if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
        (*Unk_ov97_022403F8).unk_11F0(0);
    }

    return 1;
}

BOOL ov97_02238624(void)
{
    WMErrCode v0;
    u16 v1;

    (void)(((*Unk_ov97_022403F8).unk_11C4 == 2) || (OS_Terminate(), 0));

    v1 = WM_GetAllowedChannel();

    if (v1 == 0x8000) {
        do {
            ov97_02238584(WM_ERRCODE_ILLEGAL_STATE);
        } while (0);

        return 0;
    }

    if (v1 == 0) {
        do {
            ov97_02238584(22);
        } while (0);

        return 0;
    }

    if ((*Unk_ov97_022403F8).unk_11EA >= 16) {
        int v2 = (*Unk_ov97_022403F8).unk_11EA - 16;
        int v3;

        for (v3 = 0; v3 < 13; v3++) {
            v2 = (v2 + 1) % 13;

            if (v1 & (1 << v2)) {
                break;
            }
        }

        (*Unk_ov97_022403F8).unk_11EA = (u16)(16 + v2);
        (*Unk_ov97_022403F8).unk_1034.channel = (u16)(v2 + 1);
    } else {
        (*Unk_ov97_022403F8).unk_1034.channel = (*Unk_ov97_022403F8).unk_11EA;
    }

    (*Unk_ov97_022403F8).unk_1034.maxChannelTime = 220;
    (*Unk_ov97_022403F8).unk_1034.scanBuf = &((*Unk_ov97_022403F8).unk_F00);

    if ((*Unk_ov97_022403F8).unk_11CC == 3) {
        int v4;

        for (v4 = 0; v4 < 6; v4++) {
            (*Unk_ov97_022403F8).unk_1034.bssid[v4] = (*Unk_ov97_022403F8).unk_11E4[v4];
        }
    }

    v0 = WM_StartScan(ov97_02238720, &((*Unk_ov97_022403F8).unk_1034));

    if (v0 != WM_ERRCODE_OPERATING) {
        do {
            ov97_02238584(v0);
        } while (0);

        return 0;
    }

    return 1;
}

void ov97_02238720(void *param0);

BOOL ov97_02238858(void);

void ov97_02238874(void *param0);

void ov97_0223888C(void *param0);

BOOL ov97_022388BC(void);

void ov97_022388E0(void *param0);

BOOL ov97_02238908(void);

void ov97_0223893C(void *param0);

BOOL ov97_02238978(void);

BOOL ov97_022389C8(void);

BOOL ov97_022389EC(void);

void ov97_02238A10(void *param0);

BOOL ov97_02238A4C(void *param0, UnkFuncPtr_ov97_02238A4C param1, void *param2);

void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0);

int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0);

u16 ov97_02238C70(u8 *param0, u32 param1);

int ov97_02238CA0(void);

int ov97_02238D4C(void);

void *ov97_02238D54(void);
