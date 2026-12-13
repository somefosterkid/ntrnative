/* m10: hand-decompiled D/P party menu context menu (no Platinum twin: D/P PartyMenuApplication layout); Platinum text with the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"

#include <nitro.h>
#include <string.h>
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "generated/items.h"
#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "field/field_system.h"
#include "bag.h"
#include "bg_window.h"
#include "field_move_tasks.h"
#include "font.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"

void PartyMenu_ClearContextWindow(PartyMenuApplicationDP *application);
void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrepareSwitch(PartyMenuApplicationDP *application);
BOOL PartyMenu_DoSwitch(PartyMenuApplicationDP *application);
const u16 *PartyMenu_GetHealthbarTilemap(PartyMenuApplicationDP *application);
void PartyMenu_UpdateSlotPalette(PartyMenuApplicationDP *application, u8 slot);
void sub_0207FD68(PartyMenuApplicationDP *application, u8 partySlot);
void PartyMenu_DrawMemberStatusCondition(PartyMenuApplicationDP *application, u8 slot, u8 icon);
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);
void PartyMenu_DrawMemberBallSeal(PartyMenuApplicationDP *application, u8 slot);
u8 PartyMenu_GetMemberPanelAnim(u8 type, u8 slot);
void PartyMenu_SelectSwitch(PartyMenuApplicationDP *application, int *partyMenuState);
void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrepareSwitch(PartyMenuApplicationDP *application);
BOOL PartyMenu_DoSwitch(PartyMenuApplicationDP *application);
void UpdateBGScroll(PartyMenuApplicationDP *application, u8 slot);
void UpdateSpriteScroll(PartyMenuApplicationDP *application, u8 slot, u8 side);
void SwapSwitchedSlots(PartyMenuApplicationDP *application);
void UpdateSlotHealthbar(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_SelectChooseWithLimit(PartyMenuApplicationDP *application, int *partyMenuState);

void PartyMenu_SelectSwitch(PartyMenuApplicationDP *application, int *partyMenuState)
{
    s16 x, y;

    application->inTargetSlotMode = TRUE;
    application->selectTargetSlot = application->currPartySlot;

    Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 0);
    Sprite_GetPositionXY(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], &x, &y);
    Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], x, y);
    Sprite_SetAnim(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], PartyMenu_GetMemberPanelAnim(application->partyMenu->type, application->selectTargetSlot) + 2);
    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], TRUE);
    PartyMenu_UpdateSlotPalette(application, application->selectTargetSlot);
    Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], TRUE);
    PartyMenu_ClearContextWindow(application);
    PartyMenu_PrintShortMessage(application, PartyMenu_MoveToWhere, TRUE);

    *partyMenuState = PARTY_MENU_STATE_SELECT_SWITCH_SLOT_DP;
}

void PartyMenu_ResetCursor(PartyMenuApplicationDP *application)
{
    application->inTargetSlotMode = FALSE;
    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], FALSE);

    if (application->currPartySlot < MAX_PARTY_SIZE) {
        PartyMenu_UpdateSlotPalette(application, application->currPartySlot);
    }

    PartyMenu_UpdateSlotPalette(application, application->selectTargetSlot);
    PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseAPokemon, TRUE);
}

#define MEMBER_PANEL_WIDTH  16
#define MEMBER_PANEL_HEIGHT 6

enum {
    SWITCHSTATE_SCROLL_OUT_SOUND = 0,
    SWITCHSTATE_SCROLL_OUT,
    SWITCHSTATE_SCROLL_IN_SOUND,
    SWITCHSTATE_SCROLL_IN,
    SWITCHSTATE_CLEANUP,
};

void PartyMenu_PrepareSwitch(PartyMenuApplicationDP *application)
{
    application->orderSwitch.slots[0] = application->currPartySlot;
    application->orderSwitch.slots[1] = application->selectTargetSlot;
    application->orderSwitch.inProgress = TRUE;
    application->orderSwitch.scrollTicker = 0;
    application->orderSwitch.state = SWITCHSTATE_SCROLL_OUT_SOUND;

    if (application->orderSwitch.slots[0] & 1) {
        application->orderSwitch.sides[0] = 1;
    } else {
        application->orderSwitch.sides[0] = 0;
    }

    if (application->orderSwitch.slots[1] & 1) {
        application->orderSwitch.sides[1] = 1;
    } else {
        application->orderSwitch.sides[1] = 0;
    }

    u16 *bgPanels = Bg_GetTilemapBuffer(application->bgConfig, BG_LAYER_MAIN_2);
    u16 *bgWindows = Bg_GetTilemapBuffer(application->bgConfig, BG_LAYER_MAIN_1);
    s8 x0 = application->partyMembers[application->orderSwitch.slots[0]].panelXPos;
    s8 y0 = application->partyMembers[application->orderSwitch.slots[0]].panelYPos;
    s8 x1 = application->partyMembers[application->orderSwitch.slots[1]].panelXPos;
    s8 y1 = application->partyMembers[application->orderSwitch.slots[1]].panelYPos;

    for (u16 i = 0; i < MEMBER_PANEL_HEIGHT; i++) {
        memcpy(&application->orderSwitch.bufPanels[0][i * MEMBER_PANEL_WIDTH], &bgPanels[x0 + (y0 + i) * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
        memcpy(&application->orderSwitch.bufWindows[0][i * MEMBER_PANEL_WIDTH], &bgWindows[x0 + (y0 + i) * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
        memcpy(&application->orderSwitch.bufPanels[1][i * MEMBER_PANEL_WIDTH], &bgPanels[x1 + (y1 + i) * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
        memcpy(&application->orderSwitch.bufWindows[1][i * MEMBER_PANEL_WIDTH], &bgWindows[x1 + (y1 + i) * TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    }

    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], FALSE);
    Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_SWITCH], FALSE);
}

BOOL PartyMenu_DoSwitch(PartyMenuApplicationDP *application)
{
    PartyOrderSwitchData *orderSwitch = &application->orderSwitch;

    switch (orderSwitch->state) {
    case SWITCHSTATE_SCROLL_OUT_SOUND:
        Sound_PlayEffect(SEQ_SE_DP_POKELIST_001_sseq);
        orderSwitch->state = SWITCHSTATE_SCROLL_OUT;
        break;

    case SWITCHSTATE_SCROLL_OUT:
        orderSwitch->scrollTicker += 1;

        UpdateBGScroll(application, 0);
        UpdateBGScroll(application, 1);
        UpdateSpriteScroll(application, 0, orderSwitch->sides[0]);
        UpdateSpriteScroll(application, 1, orderSwitch->sides[1]);
        Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_MAIN_2);
        Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_MAIN_1);

        if (orderSwitch->scrollTicker == MEMBER_PANEL_WIDTH) {
            orderSwitch->state = SWITCHSTATE_SCROLL_IN_SOUND;
        }
        break;

    case SWITCHSTATE_SCROLL_IN_SOUND:
        SwapSwitchedSlots(application);
        Sound_PlayEffect(SEQ_SE_DP_POKELIST_001_sseq);
        orderSwitch->state = SWITCHSTATE_SCROLL_IN;
        break;

    case SWITCHSTATE_SCROLL_IN:
        orderSwitch->scrollTicker -= 1;

        UpdateBGScroll(application, 0);
        UpdateBGScroll(application, 1);
        UpdateSpriteScroll(application, 0, orderSwitch->sides[0] ^ 1);
        UpdateSpriteScroll(application, 1, orderSwitch->sides[1] ^ 1);
        Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_MAIN_2);
        Bg_ScheduleTilemapTransfer(application->bgConfig, BG_LAYER_MAIN_1);

        if (orderSwitch->scrollTicker == 0) {
            orderSwitch->state = SWITCHSTATE_CLEANUP;
        }
        break;

    case SWITCHSTATE_CLEANUP:
        Party_SwapSlots(application->partyMenu->party, orderSwitch->slots[0], orderSwitch->slots[1]);
        Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], TRUE);

        orderSwitch->inProgress = FALSE;
        application->inTargetSlotMode = FALSE;

        PartyMenu_UpdateSlotPalette(application, application->currPartySlot);
        PartyMenu_UpdateSlotPalette(application, application->selectTargetSlot);
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseAPokemon, FALSE);

        return TRUE;
    }

    return FALSE;
}

void UpdateBGScroll(PartyMenuApplicationDP *application, u8 slot)
{
    PartyOrderSwitchData *orderSwitch = &application->orderSwitch;
    s8 x = application->partyMembers[orderSwitch->slots[slot]].panelXPos;
    s8 y = application->partyMembers[orderSwitch->slots[slot]].panelYPos;

    Bg_FillTilemapRect(
        application->bgConfig,
        BG_LAYER_MAIN_2,
        0,
        x,
        y,
        MEMBER_PANEL_WIDTH,
        MEMBER_PANEL_HEIGHT,
        TILEMAP_FILL_VAL_KEEP_PALETTE);
    Bg_FillTilemapRect(
        application->bgConfig,
        BG_LAYER_MAIN_1,
        0,
        x,
        y,
        MEMBER_PANEL_WIDTH,
        MEMBER_PANEL_HEIGHT,
        TILEMAP_FILL_VAL_KEEP_PALETTE);

#define ScrollOut0(layer, buffer) Bg_CopyToTilemapRect(application->bgConfig, layer, x, y, MEMBER_PANEL_WIDTH - orderSwitch->scrollTicker, MEMBER_PANEL_HEIGHT, &buffer[slot], orderSwitch->scrollTicker, 0, MEMBER_PANEL_WIDTH, MEMBER_PANEL_HEIGHT);
#define ScrollOut1(layer, buffer) Bg_CopyToTilemapRect(application->bgConfig, layer, x + orderSwitch->scrollTicker, y, MEMBER_PANEL_WIDTH - orderSwitch->scrollTicker, MEMBER_PANEL_HEIGHT, &buffer[slot], 0, 0, MEMBER_PANEL_WIDTH, MEMBER_PANEL_HEIGHT);

    if (orderSwitch->sides[slot] == 0) {
        ScrollOut0(BG_LAYER_MAIN_2, orderSwitch->bufPanels);
        ScrollOut0(BG_LAYER_MAIN_1, orderSwitch->bufWindows);
    } else {
        ScrollOut1(BG_LAYER_MAIN_2, orderSwitch->bufPanels);
        ScrollOut1(BG_LAYER_MAIN_1, orderSwitch->bufWindows);
    }

#undef ScrollOut0
#undef ScrollOut1
}

void UpdateSpriteScroll(PartyMenuApplicationDP *application, u8 slot, u8 side)
{
    PartyOrderSwitchData *orderSwitch = &application->orderSwitch;

    s16 x, y;
    Sprite_GetPositionXY(application->sprites[0 + orderSwitch->slots[slot]], &x, &y);

#define SPRITE_DX 8

    if (side == 0) {
        application->partyMembers[orderSwitch->slots[slot]].spriteXDelta -= SPRITE_DX;
        application->partyMembers[orderSwitch->slots[slot]].statusXPos -= SPRITE_DX;
        application->partyMembers[orderSwitch->slots[slot]].itemXPos -= SPRITE_DX;
        x -= SPRITE_DX;
    } else {
        application->partyMembers[orderSwitch->slots[slot]].spriteXDelta += SPRITE_DX;
        application->partyMembers[orderSwitch->slots[slot]].statusXPos += SPRITE_DX;
        application->partyMembers[orderSwitch->slots[slot]].itemXPos += SPRITE_DX;
        x += SPRITE_DX;
    }

    Sprite_SetPositionXY(application->partyMembers[orderSwitch->slots[slot]].sprite, application->partyMembers[orderSwitch->slots[slot]].spriteXDelta, application->partyMembers[orderSwitch->slots[slot]].spriteYDelta);
    Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_STATUS_ICON_MEMB0 + orderSwitch->slots[slot]], application->partyMembers[orderSwitch->slots[slot]].statusXPos, application->partyMembers[orderSwitch->slots[slot]].statusYPos);
    Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_HELD_ITEM_MEMB0 + orderSwitch->slots[slot]], application->partyMembers[orderSwitch->slots[slot]].itemXPos, application->partyMembers[orderSwitch->slots[slot]].itemYPos);
    Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_BALL_SEAL_MEMB0 + orderSwitch->slots[slot]], application->partyMembers[orderSwitch->slots[slot]].itemXPos + 8, application->partyMembers[orderSwitch->slots[slot]].itemYPos);
    Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_POKE_BALL_MEMB0 + orderSwitch->slots[slot]], x, y);
}

void SwapSwitchedSlots(PartyMenuApplicationDP *application)
{
    PartyOrderSwitchData *orderSwitch = &application->orderSwitch;

    PartyMenuMember *tmp = Heap_Alloc(HEAP_ID_PARTY_MENU, sizeof(PartyMenuMember));
    *tmp = application->partyMembers[orderSwitch->slots[0]];
    application->partyMembers[orderSwitch->slots[0]] = application->partyMembers[orderSwitch->slots[1]];
    application->partyMembers[orderSwitch->slots[1]] = *tmp;
    Heap_FreeExplicit(HEAP_ID_PARTY_MENU, tmp);

#define SwapSlotFields(field)                                                                                            \
    do {                                                                                                                 \
        s16 tmp = application->partyMembers[orderSwitch->slots[0]].field;                                                \
        application->partyMembers[orderSwitch->slots[0]].field = application->partyMembers[orderSwitch->slots[1]].field; \
        application->partyMembers[orderSwitch->slots[1]].field = tmp;                                                    \
    } while (0)

    SwapSlotFields(spriteXDelta);
    SwapSlotFields(spriteYDelta);
    SwapSlotFields(statusXPos);
    SwapSlotFields(statusYPos);
    SwapSlotFields(itemXPos);
    SwapSlotFields(itemYPos);
    SwapSlotFields(panelXPos);
    SwapSlotFields(panelYPos);

#undef SwapSlotFields

    PartyMenu_DrawMemberPanelData(application, orderSwitch->slots[0]);
    PartyMenu_DrawMemberPanelData(application, orderSwitch->slots[1]);
    PartyMenu_CopyMemberWindowToVRAM(application, orderSwitch->slots[0]);
    PartyMenu_CopyMemberWindowToVRAM(application, orderSwitch->slots[1]);

    UpdateSlotHealthbar(application, 0);
    UpdateSlotHealthbar(application, 1);

    PartyMenu_DrawMemberStatusCondition(application, orderSwitch->slots[0], application->partyMembers[orderSwitch->slots[0]].statusIcon);
    PartyMenu_DrawMemberStatusCondition(application, orderSwitch->slots[1], application->partyMembers[orderSwitch->slots[1]].statusIcon);

    PartyMenu_DrawMemberHeldItem(application, orderSwitch->slots[0], application->partyMembers[orderSwitch->slots[0]].heldItem);
    PartyMenu_DrawMemberHeldItem(application, orderSwitch->slots[1], application->partyMembers[orderSwitch->slots[1]].heldItem);

    PartyMenu_DrawMemberBallSeal(application, orderSwitch->slots[0]);
    PartyMenu_DrawMemberBallSeal(application, orderSwitch->slots[1]);
}

void UpdateSlotHealthbar(PartyMenuApplicationDP *application, u8 slot)
{
    PartyOrderSwitchData *orderSwitch = &application->orderSwitch;
    u16 *bufPanel = orderSwitch->bufPanels[slot];
    const u16 *bufHealthbar = PartyMenu_GetHealthbarTilemap(application);

    if (application->partyMembers[orderSwitch->slots[slot]].isEgg == TRUE) {
        for (u16 i = 0; i < MEMBER_HEALTHBAR_WIDTH; i++) {
            u16 pal = bufPanel[MEMBER_HEALTHBAR_YPOS * 16 + MEMBER_HEALTHBAR_XPOS + i] & TILEMAP_MASK_PALETTE;
            bufPanel[MEMBER_HEALTHBAR_YPOS * 16 + MEMBER_HEALTHBAR_XPOS + i] = pal | MEMBER_HEALTHBAR_EMPTY;
        }
    } else {
        for (u16 i = 0; i < MEMBER_HEALTHBAR_WIDTH; i++) {
            u16 pal = bufPanel[MEMBER_HEALTHBAR_YPOS * 16 + MEMBER_HEALTHBAR_XPOS + i] & TILEMAP_MASK_PALETTE;
            bufPanel[MEMBER_HEALTHBAR_YPOS * 16 + MEMBER_HEALTHBAR_XPOS + i] = pal | (bufHealthbar[i] & TILEMAP_MASK_INDEX);
        }
    }
}

void PartyMenu_SelectChooseWithLimit(PartyMenuApplicationDP *application, int *partyMenuState)
{
    Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], TRUE);
    PartyMenu_ClearContextWindow(application);

    for (u8 i = 0; i < application->partyMenu->maxSelectionSlots; i++) {
        if (application->partyMenu->selectionOrder[i] != 0) {
            continue;
        }

        application->partyMenu->selectionOrder[i] = application->currPartySlot + 1;

        PartyMenu_PrintSelectionEligibility(application, application->currPartySlot);
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_ChooseMonAndConfirm, TRUE);
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 0);

        if (i == application->partyMenu->maxSelectionSlots - 1) {
            sub_0207FD68(application, 6);
        }

        *partyMenuState = PARTY_MENU_STATE_DEFAULT_DP;
        return;
    }

    switch (application->partyMenu->maxSelectionSlots) {
    case 1:
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_NoMoreThanOneMon, TRUE);
        break;
    case 2:
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_NoMoreThanTwoMon, TRUE);
        break;
    case 3:
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_NoMoreThanThreeMon, TRUE);
        break;
    case 4:
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_NoMoreThanFourMon, TRUE);
        break;
    case 5:
        PartyMenu_PrintLongMessage(application, PartyMenu_Text_NoMoreThanFiveMon, TRUE);
        break;
    }

    application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
    *partyMenuState = PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
}
