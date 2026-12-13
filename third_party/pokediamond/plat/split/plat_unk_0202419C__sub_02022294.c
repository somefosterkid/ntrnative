#include "unk_0202419C.h"

#include <nitro.h>
#include <string.h>

typedef struct {
    BOOL unk_00;
    GXSortMode unk_04;
    GXBufferMode unk_08;
} UnkStruct_021C0788;

#if defined(SDK_PORT) || defined(NONMATCHING)
UnkStruct_021C0788 Unk_021C0788 __asm__("dp_plat_unk_0202419C_Unk_021C0788") __attribute__((weak));
#else
static UnkStruct_021C0788 Unk_021C0788;
#endif

void sub_0202419C(void)
{
    memset(&Unk_021C0788, 0, sizeof(UnkStruct_021C0788));
    Unk_021C0788.unk_00 = 0;
}

void G3_ResetG3X(void);

void G3_RequestSwapBuffers(GXSortMode param0, GXBufferMode param1);

void sub_020241CC(void);
