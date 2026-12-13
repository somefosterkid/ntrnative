/* VerifyCartridgeAuthenticity: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "crypto/sign.h"
#include "crypto/util.h"
#include "heap.h"
#include "nitro/ctrdg/common/ctrdg_common.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
u32 sDistributionCartridgeGameCodes[21] __asm__("dp_plat__root_gen4_dp_wt_w10d_build_dpmatch_src_VerifyCartridgeAuthenticity_c_sDistributionCartridgeGameCodes") __attribute__((weak));
#else
static u32 sDistributionCartridgeGameCodes[21];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
const u8 sSignaturePubKey[128] __asm__("dp_plat__root_gen4_dp_wt_w10d_build_dpmatch_src_VerifyCartridgeAuthenticity_c_sSignaturePubKey") __attribute__((weak));
#else
static const u8 sSignaturePubKey[128];
#endif
void *DistributionCartridge_Alloc(u32 size);

BOOL VerifyCartridgeAuthenticity(void)
{
    u8 data[0x4A8];
    u8 signature[0x80];
    u32 raw = CTRDG_GetAgbGameCode();
    u32 gameCode;
    gameCode = ((raw >> 0) & 255) << 24 | ((raw >> 8) & 255) << 16 | ((raw >> 16) & 255) << 8 | ((raw >> 24) & 255) << 0;

    for (int i = 0; i < sDistributionCartridgeGameCodes[i]; i++) {
        if (gameCode == sDistributionCartridgeGameCodes[i]) {
            CTRDG_Enable(1);
            CTRDG_CpuCopy8((void *)0x8100000, data, sizeof(data));
            CTRDG_CpuCopy8((void *)0x8020000, signature, sizeof(signature));
            CTRDG_Enable(0);
            CRYPTO_SetAllocator(DistributionCartridge_Alloc, Heap_Free);
            if (CRYPTO_VerifySignature(data, sizeof(data), signature, sSignaturePubKey) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
