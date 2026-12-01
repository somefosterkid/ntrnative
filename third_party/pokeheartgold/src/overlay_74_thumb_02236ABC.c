#include "global.h"
#include "unk_02034B0C.h"
#include "unk_02037C94.h"
#include "unk_020915B0.h"

#include "overlay_74_mg_wifi_shutdown.h"

void ov74_02236ABC(void);

void sub_0203A914(void);
void ov74_02236AC8(void);

void ov74_02236ABC(void) {
    ov74_0223E304.cleanupDone = 1;
}

void ov74_02236AC8(void) {
    sub_0203A914();
    sub_020394F4();
    UnloadOVY38();
    UnloadDwcOverlay();
    sub_02034DE0();
}
