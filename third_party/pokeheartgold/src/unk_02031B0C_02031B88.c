#include "global.h"

#include "error_handling.h"
#include "unk_02031B0C.h"

u8 ApricornBox_TakeApricorn(SaveApricornBox *apricornBox, s32 apricorn, u32 amount) {
    u8 count;

    if (apricorn >= 7) {
        GF_AssertFail();
        return 0U;
    }
    count = apricornBox->apricorns[apricorn];
    if (count >= amount) {
        apricornBox->apricorns[apricorn] = count - amount;
    }
    return apricornBox->apricorns[apricorn];
}

int ApricornBox_CountApricorn(SaveApricornBox *apricornBox, u32 a1) {
    u8 *new_var;
    unsigned int new_var2;
    if ((6 + 1) <= ((s32)a1)) {
        GF_AssertFail();
        return 0;
    }
    new_var = apricornBox->apricorns;
    new_var2 = new_var[a1];
    return (u32)((u8)new_var2);
}
