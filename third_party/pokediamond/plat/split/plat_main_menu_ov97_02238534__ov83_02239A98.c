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

#if defined(SDK_PORT) || defined(NONMATCHING)
extern UnkStruct_ov97_022403F8 *Unk_ov97_022403F8 __asm__("dp_plat_main_menu_ov97_02238534_Unk_ov97_022403F8");
#else
extern UnkStruct_ov97_022403F8 *Unk_ov97_022403F8;
#endif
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

BOOL ov83_02239A98(void *param0, UnkFuncPtr_ov97_02238A4C param1, void *param2)
{
    Unk_ov97_022403F8 = (UnkStruct_ov97_022403F8 *)(((uintptr_t)param2 + 31) / 32 * 32);
    (*Unk_ov97_022403F8).unk_11C4 = 0;
    (*Unk_ov97_022403F8).unk_11CC = 1;
    (*Unk_ov97_022403F8).unk_11EC = (u8 *)param0;
    (*Unk_ov97_022403F8).unk_11D0 = 0;
    (*Unk_ov97_022403F8).unk_11D2 = 0;
    (*Unk_ov97_022403F8).unk_11F0 = param1;
    (*Unk_ov97_022403F8).unk_11EA = 16 + 0;
    (*Unk_ov97_022403F8).unk_10BC = 0;
    (*Unk_ov97_022403F8).unk_11E0 = -1;

    return ov97_022388BC();
}

void ov97_02238AB4(UnkStruct_ov97_02238AB4 *param0);

int ov97_02238B34(UnkStruct_ov97_02238AB4 *param0);

u16 ov97_02238C70(u8 *param0, u32 param1);

int ov97_02238CA0(void);

int ov97_02238D4C(void);

void *ov97_02238D54(void);
