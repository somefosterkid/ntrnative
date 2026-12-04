#include "global.h"

#include "error_handling.h"
#include "unk_02031B0C.h"

void ApricornBox_SetKurtApricorn(SaveApricornBox *apricornBox, u32 a0, u32 a1) {
    if (apricornBox->apricorns[a0] < a1) {
        GF_AssertFail();
        return;
    }
    apricornBox->kurtApricorn = a0;
    apricornBox->kurtQuantity = a1;
    ApricornBox_TakeApricorn(apricornBox, a0, a1);
}
