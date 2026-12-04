#include "global.h"
#include "overlay_01_field_menu_manager.h"

u32 ov01_021EF00C(FieldMenuManager *arg0, s32);

u32 ov01_021EF00C(FieldMenuManager *arg0, s32 unused1) {
    return arg0->canExitWithB;
}
