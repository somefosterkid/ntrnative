#include "global.h"

#include "constants/heap.h"

#include "filesystem_files_def.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_panel.h"

void ov96_021F8F44(Ov96Panel *param_1, s32 param_2);

void ov96_021F8F44(Ov96Panel *param_1, s32 param_2) {
    ov96_021EB29C(param_1->spriteMgr, param_2, 0x68);
    ov96_021EB2BC(param_1->spriteMgr, NARC_poketool_pokezukan, 3, 0x68, 2);
    ov96_021EB2F4(param_1->spriteMgr, NARC_poketool_pokezukan, 0, 0x68, 2, 5);
    ov96_021EB334(param_1->spriteMgr, NARC_poketool_pokezukan, 2, 0x68);
    ov96_021EB36C(param_1->spriteMgr, NARC_poketool_pokezukan, 1, 0x68);
    return;
}
