#include "global.h"

#include "unk_02031B0C.h"

extern const u16 _020F68D0[7]; // Kurt's ball item per apricorn

int ApricornBox_GetKurtBall(SaveApricornBox *apricornBox) {
    if (apricornBox->kurtApricorn >= 7) {
        return 4;
    }
    return _020F68D0[apricornBox->kurtApricorn];
}
