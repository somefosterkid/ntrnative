#include "global.h"

#include "wireless_manager.h"

BOOL sub_02032C84(void);
s32 sub_02032E48(void);

void sub_02032D4C(void *callback);

// Asm-only on the DS (asm/unk_02032844_02032C84.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
// WM_StartScan callback of the wireless manager.
void sub_02032D4C(void *callback) {
    WMStartScanCallback *cb = callback;
    WirelessManager *wm;

    if (cb->errcode != 0) {
        sub_02032858(cb->errcode);
        sub_02032844(9);
        return;
    }
    wm = _021D4124.sWirelessManager;
    if (wm->state != WIRELESS_STATE_SCAN) {
        wm->autoConnect = 0;
        if (sub_02032E48() == 0) {
            sub_02032844(9);
        }
        return;
    }
    switch (cb->state) {
    case 3:
        return;
    case 5:
        DC_InvalidateRange(&wm->bssDesc, 0xC0);
        if (wm->ggidScanCallback != NULL && cb->gameInfoLength >= 8) {
            wm->ggidScanCallback(cb->gameInfo.ggid, ((u8 *)cb->gameInfo.userGameInfo)[4]);
        }
        if (cb->gameInfoLength >= 8 && cb->gameInfo.ggid == wm->parentParam.ggid && (cb->gameInfo.attribute & 3) == 1) {
            if (wm->scanCallback != NULL) {
                wm->scanCallback(&wm->bssDesc);
            }
            if (wm->autoConnect != 0) {
                if (sub_02032E48() == 0) {
                    sub_02032844(9);
                }
                return;
            }
        }
        // fallthrough
    default:
    case 4:
        if (sub_02032C84() == 0) {
            sub_02032844(9);
        }
        break;
    }
}
#endif
