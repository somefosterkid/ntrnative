#include "applications/trade_room/application.h"

#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_error.h"
#include "generated/game_records.h"
#include "generated/species.h"
#include "generated/species_data_params.h"

#include "struct_decls/wi_fi_list.h"
#include "struct_defs/chatot_cry.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/trade_room/comm.h"
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"

#include "bag.h"
#include "battle_frontier_save.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "char_transfer.h"
#include "character_sprite.h"
#include "charcode_util.h"
#include "chatot_cry.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "item.h"
#include "journal.h"
#include "list_menu.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pal_pad.h"
#include "party.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_window.h"
#include "ribbon_save_data.h"
#include "rtc.h"
#include "save_catchrecords.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_chatot.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "system_vars.h"
#include "text.h"
#include "touch_screen.h"
#include "trainer_info.h"
#include "unk_020363E8.h"
#include "unk_02038ED4.h"
#include "unk_02038F8C.h"
#include "unk_0203909C.h"
#include "unk_02092494.h"
#include "vars_flags.h"
#include "vram_transfer.h"
#include "wifi_list.h"

#include "constdata/const_020F410C.h"
#include "res/text/bank/pal_pad.h"
#include "res/text/bank/trade_room.h"

enum TradeRoomSyncStatus {
    TRADE_STATUS_QUIT = 1,
    TRADE_STATUS_CHOSE_TRADE,
    TRADE_STATUS_CONFIRMED,
    TRADE_STATUS_DECLINED,
};

enum TradeRoomMonActionChoice {
    MON_ACTION_SUMMARY,
    MON_ACTION_TRADE,
    MON_ACTION_CANCEL,
};

enum TradeRoomPartnerMonActionChoice {
    PARTNER_MON_ACTION_SUMMARY,
    PARTNER_MON_ACTION_CANCEL,
};

enum TradeRoomChecksumResult {
    TRADE_CHECKSUM_OK,
    TRADE_CHECKSUM_YOUR_MON_INVALID,
    TRADE_CHECKSUM_PARTNER_MON_INVALID,
};

enum TradeRoomState {
    TRADE_STATE_FADE_IN,
    TRADE_STATE_RUNNING,
    TRADE_STATE_CLOSING,
};

enum TradeRoomPhase {
    TRADE_PHASE_CONNECTING,
    TRADE_PHASE_BROWSING,
    TRADE_PHASE_CLOSING,
    TRADE_PHASE_START_SUMMARY_TRANSITION,
    TRADE_PHASE_WAIT_FADE_OUT_FOR_SUMMARY,
    TRADE_PHASE_WAIT_SUMMARY_SCREEN,
    TRADE_PHASE_FADE_IN_AFTER_SUMMARY,
    TRADE_PHASE_WAIT_FADE_IN_AFTER_SUMMARY,
};

enum TradeRoomConnectStep {
    TRADE_CONNECT_LOCK_SHAYMIN_FORM,
    TRADE_CONNECT_WAIT_INITIAL_SYNC,
    TRADE_CONNECT_WAIT_STAGGER_START,
    TRADE_CONNECT_STAGGER_COUNTDOWN,
    TRADE_CONNECT_INIT_SYNC_SAVE,
    TRADE_CONNECT_SYNC_SAVE,
    TRADE_CONNECT_START_SYNC_2,
    TRADE_CONNECT_WAIT_SYNC_2,
    TRADE_CONNECT_SEND_PARTY,
    TRADE_CONNECT_WAIT_PARTY_RECEIVED,
    TRADE_CONNECT_DISPLAY_NICKNAMES,
    TRADE_CONNECT_CACHE_MON_DISPLAY_DATA,
    TRADE_CONNECT_CREATE_PALPAD_OBJECT,
    TRADE_CONNECT_WAIT_PALPAD_SENT,
    TRADE_CONNECT_SEND_CHATOT_CRY,
    TRADE_CONNECT_WAIT_CHATOT_CRY_AND_SHOW_ICONS,
    TRADE_CONNECT_FADE_IN_MAIN_SCREEN,
    TRADE_CONNECT_WAIT_MAIN_FADE_AND_SHOW_DETAILS,
    TRADE_CONNECT_FADE_IN_SUB_SCREEN,
    TRADE_CONNECT_WAIT_SUB_FADE_AND_FINISH,
};

#define TRADE_SLOT_QUIT              (MAX_PARTY_SIZE * 2)
#define TRADE_FRIENDSHIP_RESET_VALUE 70

static void TradeRoom_LoadPartyIconGraphics(NNSG2dCharacterData *charData, int species, int form, int isEgg, int slotIdx, Sprite *sprite);
static void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom);
static void TradeRoom_VBlankCallback(void *param);
static void TradeRoom_ConfigureVRAMBanks(void);
static void TradeRoom_InitBackgrounds(BgConfig *bgConfig);
static void TradeRoom_InitTransferSystems(void);
static void TradeRoom_InitState(TradeRoom *tradeRoom, ApplicationManager *appMan);
static void TradeRoom_FreeBackgrounds(BgConfig *bgConfig);
static void TradeRoom_CopyPartyGridTilemapToVRAM(BgConfig *bgConfig, int unused1, int unused2);
static void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom, NARC *narc);
static void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom, NARC *narc);
static void TradeRoom_CreateSprites(TradeRoom *tradeRoom);
static void TradeRoom_PollDPadDirection(u32 *direction);
static void TradeRoom_PlayTouchedMonCry(TradeRoom *tradeRoom);
static void TradeRoom_UpdateCursorGlowColor(u16 *angle);
static int TradeRoom_ResolveCursorMoveTarget(int currentSlot, int direction, TradeRoomMonDisplayData *displayData);
static void TradeRoom_MoveCursorSprite(int slot, Sprite *sprite, int cursorIdx);
static int TradeRoom_UpdateCursor(u32 *directionFlag, int *slotIdx, Sprite *sprite, TradeRoomMonDisplayData *displayData, int side);
static int TradeRoom_LoadMonPreviewSprite(int side, Pokemon *mon, u8 *destination, PokemonSpriteTemplate *psTemplate);
void TradeRoom_RecordTradeInJournal(JournalEntry *journalEntry, Pokemon *mon);
static void TradeRoom_SendChatotCry(ChatotCry *chatotCryData);
void TradeRoom_AddWaitDialHandle(TradeRoom *tradeRoom);
void TradeRoom_HideWaitDial(TradeRoom *tradeRoom);
BOOL TradeRoom_HasUsablePartyAfterTrade(TradeRoom *tradeRoom);
static int TradeRoom_ValidatePartyChecksums(TradeRoom *tradeRoom);
void TradeRoom_ArmConnectionTimeout(TradeRoom *tradeRoom);
void TradeRoom_CheckConnectionTimeout(TradeRoom *tradeRoom);
static void TradeRoom_SetPartyNicknames(StringTemplate *strTemplate, Party *party, int templateSlotBase);
static void TradeRoom_PrintPartyNicknames(Window *window, StringTemplate *strTemplate, MessageLoader *msgLoader, Party *party, int templateSlotBase);
static void TradeRoom_ShowMonDetailCard(Window *window, int side, Party *party, int slot, TradeRoom *tradeRoom);
void TradeRoom_ExecuteTrade(Party *sender, Party *receiver, int senderSlot, int receiverSlot, TradeRoomArgs *trArgs);
static void TradeRoom_FreeSpriteRendering(TradeRoom *tradeRoom);
static void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);
static void TradeRoom_FreePartyIconGraphics(TradeRoom *tradeRoom);
static void TradeRoom_RefreshFocusedMonDetails(TradeRoom *tradeRoom);
void TradeRoom_HideMonDetailCard(Window *window, int side, TradeRoom *tradeRoom);
static void TradeRoom_CachePokemonDisplayData(Pokemon *mon, TradeRoomMonDisplayData *displayData);
void TradeRoom_SetSpritePosition(Sprite *sprite, int x, int y);
static int TradeRoom_ResolveGenderIconState(TradeRoomMonDisplayData *displayData, Party *party, int slot, int genderValue);
static void TradeRoom_SendRibbonData(SaveData *saveData);
static int TradeRoom_ConnectAndSyncParties(TradeRoom *tradeRoom);
static int TradeRoom_UpdateMainLoop(TradeRoom *tradeRoom);
static void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);
int TradeRoom_HandleBrowseInput(TradeRoom *tradeRoom);
int TradeRoom_HandleMutualQuitSync(TradeRoom *tradeRoom);
int TradeRoom_ShowMonActionMenu(TradeRoom *tradeRoom);
int TradeRoom_ShowPartnerMonActionMenu(TradeRoom *tradeRoom);
int TradeRoom_HandleQuitConfirm(TradeRoom *tradeRoom);
int TradeRoom_PromptQuitConfirm(TradeRoom *tradeRoom);
int TradeRoom_HandleMonActionInput(TradeRoom *tradeRoom);
int TradeRoom_AnnounceTradeChoice(TradeRoom *tradeRoom);
int TradeRoom_HandleMutualTradeSync(TradeRoom *tradeRoom);
int TradeRoom_HandleShowPartnerMonConfirm(TradeRoom *tradeRoom);
int TradeRoom_WaitForNotificationDismiss(TradeRoom *tradeRoom);
int TradeRoom_ShowNotification(TradeRoom *tradeRoom);
int TradeRoom_PromptTradeConfirm(TradeRoom *tradeRoom);
int TradeRoom_HandleTradeConfirm(TradeRoom *tradeRoom);
int TradeRoom_HandleMutualTradeConfirmSync(TradeRoom *tradeRoom);
int TradeRoom_CompleteTrade(TradeRoom *tradeRoom);
int TradeRoom_PrepareMonSlideAnimation(TradeRoom *tradeRoom);
int TradeRoom_UpdateSlideAnimation(TradeRoom *tradeRoom);
int TradeRoom_HandleBallCapsuleWarningConfirm(TradeRoom *tradeRoom);
int TradeRoom_WarnBallCapsuleDetach(TradeRoom *tradeRoom);
void TradeRoom_RestoreFullPartyGrid(TradeRoom *tradeRoom);
static void TradeRoom_AnnounceTradeConfirmed(TradeRoom *tradeRoom);
static void TradeRoom_ClearAndPrintMessage(TradeRoom *tradeRoom, int windowIdx, int msgID);
void TradeRoom_SetSlideAnimPath(VecFx32 path[], int startX, int startY, int endX, int endY);
void TradeRoom_ApplySlideAnimStep(Sprite *iconSprite, Sprite *itemSprite, Sprite *capsuleSprite, int step, VecFx32 path[], TradeRoomMonDisplayData *displayData);
void TradeRoom_ShowPartnerMonDetails(TradeRoom *tradeRoom, int slotIdx);
void TradeRoom_ScrollBackground(TradeRoom *tradeRoom);
void TradeRoom_PrintMonNickname(Window *window, Party *party, int slot, int unused, int xOrCenter);
int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom);
int TradeRoom_HandleRegisterFriendConfirm(TradeRoom *tradeRoom);
int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);
int TradeRoom_BuildFriendListMenu(TradeRoom *tradeRoom);
void TradeRoom_OpenMonSummary(TradeRoom *tradeRoom, int side);
static void TradeRoom_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination);

extern const int sSlotScreenPositions[13][2];

extern const int sDetailCardSpriteLayout[6][3];

extern const u8 sCursorMoveCandidates[13][4][6];

int TradeRoom_Init(ApplicationManager *appMan, int *unused);

void TradeRoom_LoadPartyIconGraphics(NNSG2dCharacterData *charData, int species, int form, int isEgg, int slotIdx, Sprite *sprite);

void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom);

void TradeRoom_RestoreScreenAfterSummary(TradeRoom *tradeRoom);

void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);

int TradeRoom_Main(ApplicationManager *appMan, int *state);

void TradeRoom_SetPartyNicknames(StringTemplate *strTemplate, Party *party, int templateSlotBase);

void TradeRoom_PrintPartyNicknames(Window *window, StringTemplate *strTemplate, MessageLoader *msgLoader, Party *party, int templateSlotBase);

void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);

int TradeRoom_ConnectAndSyncParties(TradeRoom *tradeRoom);

void TradeRoom_CachePokemonDisplayData(Pokemon *mon, TradeRoomMonDisplayData *displayData);

void TradeRoom_ShowPartnerMonDetails(TradeRoom *tradeRoom, int slotIdx);

void TradeRoom_RefreshFocusedMonDetails(TradeRoom *tradeRoom);

int TradeRoom_UpdateMainLoop(TradeRoom *tradeRoom);

void TradeRoom_FreeSpriteRendering(TradeRoom *tradeRoom);

void TradeRoom_FreePartyIconGraphics(TradeRoom *tradeRoom);

int TradeRoom_Exit(ApplicationManager *appMan, int *unused);

void TradeRoom_VBlankCallback(void *param);

void TradeRoom_ConfigureVRAMBanks(void);

void TradeRoom_InitBackgrounds(BgConfig *bgConfig);

void TradeRoom_InitState(TradeRoom *tradeRoom, ApplicationManager *appMan);

void TradeRoom_FreeBackgrounds(BgConfig *bgConfig);

void TradeRoom_LoadTilemapMember(u32 narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 unused, u32 size, BOOL compressed, u32 heapID);

void TradeRoom_CopyPartyGridTilemapToVRAM(BgConfig *bgConfig, int unused1, int unused2);

void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom, NARC *narc);

void TradeRoom_InitTransferSystems(void);

void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom, NARC *narc);

int TradeRoom_LoadMonPreviewSprite(int side, Pokemon *mon, u8 *destination, PokemonSpriteTemplate *psTemplate);

void TradeRoom_PrintMonNickname(Window *window, Party *party, int slot, int unused, int xOrCenter);

int TradeRoom_ResolveGenderIconState(TradeRoomMonDisplayData *displayData, Party *party, int slot, int genderValue);

void TradeRoom_ShowMonDetailCard(Window *window, int side, Party *party, int slot, TradeRoom *tradeRoom);

void TradeRoom_HideMonDetailCard(Window *window, int side, TradeRoom *tradeRoom);

void TradeRoom_CreateSprites(TradeRoom *tradeRoom);

void TradeRoom_PollDPadDirection(u32 *direction);

extern const TouchScreenRect sMonCryTouchRect[2];

void TradeRoom_PlayTouchedMonCry(TradeRoom *tradeRoom);

void TradeRoom_UpdateCursorGlowColor(u16 *angle);

int TradeRoom_ResolveCursorMoveTarget(int currentSlot, int direction, TradeRoomMonDisplayData *displayData);

extern const int sCursorZoneAnimFrames[2][3];

void TradeRoom_MoveCursorSprite(int slot, Sprite *sprite, int cursorIdx);

int TradeRoom_UpdateCursor(u32 *directionFlag, int *slotIdx, Sprite *sprite, TradeRoomMonDisplayData *displayData, int side);

void TradeRoom_SendCommByte(int unused, int cmd, int value);

void TradeRoom_SyncValueToPartner(TradeRoom *tradeRoom, int cmd, int value);

void *TradeRoom_OffsetPartyPtr(Party *party, int index);

void TradeRoom_SendParty(int netId, Party *party, int index);

void TradeRoom_SendRibbonData(SaveData *saveData);

void TradeRoom_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination) // nearly identical to PalPad_CreateNetworkObject
;

void TradeRoom_SendChatotCry(ChatotCry *chatotCryData);

int TradeRoom_HandleBrowseInput(TradeRoom *tradeRoom);

extern const u8 visiblePages[9];

void TradeRoom_OpenMonSummary(TradeRoom *tradeRoom, int side);

int TradeRoom_PromptQuitConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleQuitConfirm(TradeRoom *tradeRoom);

int TradeRoom_ShowNotification(TradeRoom *tradeRoom);

int TradeRoom_WaitForNotificationDismiss(TradeRoom *tradeRoom);

void TradeRoom_PrintPalPadMessage(TradeRoom *tradeRoom, int entryId);

int TradeRoom_HandleAbandonRegistrationConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleDeleteFriendConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleFriendListMenuInput(TradeRoom *tradeRoom);

int TradeRoom_BuildFriendListMenu(TradeRoom *tradeRoom);

int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleRegisterFriendConfirm(TradeRoom *tradeRoom);

int TradeRoom_WaitForCancelSync(TradeRoom *unused);

int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);

int TradeRoom_CheckForFriendRegistration(TradeRoom *tradeRoom);

int TradeRoom_HandleMutualQuitSync(TradeRoom *tradeRoom)
{
    if ((tradeRoom->partnerSyncStatus[0] != 0) && (tradeRoom->partnerSyncStatus[1] != 0)) {
        if ((tradeRoom->partnerSyncStatus[0] == TRADE_STATUS_QUIT) && (tradeRoom->partnerSyncStatus[1] == TRADE_STATUS_QUIT)) {
            tradeRoom->subStepCallback = TradeRoom_CheckForFriendRegistration;
        } else {
            tradeRoom->subStepCallback = TradeRoom_ShowNotification;
        }

        tradeRoom->partnerSyncStatus[0] = 0;
        tradeRoom->partnerSyncStatus[1] = 0;
        tradeRoom->notificationMsgId = TradeRoom_Text_FriendWantsToTrade;
    }

    return TRADE_PHASE_CONNECTING;
}

int TradeRoom_ShowMonActionMenu(TradeRoom *tradeRoom)
{
    MenuTemplate menuTemplate;

    menuTemplate.fontID = FONT_SYSTEM;
    menuTemplate.xSize = 1;
    menuTemplate.ySize = 3;
    menuTemplate.lineSpacing = 0;
    menuTemplate.suppressCursor = FALSE;
    menuTemplate.loopAround = FALSE;

    StringTemplate_SetNickname(tradeRoom->strTemplate2, 0, Pokemon_GetBoxPokemon(Party_GetPokemonBySlotIndex(tradeRoom->playerParty, tradeRoom->selectedSlot[0])));
    Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
    TradeRoom_PrintMessage(&tradeRoom->windows[22], TradeRoom_Text_MonSelected, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate2);

    tradeRoom->actionMenuChoices = StringList_New(3, HEAP_ID_TRADE_ROOM);

    StringList_AddFromMessageBank(tradeRoom->actionMenuChoices, tradeRoom->msgLoader, TradeRoom_Text_SummaryOption, MON_ACTION_SUMMARY);
    StringList_AddFromMessageBank(tradeRoom->actionMenuChoices, tradeRoom->msgLoader, TradeRoom_Text_TradeOption, MON_ACTION_TRADE);
    StringList_AddFromMessageBank(tradeRoom->actionMenuChoices, tradeRoom->msgLoader, TradeRoom_Text_CancelOption, MON_ACTION_CANCEL);

    menuTemplate.choices = tradeRoom->actionMenuChoices;
    menuTemplate.window = &tradeRoom->windows[24];

    TradeRoom_DrawActionMenuFrame(&tradeRoom->windows[24]);

    tradeRoom->actionMenu = Menu_NewAndCopyToVRAM(&menuTemplate, 8, 0, 0, HEAP_ID_TRADE_ROOM, PAD_BUTTON_B);
    tradeRoom->subStepCallback = TradeRoom_HandleMonActionInput;

    return TRADE_PHASE_CONNECTING;
}

int TradeRoom_HandleMonActionInput(TradeRoom *tradeRoom)
{
    switch (Menu_ProcessInput(tradeRoom->actionMenu)) {
    case MON_ACTION_SUMMARY:
        Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
        TradeRoom_PrintMessage(&tradeRoom->windows[21], TradeRoom_Text_ChoosePokemon, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        Menu_Free(tradeRoom->actionMenu, NULL);
        StringList_Free(tradeRoom->actionMenuChoices);
        tradeRoom->subStepCallback = TradeRoom_HandleBrowseInput;
        return TRADE_PHASE_START_SUMMARY_TRANSITION;
        break;
    case MON_ACTION_TRADE:
        Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
        TradeRoom_PrintMessage(&tradeRoom->windows[23], TradeRoom_Text_Communicating, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        Menu_Free(tradeRoom->actionMenu, NULL);
        StringList_Free(tradeRoom->actionMenuChoices);
        tradeRoom->subStepCallback = TradeRoom_AnnounceTradeChoice;
        break;
    case MON_ACTION_CANCEL:
    case MENU_CANCEL:
        Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
        TradeRoom_PrintMessage(&tradeRoom->windows[21], TradeRoom_Text_ChoosePokemon, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        Menu_Free(tradeRoom->actionMenu, NULL);
        StringList_Free(tradeRoom->actionMenuChoices);
        tradeRoom->subStepCallback = TradeRoom_HandleBrowseInput;
        break;
    }

    return TRADE_PHASE_CONNECTING;
}

int TradeRoom_AnnounceTradeChoice(TradeRoom *tradeRoom)
{
    Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
    TradeRoom_PrintMessage(&tradeRoom->windows[23], TradeRoom_Text_Communicating, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
    TradeRoom_SyncValueToPartner(tradeRoom, TRADE_CMD_SYNC_STATUS, TRADE_STATUS_CHOSE_TRADE);

    tradeRoom->subStepCallback = TradeRoom_HandleMutualTradeSync;

    return TRADE_PHASE_CONNECTING;
}

int TradeRoom_HandleMutualTradeSync(TradeRoom *tradeRoom)
{
    if ((tradeRoom->partnerSyncStatus[0] != 0) && (tradeRoom->partnerSyncStatus[1] != 0)) {
        if ((tradeRoom->partnerSyncStatus[0] == TRADE_STATUS_CHOSE_TRADE) && (tradeRoom->partnerSyncStatus[1] == TRADE_STATUS_CHOSE_TRADE)) {
            tradeRoom->subStepCallback = TradeRoom_PrepareMonSlideAnimation;
        } else {
            tradeRoom->subStepCallback = TradeRoom_ShowNotification;
        }

        tradeRoom->notificationMsgId = TradeRoom_Text_TradeCanceled;
        tradeRoom->partnerSyncStatus[0] = 0;
        tradeRoom->partnerSyncStatus[1] = 0;
    }

    return TRADE_PHASE_CONNECTING;
}

int TradeRoom_PrepareMonSlideAnimation(TradeRoom *tradeRoom)
{
    for (int i = 0; i < MAX_PARTY_SIZE; i++) {
        if (i != tradeRoom->selectedSlot[0]) {
            Sprite_SetDrawFlag(tradeRoom->iconSprites[i], FALSE);

            if (tradeRoom->monDisplayData[i].heldItemType) {
                Sprite_SetDrawFlag(tradeRoom->itemIconSprites[i], FALSE);
            }

            if (tradeRoom->monDisplayData[i].ballCapsuleId) {
                Sprite_SetDrawFlag(tradeRoom->capsuleIconSprites[i], FALSE);
            }
        }

        Window_ClearAndScheduleCopyToVRAM(&tradeRoom->windows[7 + i]);

        if (i != (tradeRoom->selectedSlot[1] - MAX_PARTY_SIZE)) {
            Sprite_SetDrawFlag(tradeRoom->iconSprites[i + MAX_PARTY_SIZE], FALSE);

            if (tradeRoom->monDisplayData[i + MAX_PARTY_SIZE].heldItemType) {
                Sprite_SetDrawFlag(tradeRoom->itemIconSprites[i + MAX_PARTY_SIZE], FALSE);
            }

            if (tradeRoom->monDisplayData[i + MAX_PARTY_SIZE].ballCapsuleId) {
                Sprite_SetDrawFlag(tradeRoom->capsuleIconSprites[i + MAX_PARTY_SIZE], FALSE);
            }
        }

        Window_ClearAndScheduleCopyToVRAM(&tradeRoom->windows[13 + i]);
    }

    Sprite_SetDrawFlag(tradeRoom->cursorSprites[0], FALSE);
    Sprite_SetDrawFlag(tradeRoom->cursorSprites[1], FALSE);

    TradeRoom_SetSlideAnimPath(tradeRoom->playerSlidePath, sSlotScreenPositions[tradeRoom->selectedSlot[0]][0] + 16, sSlotScreenPositions[tradeRoom->selectedSlot[0]][1] + -6, 6 * 8, 6 * 8);
    TradeRoom_SetSlideAnimPath(tradeRoom->partnerSlidePath, sSlotScreenPositions[tradeRoom->selectedSlot[1]][0] + 16, sSlotScreenPositions[tradeRoom->selectedSlot[1]][1] + -6, 22 * 8, 6 * 8);

    tradeRoom->slideAnimFrame = 0;
    tradeRoom->subStepCallback = TradeRoom_UpdateSlideAnimation;

    return TRADE_PHASE_CONNECTING;
}

void TradeRoom_SetSlideAnimPath(VecFx32 path[], int startX, int startY, int endX, int endY)
{
    path[0].x = FX32_ONE * startX;
    path[0].y = FX32_ONE * startY;
    path[1].x = FX32_ONE * endX;
    path[1].y = FX32_ONE * endY;
}

void TradeRoom_ApplySlideAnimStep(Sprite *iconSprite, Sprite *itemSprite, Sprite *capsuleSprite, int step, VecFx32 path[], TradeRoomMonDisplayData *displayData)
{
    VecFx32 iconPos;

    iconPos.x = path[0].x + ((path[1].x - path[0].x) / 20) * step;
    iconPos.y = path[0].y + ((path[1].y - path[0].y) / 20) * step;

    Sprite_SetPosition(iconSprite, &iconPos);

    if (displayData->heldItemType) {
        VecFx32 itemPos;
        itemPos.x = iconPos.x + 20 * FX32_ONE;
        itemPos.y = iconPos.y + (16 + 6) * FX32_ONE;
        Sprite_SetPosition(itemSprite, &itemPos);
    }

    if (displayData->ballCapsuleId) {
        VecFx32 capsulePos;
        capsulePos.x = iconPos.x + (20 + 8) * FX32_ONE;
        capsulePos.y = iconPos.y + (16 + 6) * FX32_ONE;
        Sprite_SetPosition(capsuleSprite, &capsulePos);
    }
}

int TradeRoom_UpdateSlideAnimation(TradeRoom *tradeRoom)
{
    tradeRoom->slideAnimFrame++;

    TradeRoom_ApplySlideAnimStep(tradeRoom->iconSprites[tradeRoom->selectedSlot[0]], tradeRoom->itemIconSprites[tradeRoom->selectedSlot[0]], tradeRoom->capsuleIconSprites[tradeRoom->selectedSlot[0]], tradeRoom->slideAnimFrame, tradeRoom->playerSlidePath, &tradeRoom->monDisplayData[tradeRoom->selectedSlot[0]]);
    TradeRoom_ApplySlideAnimStep(tradeRoom->iconSprites[tradeRoom->selectedSlot[1]], tradeRoom->itemIconSprites[tradeRoom->selectedSlot[1]], tradeRoom->capsuleIconSprites[tradeRoom->selectedSlot[1]], tradeRoom->slideAnimFrame, tradeRoom->partnerSlidePath, &tradeRoom->monDisplayData[tradeRoom->selectedSlot[1]]);

    if (tradeRoom->slideAnimFrame == 20 + 1) {
        TradeRoom_PrintMonNickname(&tradeRoom->windows[19], tradeRoom->playerParty, tradeRoom->selectedSlot[0], 8, 1);
        TradeRoom_PrintMonNickname(&tradeRoom->windows[20], tradeRoom->partnerParty, tradeRoom->selectedSlot[1] - MAX_PARTY_SIZE, 8, 1);
        TradeRoom_ShowPartnerMonDetails(tradeRoom, tradeRoom->selectedSlot[1]);
        tradeRoom->subStepCallback = TradeRoom_PromptTradeConfirm;
        Sprite_SetDrawFlag(tradeRoom->convergeIndicatorSprite, TRUE);
    }

    return TRADE_PHASE_CONNECTING;
}

void TradeRoom_RestoreFullPartyGrid(TradeRoom *tradeRoom)
{
    Window_ClearAndScheduleCopyToVRAM(&tradeRoom->windows[19]);
    Window_ClearAndScheduleCopyToVRAM(&tradeRoom->windows[20]);

    for (int i = 0; i < TRADE_SLOT_QUIT; i++) {
        if (tradeRoom->monDisplayData[i].species != 0) {
            TradeRoom_SetSpritePosition(tradeRoom->iconSprites[i], sSlotScreenPositions[i][0] + 16, sSlotScreenPositions[i][1] + -6);
            Sprite_SetDrawFlag(tradeRoom->iconSprites[i], TRUE);

            if (tradeRoom->monDisplayData[i].heldItemType) {
                TradeRoom_SetSpritePosition(tradeRoom->itemIconSprites[i], sSlotScreenPositions[i][0] + (16 + 20), sSlotScreenPositions[i][1] + 16);
                Sprite_SetDrawFlag(tradeRoom->itemIconSprites[i], TRUE);
            }

            if (tradeRoom->monDisplayData[i].ballCapsuleId) {
                TradeRoom_SetSpritePosition(tradeRoom->capsuleIconSprites[i], sSlotScreenPositions[i][0] + (16 + 20 + 8), sSlotScreenPositions[i][1] + 16);
                Sprite_SetDrawFlag(tradeRoom->capsuleIconSprites[i], TRUE);
            }

            Window_ScheduleCopyToVRAM(&tradeRoom->windows[7 + i]);
        }
    }

    Sprite_SetDrawFlag(tradeRoom->cursorSprites[0], TRUE);
    Sprite_SetDrawFlag(tradeRoom->cursorSprites[1], TRUE);
    TradeRoom_HideMonDetailCard(tradeRoom->windows, 1, tradeRoom);
    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[3], FALSE);
    Sprite_SetDrawFlag(tradeRoom->convergeIndicatorSprite, FALSE);
}

int TradeRoom_PromptTradeConfirm(TradeRoom *tradeRoom)
{
    Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
    StringTemplate_SetNickname(tradeRoom->strTemplate2, 0, Pokemon_GetBoxPokemon(Party_GetPokemonBySlotIndex(tradeRoom->playerParty, tradeRoom->selectedSlot[0])));
    StringTemplate_SetNickname(tradeRoom->strTemplate2, 1, Pokemon_GetBoxPokemon(Party_GetPokemonBySlotIndex(tradeRoom->partnerParty, tradeRoom->selectedSlot[1] - MAX_PARTY_SIZE)));

    TradeRoom_PrintMessage(&tradeRoom->windows[23], TradeRoom_Text_ConfirmTrade, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate2);
    tradeRoom->subStepCallback = TradeRoom_HandleTradeConfirm;

    return TRADE_PHASE_CONNECTING;
}

void TradeRoom_AnnounceTradeConfirmed(TradeRoom *tradeRoom);

void TradeRoom_ClearAndPrintMessage(TradeRoom *tradeRoom, int windowIdx, int msgID);

int TradeRoom_HandleTradeConfirm(TradeRoom *tradeRoom);

int TradeRoom_WarnBallCapsuleDetach(TradeRoom *tradeRoom);

int TradeRoom_HandleBallCapsuleWarningConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleMutualTradeConfirmSync(TradeRoom *tradeRoom);

int TradeRoom_CompleteTrade(TradeRoom *tradeRoom);

int TradeRoom_ShowPartnerMonActionMenu(TradeRoom *tradeRoom);

int TradeRoom_HandleShowPartnerMonConfirm(TradeRoom *tradeRoom);

void TradeRoom_ExecuteTrade(Party *sender, Party *receiver, int senderSlot, int receiverSlot, TradeRoomArgs *trArgs);

void TradeRoom_RecordTradeInJournal(JournalEntry *journalEntry, Pokemon *mon);

void TradeRoom_ScrollBackground(TradeRoom *tradeRoom);

void TradeRoom_SetSpritePosition(Sprite *sprite, int x, int y);

void TradeRoom_AddWaitDialHandle(TradeRoom *tradeRoom);

void TradeRoom_HideWaitDial(TradeRoom *tradeRoom);

BOOL TradeRoom_HasUsablePartyAfterTrade(TradeRoom *tradeRoom);

int TradeRoom_ValidatePartyChecksums(TradeRoom *tradeRoom);

void TradeRoom_ArmConnectionTimeout(TradeRoom *tradeRoom);

void TradeRoom_CheckConnectionTimeout(TradeRoom *tradeRoom);
