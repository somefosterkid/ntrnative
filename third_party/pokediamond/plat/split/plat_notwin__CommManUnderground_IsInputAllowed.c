/* CommManUnderground_IsInputAllowed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/CommManUnderground_IsInputAllowed.h"

extern const UnkStruct_CommManUnderground_IsInputAllowed_1 UNK_020F5848;
extern UnkStruct_CommManUnderground_IsInputAllowed *sFieldCommMan;

BOOL CommManUnderground_IsInputAllowed(void)
{
    UnkStruct_CommManUnderground_IsInputAllowed_1 sp = UNK_020F5848;
    u32 val = sFieldCommMan->unk_34;
    u32 *p;

    if (sFieldCommMan == NULL) {
        return 0;
    }
    if (*sp.unk_00 != 0) {
        p = sp.unk_00;
        do {
            if (val == *p) {
                return 1;
            }
            p++;
        } while (*p != 0);
    }
    return 0;
}
