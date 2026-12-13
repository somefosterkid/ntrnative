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

void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0);
int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0);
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

void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0)
{
    int v0;

    (*Unk_ov97_022403F8).unk_10BC = 0;
    (*Unk_ov97_022403F8).unk_11CC = 3;
    (*Unk_ov97_022403F8).unk_11CE = param0->unk_00;
    (*Unk_ov97_022403F8).unk_11D4 = param0->unk_04;
    (*Unk_ov97_022403F8).unk_11D0 = (u16)(((*Unk_ov97_022403F8).unk_11D4 - 1) / (WM_SIZE_USER_GAMEINFO - 8) + 1);
    (*Unk_ov97_022403F8).unk_11D2 = 0;
    (*Unk_ov97_022403F8).unk_11D8 = 0;

    for (v0 = 0; v0 < (*Unk_ov97_022403F8).unk_11D0; v0++) {
        (*Unk_ov97_022403F8).unk_11F4[v0] = 0;
    }
}

int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0)
{
    if (((*Unk_ov97_022403F8).unk_11CE != param0->unk_00) || ((*Unk_ov97_022403F8).unk_11D4 != param0->unk_04)) {
        if ((*Unk_ov97_022403F8).unk_11D8++ >= 16) {
            ov97_02238AB4(param0);

            if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
                (*Unk_ov97_022403F8).unk_11F0(5);
            }
        } else {
            return 0;
        }
    }

    if (param0->unk_02 == 0xffff) {
        MI_CpuCopy32(&(param0->unk_08[0]), &((*Unk_ov97_022403F8).unk_1054[0]), (WM_SIZE_USER_GAMEINFO - 8));
        (*Unk_ov97_022403F8).unk_10BC = 1;
    } else {
        (*Unk_ov97_022403F8).unk_11DC = param0->unk_02;

        if (param0->unk_02 >= (*Unk_ov97_022403F8).unk_11D0) {
            if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
                (*Unk_ov97_022403F8).unk_11F0(4);
            }

            ov97_02238534(9);
        }

        if ((*Unk_ov97_022403F8).unk_11F4[param0->unk_02] == 0) {
            (*Unk_ov97_022403F8).unk_11F4[param0->unk_02] = 1;

            if (param0->unk_02 == (*Unk_ov97_022403F8).unk_11D0 - 1) {
                MI_CpuCopy32(&(param0->unk_08[0]), &((*Unk_ov97_022403F8).unk_11EC[param0->unk_02 * (WM_SIZE_USER_GAMEINFO - 8)]), (*Unk_ov97_022403F8).unk_11D4 - param0->unk_02 * (WM_SIZE_USER_GAMEINFO - 8));
            } else {
                MI_CpuCopy32(&(param0->unk_08[0]), &((*Unk_ov97_022403F8).unk_11EC[param0->unk_02 * (WM_SIZE_USER_GAMEINFO - 8)]), (WM_SIZE_USER_GAMEINFO - 8));
            }

            (*Unk_ov97_022403F8).unk_11D2++;

            if ((*Unk_ov97_022403F8).unk_11D2 == (*Unk_ov97_022403F8).unk_11D0) {
                if ((*Unk_ov97_022403F8).unk_11F0 != NULL) {
                    (*Unk_ov97_022403F8).unk_11F0(2);
                }

                return 1;
            }
        }
    }

    return 0;
}

u16 ov97_02238C70(u8 *param0, u32 param1)
{
    u16 v0, v1;
    u16 *v2 = (u16 *)param0;

    v0 = 0;

    for (v1 = 0; v1 < param1 / 2; v1++) {
        v0 += v2[v1];
        v0 = (u16)((v0 << 1) | (v0 >> 15));
    }

    return v0;
}

int ov97_02238CA0(void)
{
    {
        u16 v0[4];
        u16 *v1;

        v1 = (u16 *)&((*Unk_ov97_022403F8).unk_11E4[0]);
        v0[0] = v1[0];
        v0[3] = v1[1];
        v0[2] = v1[2];
        v0[1] = (*Unk_ov97_022403F8).unk_11CE;

        {
            int v2;
            u16 v5 = 0x3fa2;

            for (v2 = 0; v2 < 4; v2++) {
                v0[v2] = v0[v2] ^ v5;
                v5 = v0[v2];
            }
        }

        {
            u8 *v3 = (u8 *)&(v0[0]);
            int v4;

            for (v4 = 0; v4 < 8; v4++) {
                (void)0;
            }
        }

        CRYPTO_RC4Init(&((*Unk_ov97_022403F8).unk_10C0), &(v0[0]), 8);
        CRYPTO_RC4Encrypt(&((*Unk_ov97_022403F8).unk_10C0), (*Unk_ov97_022403F8).unk_11EC, (*Unk_ov97_022403F8).unk_11D4, (*Unk_ov97_022403F8).unk_11EC);

        MI_CpuClear32(&((*Unk_ov97_022403F8).unk_10C0), sizeof((*Unk_ov97_022403F8).unk_10C0));
    }

    return ov97_02238C70((*Unk_ov97_022403F8).unk_11EC, (*Unk_ov97_022403F8).unk_11D4) == (*Unk_ov97_022403F8).unk_11CE;
}

int ov97_02238D4C(void)
{
    return sizeof(UnkStruct_ov97_022403F8) + 32;
}

void *ov97_02238D54(void)
{
    if ((*Unk_ov97_022403F8).unk_10BC) {
        return &((*Unk_ov97_022403F8).unk_1054[0]);
    }

    return NULL;
}
