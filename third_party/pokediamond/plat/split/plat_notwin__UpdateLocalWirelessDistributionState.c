/* UpdateLocalWirelessDistributionState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "main_menu/mystery_gift_app.h"
#include "main_menu/ov97_02238534.h"
#include "network_icon.h"
#include "nitro/wm/ARM9/wm_api.h"
#include "system.h"
#include "unk_02033200.h"

#include "../notwin/ov83_022314B4.h"

extern UnkStruct_ov83_022314B4 ov83_0223B888;
void ov83_02231440(int);
void ov83_02231494(void);

void UpdateLocalWirelessDistributionState(MysteryGiftAppData *appData)
{
    if (ov83_0223B888.unk_10 == 0x2B) {
        ov83_02231494();

        if (ov97_02238CA0() != 0) {
            ov83_0223B888.unk_10 = 0x2C;
        } else {
            ov83_0223B888.unk_10 = 0x2D;
        }
    }

    if (ov83_0223B888.unk_10 == 0x24
        || ov83_0223B888.unk_10 == 0x25
        || ov83_0223B888.unk_10 == 0x26
        || ov83_0223B888.unk_10 == 0x27
        || ov83_0223B888.unk_10 == 0x28
        || ov83_0223B888.unk_10 == 0x2A) {
        NetworkIcon_SetStrength(3 - WM_GetLinkLevel());
    }

    switch (ov83_0223B888.unk_10) {
    case 0x24:
        WirelessDriver_Init();
        ov83_0223B888.unk_10 = 0x25;
        break;
    case 0x25:
        if (WirelessDriver_IsReady() == 1) {
            ov83_0223B888.unk_00 = 0;
            ov83_0223B888.unk_08 = Heap_Alloc(0x56, ov97_02238D4C());
            ov83_02239A98(appData->wirelessDistributionBuffer, ov83_02231440, ov83_0223B888.unk_08);
            ov83_0223B888.unk_10 = 0x26;
            NetworkIcon_Init();
        }
        break;
    case 0x26:
        break;
    case 0x27:
        break;
    case 0x28:
        ov83_0223B888.unk_00++;
        break;
    case 0x29:
        break;
    case 0x2A:
        break;
    case 0x2B:
        break;
    case 0x2C:
        break;
    case 0x2D:
        break;
    case 0x2E:
        return;
    case 0x2F:
        break;
    }

    if (gSystem.pressedKeys & 2) {
        switch (ov83_0223B888.unk_10) {
        case 0x27:
        case 0x28:
        case 0x2F:
            if (ov97_022389C8()) {
                ov83_0223B888.unk_10 = 0x2A;
            }
            break;
        case 0x29:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2E:
            break;
        }
    }
}
