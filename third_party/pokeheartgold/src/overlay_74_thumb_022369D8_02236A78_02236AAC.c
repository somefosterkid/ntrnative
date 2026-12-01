#include "global.h"

#include "overlay_74_mg_wifi_shutdown.h"

void ov74_02236AAC(u32 param_1, u32 param_2);

void ov74_02236AAC(u32 param_1, u32 param_2) {
    ov74_0223E304.state = 1;
    ov74_0223E304.nextState = param_2;
    return;
}
