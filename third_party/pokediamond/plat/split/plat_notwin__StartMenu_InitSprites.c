/* StartMenu_InitSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "generated/genders.h"
#include "gx_layers.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/gx.h"
#include "nnsys/g2d/g2d_Image.h"
#include "overlay005/sprite_resource_manager.h"
#include "sprite.h"
#include "sprite_system.h"
#include "start_menu.h"

extern const SpriteResourceCapacities UNK_020F2AB4;
extern const SpriteTemplate UNK_020F2B14;
extern const SpriteTemplate UNK_020F2B48;
extern const VecFx32 UNK_020F2AA8;
void StartMenu_SetCursorPos(Sprite *sprite, u32 pos);
void StartMenu_SetIconAnimationAndPalette(Sprite *sprite, u16 anim, u16 palette);

void StartMenu_InitSprites(StartMenu *menu, u8 *options, u32 optionCount, u8 gender)
{
    SpriteResourceCapacities capacities = UNK_020F2AB4;

    SpriteResourceManager_SetCapacities(&menu->spriteManager, &capacities, MAX_START_MENU_OPTIONS + 1, HEAP_ID_FIELD2);

    SpriteResourceManager_AddPalette(&menu->spriteManager, 66, 5, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);
    SpriteResourceManager_AddCell(&menu->spriteManager, 66, 1, FALSE, 13528);
    SpriteResourceManager_AddAnimation(&menu->spriteManager, 66, 0, FALSE, 13528);
    SpriteResourceManager_AddTiles(&menu->spriteManager, 66, 2, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);

    menu->sprites[0] = SpriteResourceManager_CreateManagedSprite(&menu->spriteManager, &UNK_020F2B14);

    StartMenu_SetCursorPos(menu->sprites[0]->sprite, menu->cursorPos);

    SpriteResourceManager_AddCell(&menu->spriteManager, 66, 4, FALSE, 13529);
    SpriteResourceManager_AddAnimation(&menu->spriteManager, 66, 3, FALSE, 13529);
    SpriteResourceManager_AddTiles(&menu->spriteManager, 66, 6, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 13529);

    for (u32 i = 0; i < optionCount; i++) {
        SpriteTemplate template;

        template = UNK_020F2B48;
        template.y += 24 * i;

        if (options[i] == 2 && gender == GENDER_FEMALE) {
            template.animIdx = 27;
        } else {
            template.animIdx = options[i] * 3;
        }

        menu->sprites[i + 1] = SpriteResourceManager_CreateManagedSprite(&menu->spriteManager, &template);

        VecFx32 scale = UNK_020F2AA8;
        Sprite_SetAffineScaleEx(menu->sprites[i + 1]->sprite, &scale, AFFINE_OVERWRITE_MODE_NORMAL);
    }

    StartMenu_SetIconAnimationAndPalette(menu->sprites[menu->cursorPos + 1]->sprite, 2, 1);
    menu->spriteCount = optionCount + 1;
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}
