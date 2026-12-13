#include "pch/global_pch.h"
#define Party_GetPokemonBySlotIndex Party_GetMonByIndex
#define Pokemon_GetValue GetMonData
#define Pokemon_IconSpriteIndex sub_0206B6C8
#define sSpriteTemplates UNK_020F9914
/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"

#include <nitro/gx/gx_load.h>
#include <nnsys/g2d/g2d_Image.h>
#include "constants/pokemon.h"
#include "generated/items.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "graphics.h"
#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "narc.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"
#include "res/graphics/sprite_templates/party_menu.h"

#define SPECIES_ICON_PLTT_SLOT 3
#define partyMenuMember application->partyMembers[slot]
#define LoadSpriteFromResourceHeader(__sprite, __template)                         \
    do {                                                                           \
        application->sprites[__sprite] = SpriteSystem_NewSpriteFromResourceHeader( \
            application->spriteSystem,                                             \
            application->spriteMan,                                                \
            &sSpriteTemplates[__template]);                                        \
    } while (0)
enum {
    SPRITE_TEMPLATE_CURSOR_NORMAL = 0,
    SPRITE_TEMPLATE_CURSOR_SWITCH,
    SPRITE_TEMPLATE_CONFIRM_BUTTON,
    SPRITE_TEMPLATE_CANCEL_BUTTON,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB0,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB1,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB2,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB3,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB4,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB5,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB0,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB1,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB2,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB3,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB4,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB5,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB0,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB1,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB2,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB3,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB4,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB5,
    SPRITE_TEMPLATE_TOUCH_BUTTON_EFFECT,
};
enum PartyMenuInput {
    PARTY_MENU_INPUT_CONFIRM,
    PARTY_MENU_INPUT_DIRECTION_PAD,
    PARTY_MENU_INPUT_TOUCH_SCREEN,
    PARTY_MENU_INPUT_CANCEL,
    PARTY_MENU_INPUT_4,
    PARTY_MENU_INPUT_NONE
};
#define PARTY_MENU_SELECTION_INELIGIBLE 0
#define PARTY_MENU_SELECTION_ELIGIBLE   1
#define PARTY_MENU_SELECTION_ENTERED    2
#define TEACH_MOVE_RESULT_CANNOT_LEARN      ((u8)-1)
#define TEACH_MOVE_RESULT_MUST_FORGET_FIRST ((u8)-2)
#define TEACH_MOVE_RESULT_ALREADY_LEARNED   ((u8)-3)
#define PRINT_MESSAGE_PRELOADED -1

void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y);
void PartyMenu_InitSprites(PartyMenuApplicationDP *application);

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplicationDP *application, u8 slot, u16 x, u16 y)
{
#define partyMenuMember application->partyMembers[slot]

    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, slot);
    partyMenuMember.spriteXDelta = x;
    partyMenuMember.spriteYDelta = y;

    SpriteSystem_ReplaceCharResObj(
        application->spriteSystem,
        application->spriteMan,
        NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON,
        Pokemon_IconSpriteIndex(mon),
        0,
        4 + slot);

    u32 isEgg = Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL);

    SpriteTemplateFromResourceHeader template;
    template.resourceHeaderID = PartyMenu_Template_MemberIcon0 + slot;
    template.x = x;
    template.y = y;
    template.z = 0;
    template.animIdx = 0;
    template.priority = 0;
    template.plttIdx = PokeIconPaletteIndex(partyMenuMember.species, partyMenuMember.form, isEgg) + SPECIES_ICON_PLTT_SLOT;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.dummy18 = 0;
    template.dummy1C = 0;
    template.dummy20 = 0;
    template.dummy24 = 0;

    partyMenuMember.sprite = SpriteSystem_NewSpriteFromResourceHeader(application->spriteSystem, application->spriteMan, &template);

#undef partyMenuMember
}

void PartyMenu_InitSprites(PartyMenuApplicationDP *application)
{
#define LoadSpriteFromResourceHeader(__sprite, __template)                         \
    do {                                                                           \
        application->sprites[__sprite] = SpriteSystem_NewSpriteFromResourceHeader( \
            application->spriteSystem,                                             \
            application->spriteMan,                                                \
            &sSpriteTemplates[__template]);                                        \
    } while (0)

    LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_CURSOR_NORMAL, SPRITE_TEMPLATE_CURSOR_NORMAL);
    LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_CURSOR_SWITCH, SPRITE_TEMPLATE_CURSOR_SWITCH);
    LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_CONFIRM_BUTTON, SPRITE_TEMPLATE_CONFIRM_BUTTON);
    LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_CANCEL_BUTTON, SPRITE_TEMPLATE_CANCEL_BUTTON);
    LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_TOUCH_BUTTON_EFFECT, SPRITE_TEMPLATE_TOUCH_BUTTON_EFFECT);

    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_STATUS_ICON_MEMB0 + i, SPRITE_TEMPLATE_STATUS_ICON_MEMB0 + i);

        application->partyMembers[i].statusXPos = sSpriteTemplates[SPRITE_TEMPLATE_STATUS_ICON_MEMB0 + i].x;
        application->partyMembers[i].statusYPos = sSpriteTemplates[SPRITE_TEMPLATE_STATUS_ICON_MEMB0 + i].y;
        Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_STATUS_ICON_MEMB0 + i], FALSE);

        LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_HELD_ITEM_MEMB0 + i, SPRITE_TEMPLATE_HELD_ITEM_MEMB0 + i);
        LoadSpriteFromResourceHeader(PARTY_MENU_SPRITE_BALL_SEAL_MEMB0 + i, SPRITE_TEMPLATE_BALL_SEAL_MEMB0 + i);
    }

    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], FALSE);
    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_TOUCH_BUTTON_EFFECT], FALSE);

#undef LoadSpriteFromResourceHeader
}
