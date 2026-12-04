#include "global.h"
#include "sprite_resources_header.h"

#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "options.h"
#include "pm_string.h"
#include "render_window.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "player_data.h"
#include "message_format.h"
#include "yes_no_prompt.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "overlay_74_gbamigrator.h"
#include "overlay_80_frontier_brain_encounter.h"

struct MessageFormat;
struct PlayerProfile;
struct YesNoPrompt;
typedef u16 charcode_t;
void Sprite_Delete(Sprite *gfxElem);
void ov74_02232DA4(Window *window);

void ov74_02232DA4(Window *window);
void ov74_02232DC4(GBAMigrator *migrator);

void ov74_02232DA4(Window *window) {
    if (window->bgConfig != 0L) {
        ClearFrameAndWindow2(window, 0);
        ClearWindowTilemapAndCopyToVram(window);
        RemoveWindow(window);
    }
}

void ov74_02232DC4(GBAMigrator *migrator) {
    int i;

    for (i = 0; i < 6; i++) {
        Sprite_Delete(migrator->selectedMonIcons[i]);
    }

    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, 1);
    ov74_02232DA4(&migrator->unk_498);

    Sprite_SetDrawFlag(migrator->unk_3FC[0], 1);
    Sprite_SetDrawFlag(migrator->unk_41C[0], 1);
    Sprite_SetDrawFlag(migrator->unk_40C[0], 1);

    for (i = 0; i < 6; i++) {
        migrator->selectedMonData[i].boxPosition = -1;
        migrator->selectedMonData[i].boxId = 14;
    }

    migrator->selectedCount = 0;
}
