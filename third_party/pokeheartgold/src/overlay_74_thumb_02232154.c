#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "g2d_renderer.h"
#include "player_data.h"
#include "message_format.h"
#include "yes_no_prompt.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "overlay_80_frontier_brain_encounter.h"

struct MessageFormat;
struct PlayerProfile;
struct YesNoPrompt;
typedef u16 charcode_t;
Sprite *Sprite_CreateAffine(const SpriteTemplate *template);
void Sprite_SetAnimActiveFlag(Sprite *sprite, BOOL animate);
void Sprite_SetPriority(Sprite *sprite, u8 priority);
void Sprite_SetDrawPriority(Sprite *sprite, u32 priority);
void ov74_02231D48(SpriteTemplate *param0, GBAMigrator *migrator, SpriteResourcesHeader *param2, int param3);
void ov74_02231DDC(TouchscreenHitbox *rect, int param1, int param2, int param3, int param4);
static Sprite *ov74_02232284(GBAMigrator *migrator, int param1, int param2, int param3, int param4);
void ov74_02232154(GBAMigrator *migrator);
static Sprite *ov74_02232284(GBAMigrator *migrator, int param1, int param2, int param3, int param4);
void ov74_022322D8(GBAMigrator *migrator);
BOOL ov74_02232398(GBAMigrator *migrator, int boxPosition);

extern int ov74_0223C998[8];
BOOL ov74_022323D0(GBAMigrator *migrator, int boxPosition);

void ov74_02232154(GBAMigrator *migrator) {
    int count, col, row;
    SpriteTemplate v3;

    ov74_02231D48(&v3, migrator, &migrator->unk_1E8, NNS_G2D_VRAM_TYPE_2DMAIN);

    count = 0;

    for (row = 0; row < 5; row++) {
        for (col = 0; col < 6; col++) {
            ov74_02231DDC(&migrator->touchScreenRects[count], col * 40 + 28, row * 24 + 40, 28, 28);

            v3.position.x = ((fx32)0x0000000000001000L) * (col * 40 + 28);
            v3.position.y = ((fx32)0x0000000000001000L) * (row * 24 + 40);

            if (migrator->unk_20C[count].monIconSprite == 0L) {
                migrator->unk_20C[count].monIconSprite = Sprite_CreateAffine(&v3);
            }

            Sprite_SetAnimActiveFlag(migrator->unk_20C[count].monIconSprite, 1);
            Sprite_SetAnimCtrlSeq(migrator->unk_20C[count].monIconSprite, 10 + count);
            Sprite_SetPriority(migrator->unk_20C[count].monIconSprite, 1);
            Sprite_SetDrawFlag(migrator->unk_20C[count].monIconSprite, 1);
            Sprite_SetDrawPriority(migrator->unk_20C[count].monIconSprite, 100 + count);

            v3.position.x += ((fx32)0x0000000000001000L) * 6;
            v3.position.y += ((fx32)0x0000000000001000L) * 12;

            if (migrator->unk_20C[count].heldItemSprite == 0L) {
                migrator->unk_20C[count].heldItemSprite = Sprite_CreateAffine(&v3);
            }

            Sprite_SetAnimActiveFlag(migrator->unk_20C[count].heldItemSprite, 1);
            Sprite_SetAnimCtrlSeq(migrator->unk_20C[count].heldItemSprite, 40);
            Sprite_SetPriority(migrator->unk_20C[count].heldItemSprite, 1);
            Sprite_SetDrawFlag(migrator->unk_20C[count].heldItemSprite, 0);
            Sprite_SetDrawPriority(migrator->unk_20C[count].heldItemSprite, 0 + count);

            count++;

            if (count == (5 * 6)) {
                return;
            }
        }
    }
}

static Sprite *ov74_02232284(GBAMigrator *migrator, int param1, int param2, int param3, int param4) {
    SpriteTemplate v0;
    Sprite *v1;

    ov74_02231D48(&v0, migrator, &migrator->unk_1E8, NNS_G2D_VRAM_TYPE_2DMAIN);

    v0.position.x = ((fx32)0x0000000000001000L) * param1;
    v0.position.y = ((fx32)0x0000000000001000L) * param2;
    v0.drawPriority = 10;

    v1 = Sprite_CreateAffine(&v0);

    Sprite_SetAnimActiveFlag(v1, 1);
    Sprite_SetAnimCtrlSeq(v1, param3);
    Sprite_SetPriority(v1, 1);
    Sprite_SetDrawFlag(v1, param4);

    return v1;
}

void ov74_022322D8(GBAMigrator *migrator) {
    int i;

    ov74_02231DDC(&migrator->touchScreenRects[((5 * 6) + 0)], 228, 176, 50, 32);
    migrator->unk_3FC[0] = ov74_02232284(migrator, 228, 176, 6, 1);

    ov74_02231DDC(&migrator->touchScreenRects[((5 * 6) + 2)], 176, 176, 32, 32);
    migrator->unk_40C[0] = ov74_02232284(migrator, 176, 176, 3, 1);

    ov74_02231DDC(&migrator->touchScreenRects[((5 * 6) + 1)], 24, 176, 32, 32);
    migrator->unk_41C[0] = ov74_02232284(migrator, 24, 176, 0, 1);
    migrator->touchScreenRects[((5 * 6) + 3)].rect.top = 0xff;

    for (i = 0; i < 6; i++) {
        migrator->selectedMonData[i].selectionSprite = ov74_02232284(migrator, 36 * i, 64, 9, 0);
        migrator->selectedMonData[i].boxPosition = -1;
        migrator->selectedMonData[i].boxId = 14;
    }

    migrator->selectedCount = 0;
}

BOOL ov74_02232398(GBAMigrator *migrator, int boxPosition) {
    GBABoxPokemon *gbaBoxMon = &migrator->pokemonStorage->boxes[migrator->currentBox][boxPosition];

    if (AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_SPECIES_OR_EGG, 0L) == 412) {
        return 1;
    }

    return 0;
}

BOOL ov74_022323D0(GBAMigrator *migrator, int boxPosition) {
    int i, j, move;
    GBABoxPokemon *boxMon = &migrator->pokemonStorage->boxes[migrator->currentBox][boxPosition];

    for (i = 0; i < 4; i++) {
        move = AGB_GetBoxMonData(boxMon, GBA_MON_DATA_MOVE1 + i, 0L);

        for (j = 0; j < sizeof(ov74_0223C998) / sizeof(int); j++) {
            if (ov74_0223C998[j] == move) {
                return 1;
            }
        }
    }

    return 0;
}
