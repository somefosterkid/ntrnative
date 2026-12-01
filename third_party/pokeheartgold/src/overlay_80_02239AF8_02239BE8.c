#include "global.h"

#include "overlay_80_02239AF8.h"
#include "sys_task.h"
#include "sprite_system.h"

void Sprite_DeleteAndFreeResources(ManagedSprite *managedSprite);

void ov80_02239BE8(ManagedSprite *managedSprite) {
    Sprite_DeleteAndFreeResources(managedSprite);
}
