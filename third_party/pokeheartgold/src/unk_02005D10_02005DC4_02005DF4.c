#include "global.h"

#include "sound.h"
#include "sound_radio.h"

u16 GF_GetBankBySeqNo(int seqID);

int GF_NNS_SndPlayerGetSeqNo(NNSSndHandle *handle);

void sub_020051A4(u32, u32);

#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL sub_02006C14(u32, u32, u32, u32, u16, u8);
#else
BOOL sub_02006C14(u32, u32, u32, u32, u32, u32);
#endif

BOOL sub_02005DF4(u32 param_1, u32 param_2, u32 param_3);

BOOL sub_02005DF4(u32 param_1, u32 param_2, u32 param_3) {
    u16 *puVar1;
    u32 uVar2;

    GF_SdatGetAttrPtr(0x13);
    puVar1 = GF_SdatGetAttrPtr(0x20);
    uVar2 = GF_GetBankBySeqNo(GF_NNS_SndPlayerGetSeqNo(GF_GetSoundHandle(0)));
    sub_020051A4(param_1, uVar2);
    SndRadio_StopSeq(0);
    uVar2 = GF_GetBankBySeqNo(*puVar1);
    return sub_02006C14(param_3, 0xffffffff, uVar2, 0xffffffff, param_1, 1);
}
