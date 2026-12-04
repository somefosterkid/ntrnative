#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "sprite.h"
#include "g2d_renderer.h"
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
int ov74_02231D70(GBAMigrator *migrator, int boxId, int boxPosition);
int ov74_02231D94(GBAMigrator *migrator, int boxId, int boxPosition);
int ov74_02231DB8(GBAMigrator *migrator, int boxId, int boxPosition);
void ov74_02231DDC(TouchscreenHitbox *rect, int param1, int param2, int param3, int param4);

void ov74_02231D48(SpriteTemplate *param_1, GBAMigrator *param_2, SpriteResourcesHeader *param_3, NNS_G2D_VRAM_TYPE param_4);

void ov74_02231D48(SpriteTemplate *param_1, GBAMigrator *param_2, SpriteResourcesHeader *param_3, NNS_G2D_VRAM_TYPE param_4) {
    param_1->spriteList = param_2->unk_28;
    param_1->header = &param_2->unk_1E8;
    param_1->position.z = 0;
    param_1->scale.x = 0x1000;
    param_1->scale.y = 0x1000;
    param_1->scale.z = 0x1000;
    param_1->rotation = 0;
    param_1->drawPriority = 0x14;
    param_1->whichScreen = param_4;
    param_1->heapID = (enum HeapID)0x4c;
}

int ov74_02231D70(GBAMigrator *migrator, int boxId, int boxPosition) {
    return AGB_GetBoxMonData(&(migrator->pokemonStorage->boxes[boxId][boxPosition]), GBA_MON_DATA_SPECIES, 0L);
}

int ov74_02231D94(GBAMigrator *migrator, int boxId, int boxPosition) {
    return AGB_GetBoxMonData(&(migrator->pokemonStorage->boxes[boxId][boxPosition]), GBA_MON_DATA_IS_EGG, 0L);
}

int ov74_02231DB8(GBAMigrator *migrator, int boxId, int boxPosition) {
    return AGB_GetBoxMonData(&(migrator->pokemonStorage->boxes[boxId][boxPosition]), GBA_MON_DATA_PERSONALITY, 0L);
}

void ov74_02231DDC(TouchscreenHitbox *rect, int param1, int param2, int param3, int param4) {
    rect->rect.top = param2 - param4 / 2;
    rect->rect.left = param1 - param3 / 2;
    rect->rect.bottom = param2 + param4 / 2;
    rect->rect.right = param1 + param3 / 2;
}
