#include "global.h"

#include "overlay_74_gba_cart_info.h"

extern const GBAPokemonCartInfo *sPmAgbCartridgeSpec;

void PmAgbCartridgeUnlinkSpec(void);

void PmAgbCartridgeUnlinkSpec(void) {
    sPmAgbCartridgeSpec = 0;
}

u8 PmAgbCartridge_GetVersionInternal(void);

u8 PmAgbCartridge_GetVersionInternal(void) {
    return sPmAgbCartridgeSpec->gameType;
}

u16 PmAgbCartridge_GetLanguage(void);

u16 PmAgbCartridge_GetLanguage(void) {
    return sPmAgbCartridgeSpec->language;
}
