#include "global.h"

#include "overlay_74_main_menu_util.h"

void ov74_02235728(u32, u32, u32, u32, u32, u32);

void ov74_0223589C(u32, u32);

void *ov74_02235930(u32, void *, u32, u32, u32);

void ov74_02235BD0(MainMenuUtilManager *utilMan);

void ov74_02235BD0(MainMenuUtilManager *utilMan) {
    void *uVar1;

    ov74_02235728(0x71, 0x27, 0x24, 0x26, 0x25, 1);
    ov74_0223589C(0, 0x100000);
    uVar1 = ov74_02235930(1, utilMan->mysteryGiftSprite, 0x80, 0, 0);
    utilMan->mysteryGiftSprite = uVar1;
    return;
}
