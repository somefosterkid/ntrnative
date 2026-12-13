/* TrainerInfoToRangerStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "mail.h"
#include "trainer_info.h"

#include "../notwin/ov83_0222E910.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
u16 sRangerChars[18] __asm__("dp_plat__root_gen4_dp_wt_w20u_build_dpmatch_src_TrainerInfoToRangerStrings_c_sRangerChars") __attribute__((weak));
#else
static u16 sRangerChars[18];
#endif
u16 ConvertPlatinumCharcodeToRanger(charcode_t platinumCharcode);
void TrainerIDToRangerString(u16 *dest, int id);

void TrainerInfoToRangerStrings(UnkStruct_ov83_TrainerInfoToRangerStrings *param0)
{
    const charcode_t *trainerName = TrainerInfo_Name(param0->trainerInfo);
    int i;

    for (i = 0; i < 8; i++) {
        sRangerChars[i] = ConvertPlatinumCharcodeToRanger(trainerName[i]);
    }

    TrainerIDToRangerString(&sRangerChars[8], TrainerInfo_ID_LowHalf(param0->trainerInfo));
    sRangerChars[13] = 0;
}
