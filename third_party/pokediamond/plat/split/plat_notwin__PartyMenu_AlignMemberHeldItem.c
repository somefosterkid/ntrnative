#include "pch/global_pch.h"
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

void PartyMenu_AlignMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y);
void PartyMenu_AlignMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);


void PartyMenu_AlignMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, s16 x, s16 y)
{
    Sprite **pSprite = &application->sprites[PARTY_MENU_SPRITE_HELD_ITEM_MEMB0 + slot];
    application->partyMembers[slot].itemXPos = x + 8;
    application->partyMembers[slot].itemYPos = y + 8;

    Sprite_SetPositionXY(*pSprite, application->partyMembers[slot].itemXPos, application->partyMembers[slot].itemYPos);
}

void PartyMenu_AlignMemberBallSeal(PartyMenuApplicationDP *application, u8 slot)
{
    Sprite_SetPositionXY(
        application->sprites[PARTY_MENU_SPRITE_BALL_SEAL_MEMB0 + slot],
        application->partyMembers[slot].itemXPos + 8,
        application->partyMembers[slot].itemYPos);
}

void PartyMenu_DrawMemberBallSeal(PartyMenuApplicationDP *application, u8 slot)
{
    Sprite **pSprite = &application->sprites[PARTY_MENU_SPRITE_BALL_SEAL_MEMB0 + slot];
    if (application->partyMembers[slot].ballSeal == 0) {
        Sprite_SetDrawFlag(*pSprite, FALSE);
        return;
    }

    Sprite_SetDrawFlag(*pSprite, TRUE);
}
