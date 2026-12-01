#include "global.h"

#include "system.h"
#include "touchscreen.h"
#include "overlay_112_sprite_app.h"

// ov112_021F0EB4 (asm-only on DS): PC form only. The back button: touched, or the 0x20 key (PAD_KEY_LEFT).
#if defined(SDK_PORT) || defined(NONMATCHING)
u32 ov112_021F0EB4(Ov112SpriteApp *app);

u32 ov112_021F0EB4(Ov112SpriteApp *app) {
    if (app->curIdx != 0) {
        TouchscreenHitbox hitbox = { { 0xA0, 0xC0, 0x10, 0x30 } };
        if (TouchscreenHitbox_TouchNewIsIn(&hitbox) || (gSystem.newKeys & 0x20) != 0) {
            return 1;
        }
    }
    return 0;
}
#endif
