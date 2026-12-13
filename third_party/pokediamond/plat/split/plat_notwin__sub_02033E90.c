/* InitGlobalNetworkIcon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "network_icon.h"
#include "unk_02033200.h"

s32 CreateNetworkIcon(s32, s32, s32, s32, s32, s32 *);
extern s32 UNK_02105D74;
extern s32 sGlobalNetworkIcon;

void InitGlobalNetworkIcon(s32 arg0, s32 arg1, s32 arg2) {
    if (WirelessDriver_Initialized() != 0) {
        if (sGlobalNetworkIcon != 0) {
            NetworkIcon_Destroy();
        }
        sGlobalNetworkIcon = CreateNetworkIcon(0, 0x5B, arg0, arg1, arg2, &UNK_02105D74);
    }
}
