/* DisconnectLocalWireless: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/ov97_02238534.h"

#include "../notwin/ov83_02230010.h"

extern UnkStruct_ov83_02230084 ov83_0223B888;

s32 DisconnectLocalWireless(void) {
    if (((ov83_0223B888.unk_10 == 0x27) || (ov83_0223B888.unk_10 == 0x28) || (ov83_0223B888.unk_10 == 0x2F)) && (ov97_022389C8() != 0)) {
        ov83_0223B888.unk_10 = 0x2A;
    }
    return 0x23;
}
