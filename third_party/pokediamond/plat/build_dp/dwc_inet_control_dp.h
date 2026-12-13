#ifndef POKEPLATINUM_DP_DWC_INET_CONTROL_DP_H
#define POKEPLATINUM_DP_DWC_INET_CONTROL_DP_H

#include <nitro.h>

// D/P's DWC predates the WDS fields of DWCInetControl (ac_state..powerMode only, 0xC bytes on the DS)
typedef struct DWCInetControlDP {
    volatile int ac_state;
    u16 state;
    u16 online;
    u16 dmaNo;
    u16 powerMode;
} DWCInetControlDP;

#endif // POKEPLATINUM_DP_DWC_INET_CONTROL_DP_H
