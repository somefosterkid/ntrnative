#include "global.h"

#include "sprite_system.h"
#include "overlay_64_hall_of_fame_showcase.h"

void ov64_021E6010(HallOfFameShowcase *work, int slot);

void ov64_021E6010(HallOfFameShowcase *work, int slot) {
    if (work->sprites[slot] != ((void *)0)) {
        Sprite_DeleteAndFreeResources(work->sprites[slot]);
        work->sprites[slot] = ((void *)0);
    }
}
