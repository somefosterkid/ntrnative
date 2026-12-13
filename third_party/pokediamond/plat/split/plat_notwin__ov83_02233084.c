/* StopWirelessCommunication: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/ov97_0222D04C.h"
#include "network_icon.h"

#include "../notwin/ov83_02232E0C.h"

void StopWirelessCommunication(UnkStruct_ov83_02233084 *arg0, s32 *arg1, s32 arg2) {
    ov97_0222D2DC();
    NetworkIcon_Destroy();
    arg0->unk_2BE0 = arg2;
    *arg1 = 0x16;
}
