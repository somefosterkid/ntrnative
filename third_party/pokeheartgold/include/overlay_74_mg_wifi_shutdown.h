#ifndef POKEHEARTGOLD_OVERLAY_74_MG_WIFI_SHUTDOWN_H
#define POKEHEARTGOLD_OVERLAY_74_MG_WIFI_SHUTDOWN_H

#include "global.h"

// Mystery Gift Wi-Fi shutdown state (ov74_0223E304, 0x14 bytes of overlay bss). All fields are plain ints.
typedef struct MysteryGiftWifiState {
    s32 state;
    s32 cleanupDone;
    s32 result;
    s32 nextState;
    s32 errored;
} MysteryGiftWifiState;

extern MysteryGiftWifiState ov74_0223E304;

#endif
