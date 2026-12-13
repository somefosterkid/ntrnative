#include "applications/party_menu/sprites.h"

#include <nitro/gx/gx_load.h>
#include <nnsys/g2d/g2d_Image.h>

#include "constants/pokemon.h"
#include "generated/items.h"

#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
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

void PartyMenu_InitSpriteResources(PartyMenuApplication *application);

#define SPECIES_ICON_PLTT_SLOT 3

void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplication *application, u8 slot, u16 x, u16 y, NARC *narc);

void PartyMenu_LoadMemberSpeciesIcon(PartyMenuApplication *application, u8 slot);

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

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void PartyMenu_InitSprites(PartyMenuApplication *application);

void PartyMenu_DrawMemberPokeBall(PartyMenuApplication *application, u8 slot, u16 x, u16 y);

void PartyMenu_CleanupSprites(PartyMenuApplication *application);

void PartyMenu_DrawMemberStatusCondition(PartyMenuApplication *application, u8 slot, u8 icon);

void PartyMenu_DrawMemberHeldItem(PartyMenuApplication *application, u8 slot, u16 item);

void PartyMenu_DrawMemberMail(PartyMenuApplication *application, u8 slot);

void PartyMenu_AlignMemberHeldItem(PartyMenuApplication *application, u8 slot, s16 x, s16 y);

void PartyMenu_AlignMemberBallSeal(PartyMenuApplication *application, u8 slot);

void PartyMenu_DrawMemberBallSeal(PartyMenuApplication *application, u8 slot);

void StartSpriteAnim(Sprite *pSprite, u8 anim)
{
    if (Sprite_GetActiveAnim(pSprite) == anim) {
        return;
    }

    Sprite_SetAnimFrame(pSprite, 0);
    Sprite_SetAnim(pSprite, anim);
}

u8 CalcMemberIconAnim(PartyMenuMember *member)
{
    if (member->curHP == 0) {
        return POKEICON_ANIM_FAINTED;
    }

    if (member->statusIcon != SUMMARY_CONDITION_NONE
        && member->statusIcon != SUMMARY_CONDITION_POKERUS
        && member->statusIcon != SUMMARY_CONDITION_FAINTED) {
        return POKEICON_ANIM_STATUSED;
    }

    switch (HealthBar_Color(member->curHP, member->maxHP, 48)) {
    case BARCOLOR_MAX:
        return POKEICON_ANIM_HP_MAX;
    case BARCOLOR_GREEN:
        return POKEICON_ANIM_HP_GREEN;
    case BARCOLOR_YELLOW:
        return POKEICON_ANIM_HP_YELLOW;
    case BARCOLOR_RED:
        return POKEICON_ANIM_HP_RED;
    }

    return POKEICON_ANIM_FAINTED;
}

void PartyMenu_UpdateMemberIcons(PartyMenuApplication *application);

void PartyMenu_UpdateCursor(PartyMenuApplication *application, u8 slot, u8 palette);

void PartyMenu_InitTouchButtonEffect(PartyMenuApplication *application, s16 x, s16 y);

void PartyMenu_UpdateTouchButtonEffect(PartyMenuApplication *application);
