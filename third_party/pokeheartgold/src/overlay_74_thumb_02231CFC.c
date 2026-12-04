#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "overlay_41_sprite_resource_collection.h"
#include "yes_no_prompt.h"

struct SpriteList;
struct MessageFormat;
struct PlayerProfile;
struct YesNoPrompt;
typedef u16 charcode_t;
void ov74_02231CFC(GBAMigrator *migrator);

void ov74_02231CFC(GBAMigrator *migrator) {
    CreateSpriteResourcesHeader(&migrator->unk_1E8, 0, 0, 0, 0, -1, -1, 0, 0, migrator->unk_1B8[0], migrator->unk_1B8[1], migrator->unk_1B8[2], migrator->unk_1B8[3], 0L, 0L);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);
}
