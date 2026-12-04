#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_0200A090.h"


void ov07_0222D56C(ManagedSprite **sprite);

void ov07_0222D56C(ManagedSprite **sprite) {
    Sprite_DeleteAndFreeResources(*sprite);
}
