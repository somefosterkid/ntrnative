/* ov11_02230C68: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov11_02230C68.h"

void *ov11_02230C68(void *arg0) {
    u32 temp_r1;
    u32 temp_r1_2;
    UnkStruct_ov11_02230C68 *var_r0;

    var_r0 = arg0;
    temp_r1 = var_r0->unk_2400;
    switch (temp_r1) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
    case 1:                                         /* switch 1 */
    case 2:                                         /* switch 1 */
    case 3:                                         /* switch 1 */
    case 4:                                         /* switch 1 */
    case 5:                                         /* switch 1 */
        temp_r1_2 = var_r0->unk_240C;
        switch (temp_r1_2) {                        /* switch 2 */
        case 0:                                     /* switch 2 */
        case 1:                                     /* switch 2 */
            return NULL;
        case 2:                                     /* switch 2 */
            return (void *)1;
        case 3:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
            return (void *)2;
        default:                                    /* switch 2 */
            return var_r0;
        }
        break;
    default:                                        /* switch 1 */
        var_r0 = NULL;
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return var_r0;
    }
}
