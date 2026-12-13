/* ov15_021DB818: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

extern u8 ov15_021DBA53[];

u8 ov15_021DB818(u32 arg0) {
    if (arg0 >= 0x1BU) {
        ErrorHandling_AssertFail();
    }
    return ov15_021DBA53[arg0 * 0xA];
}
