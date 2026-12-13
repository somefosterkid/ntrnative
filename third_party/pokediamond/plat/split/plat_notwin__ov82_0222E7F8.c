/* ov82_0222E7F8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"

#include "../notwin/ov82_0222E7F8.h"

s32 BattleTowerHttp_GetResult(void);
s32 ov82_0222D7C4(void);
s32 ov82_0222DF6C(void *, s32, s32);
s32 ov82_0222F724(void *);

s32 ov82_0222E7F8(UnkStruct_ov82_0222E7F8 *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    u32 temp_r1;

    if (ov82_0222D7C4() != 0) {
        temp_r0 = BattleTowerHttp_GetResult();
        temp_r1 = temp_r0 + 7;
        switch (temp_r1) {                          /* switch 1 */
        case 7:                                     /* switch 1 */
            ov82_0222F724(arg0);
            temp_r0_2 = arg0->unk_00->unk_18;
            switch (temp_r0_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                ov82_0222DF6C(arg0, 9, 0xB);
                break;
            case 1:                                 /* switch 2 */
                arg0->unk_1C = 0x17;
                break;
            case 2:                                 /* switch 2 */
                arg0->unk_1C = 0x1B;
                break;
            }
            break;
        case 8:                                     /* switch 1 */
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            ov82_0222F724(arg0);
            break;
        case 6:                                     /* switch 1 */
        case 9:                                     /* switch 1 */
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            ov82_0222F724(arg0);
            break;
        case 0:                                     /* switch 1 */
        case 3:                                     /* switch 1 */
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            ov82_0222F724(arg0);
            break;
        case 1:                                     /* switch 1 */
        case 5:                                     /* switch 1 */
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            ov82_0222F724(arg0);
            break;
        case 2:                                     /* switch 1 */
            NetworkError_DisplayGTSCriticalError();
            break;
        }
    }
    return 3;
}
