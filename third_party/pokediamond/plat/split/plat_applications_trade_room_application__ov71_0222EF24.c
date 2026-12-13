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

void TradeRoom_LoadPartyIconGraphics(NNSG2dCharacterData *charData, int species, int form, int isEgg, int slotIdx, Sprite *sprite);
void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom);
void TradeRoom_VBlankCallback(void *param);
void TradeRoom_ConfigureVRAMBanks(void);
void TradeRoom_InitBackgrounds(BgConfig *bgConfig);
void TradeRoom_InitTransferSystems(void);
void TradeRoom_InitState(TradeRoom *tradeRoom, ApplicationManager *appMan);
void TradeRoom_FreeBackgrounds(BgConfig *bgConfig);
void TradeRoom_CopyPartyGridTilemapToVRAM(BgConfig *bgConfig, int unused1, int unused2);
void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom, NARC *narc);
void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom, NARC *narc);
void TradeRoom_CreateSprites(TradeRoom *tradeRoom);
void TradeRoom_PollDPadDirection(u32 *direction);
void TradeRoom_PlayTouchedMonCry(TradeRoom *tradeRoom);
void TradeRoom_UpdateCursorGlowColor(u16 *angle);
int TradeRoom_ResolveCursorMoveTarget(int currentSlot, int direction, TradeRoomMonDisplayData *displayData);
void TradeRoom_MoveCursorSprite(int slot, Sprite *sprite, int cursorIdx);
int TradeRoom_UpdateCursor(u32 *directionFlag, int *slotIdx, Sprite *sprite, TradeRoomMonDisplayData *displayData, int side);
int TradeRoom_LoadMonPreviewSprite(int side, Pokemon *mon, u8 *destination, PokemonSpriteTemplate *psTemplate);
static void TradeRoom_RecordTradeInJournal(JournalEntry *journalEntry, Pokemon *mon);
static void TradeRoom_SendChatotCry(ChatotCry *chatotCryData);
static void TradeRoom_AddWaitDialHandle(TradeRoom *tradeRoom);
static void TradeRoom_HideWaitDial(TradeRoom *tradeRoom);
static BOOL TradeRoom_HasUsablePartyAfterTrade(TradeRoom *tradeRoom);
static int TradeRoom_ValidatePartyChecksums(TradeRoom *tradeRoom);
static void TradeRoom_ArmConnectionTimeout(TradeRoom *tradeRoom);
static void TradeRoom_CheckConnectionTimeout(TradeRoom *tradeRoom);
void TradeRoom_SetPartyNicknames(StringTemplate *strTemplate, Party *party, int templateSlotBase);
void TradeRoom_PrintPartyNicknames(Window *window, StringTemplate *strTemplate, MessageLoader *msgLoader, Party *party, int templateSlotBase);
void TradeRoom_ShowMonDetailCard(Window *window, int side, Party *party, int slot, TradeRoom *tradeRoom);
static void TradeRoom_ExecuteTrade(Party *sender, Party *receiver, int senderSlot, int receiverSlot, TradeRoomArgs *trArgs);
void TradeRoom_FreeSpriteRendering(TradeRoom *tradeRoom);
void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);
void TradeRoom_FreePartyIconGraphics(TradeRoom *tradeRoom);
void TradeRoom_RefreshFocusedMonDetails(TradeRoom *tradeRoom);
void TradeRoom_HideMonDetailCard(Window *window, int side, TradeRoom *tradeRoom);
void TradeRoom_CachePokemonDisplayData(Pokemon *mon, TradeRoomMonDisplayData *displayData);
static void TradeRoom_SetSpritePosition(Sprite *sprite, int x, int y);
int TradeRoom_ResolveGenderIconState(TradeRoomMonDisplayData *displayData, Party *party, int slot, int genderValue);
static void TradeRoom_SendRibbonData(SaveData *saveData);
int TradeRoom_ConnectAndSyncParties(TradeRoom *tradeRoom);
int TradeRoom_UpdateMainLoop(TradeRoom *tradeRoom);
void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);
static int TradeRoom_HandleBrowseInput(TradeRoom *tradeRoom);
static int TradeRoom_HandleMutualQuitSync(TradeRoom *tradeRoom);
static int TradeRoom_ShowMonActionMenu(TradeRoom *tradeRoom);
static int TradeRoom_ShowPartnerMonActionMenu(TradeRoom *tradeRoom);
static int TradeRoom_HandleQuitConfirm(TradeRoom *tradeRoom);
static int TradeRoom_PromptQuitConfirm(TradeRoom *tradeRoom);
static int TradeRoom_HandleMonActionInput(TradeRoom *tradeRoom);
static int TradeRoom_AnnounceTradeChoice(TradeRoom *tradeRoom);
static int TradeRoom_HandleMutualTradeSync(TradeRoom *tradeRoom);
static int TradeRoom_HandleShowPartnerMonConfirm(TradeRoom *tradeRoom);
static int TradeRoom_WaitForNotificationDismiss(TradeRoom *tradeRoom);
static int TradeRoom_ShowNotification(TradeRoom *tradeRoom);
static int TradeRoom_PromptTradeConfirm(TradeRoom *tradeRoom);
static int TradeRoom_HandleTradeConfirm(TradeRoom *tradeRoom);
static int TradeRoom_HandleMutualTradeConfirmSync(TradeRoom *tradeRoom);
static int TradeRoom_CompleteTrade(TradeRoom *tradeRoom);
static int TradeRoom_PrepareMonSlideAnimation(TradeRoom *tradeRoom);
static int TradeRoom_UpdateSlideAnimation(TradeRoom *tradeRoom);
static int TradeRoom_HandleBallCapsuleWarningConfirm(TradeRoom *tradeRoom);
static int TradeRoom_WarnBallCapsuleDetach(TradeRoom *tradeRoom);
static void TradeRoom_RestoreFullPartyGrid(TradeRoom *tradeRoom);
static void TradeRoom_AnnounceTradeConfirmed(TradeRoom *tradeRoom);
static void TradeRoom_ClearAndPrintMessage(TradeRoom *tradeRoom, int windowIdx, int msgID);
static void TradeRoom_SetSlideAnimPath(VecFx32 path[], int startX, int startY, int endX, int endY);
static void TradeRoom_ApplySlideAnimStep(Sprite *iconSprite, Sprite *itemSprite, Sprite *capsuleSprite, int step, VecFx32 path[], TradeRoomMonDisplayData *displayData);
void TradeRoom_ShowPartnerMonDetails(TradeRoom *tradeRoom, int slotIdx);
void TradeRoom_ScrollBackground(TradeRoom *tradeRoom);
void TradeRoom_PrintMonNickname(Window *window, Party *party, int slot, int unused, int xOrCenter);
static int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom);
static int TradeRoom_HandleRegisterFriendConfirm(TradeRoom *tradeRoom);
static int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);
static int TradeRoom_BuildFriendListMenu(TradeRoom *tradeRoom);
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

void TradeRoom_HideMonDetailCard(Window *window, int side, TradeRoom *tradeRoom)
{
    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[side], FALSE);
    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[2 + side], FALSE);
    Sprite_SetDrawFlag(tradeRoom->detailCardSprites[4 + side], FALSE);
    Window_ClearAndCopyToVRAM(&window[26 + side]);
    Window_ClearAndCopyToVRAM(&window[28 + side]);
    Window_ClearAndCopyToVRAM(&window[30 + side]);
    Window_ClearAndCopyToVRAM(&window[32 + side]);
}

void TradeRoom_CreateSprites(TradeRoom *tradeRoom)
{
    SpriteResourcesHeader_Init(&tradeRoom->mainSpriteResourcesHeader, 0, 0, 0, 0, 0xffffffff, 0xffffffff, 0, 2, tradeRoom->spriteResourceCollections[0], tradeRoom->spriteResourceCollections[1], tradeRoom->spriteResourceCollections[2], tradeRoom->spriteResourceCollections[3], NULL, NULL);
    SpriteResourcesHeader_Init(&tradeRoom->subSpriteResourcesHeader, 1, 1, 1, 1, 0xffffffff, 0xffffffff, 0, 0, tradeRoom->spriteResourceCollections[0], tradeRoom->spriteResourceCollections[1], tradeRoom->spriteResourceCollections[2], tradeRoom->spriteResourceCollections[3], NULL, NULL);

    AffineSpriteListTemplate aslTemplate;

    aslTemplate.list = tradeRoom->spriteList;
    aslTemplate.resourceData = &tradeRoom->mainSpriteResourcesHeader;
    aslTemplate.position.x = FX32_CONST(32);
    aslTemplate.position.y = FX32_CONST(96);
    aslTemplate.position.z = 0;
    aslTemplate.affineScale.x = FX32_ONE;
    aslTemplate.affineScale.y = FX32_ONE;
    aslTemplate.affineScale.z = FX32_ONE;
    aslTemplate.affineZRotation = 0;
    aslTemplate.priority = 0;
    aslTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    aslTemplate.heapID = HEAP_ID_TRADE_ROOM;

    for (int i = 0; i < 2; i++) {
        aslTemplate.position.x = FX32_ONE * sSlotScreenPositions[i][0];
        aslTemplate.position.y = FX32_ONE * sSlotScreenPositions[i][1];
        tradeRoom->cursorSprites[i] = SpriteList_AddAffine(&aslTemplate);
        Sprite_SetAnimateFlag(tradeRoom->cursorSprites[i], 1);
        TradeRoom_MoveCursorSprite(tradeRoom->selectedSlot[i], tradeRoom->cursorSprites[i], i);
        Sprite_SetPriority(tradeRoom->cursorSprites[i], 100);
        Sprite_SetDrawFlag(tradeRoom->cursorSprites[i], FALSE);
    }

    for (int i = 0; i < TRADE_SLOT_QUIT; i++) {
        aslTemplate.position.x = FX32_ONE * (sSlotScreenPositions[i][0] + 16);
        aslTemplate.position.y = FX32_ONE * (sSlotScreenPositions[i][1] - 6);
        tradeRoom->iconSprites[i] = SpriteList_AddAffine(&aslTemplate);
        Sprite_SetAnimateFlag(tradeRoom->iconSprites[i], 1);
        Sprite_SetAnim(tradeRoom->iconSprites[i], 5 + i);
        Sprite_SetPriority(tradeRoom->iconSprites[i], 5);
        Sprite_SetDrawFlag(tradeRoom->iconSprites[i], FALSE);
    }

    for (int i = 0; i < TRADE_SLOT_QUIT; i++) {
        aslTemplate.position.x = FX32_ONE * (sSlotScreenPositions[i][0] + 16 + 20);
        aslTemplate.position.y = FX32_ONE * (sSlotScreenPositions[i][1] + 16);
        aslTemplate.priority = 0;
        tradeRoom->itemIconSprites[i] = SpriteList_AddAffine(&aslTemplate);
        Sprite_SetPriority(tradeRoom->itemIconSprites[i], 3);
        Sprite_SetDrawFlag(tradeRoom->itemIconSprites[i], FALSE);
    }

    for (int i = 0; i < TRADE_SLOT_QUIT; i++) {
        aslTemplate.position.x = FX32_ONE * (sSlotScreenPositions[i][0] + 16 + 20 + 9);
        aslTemplate.position.y = FX32_ONE * (sSlotScreenPositions[i][1] + 16);
        aslTemplate.priority = 0;
        tradeRoom->capsuleIconSprites[i] = SpriteList_AddAffine(&aslTemplate);
        Sprite_SetPriority(tradeRoom->capsuleIconSprites[i], 3);
        Sprite_SetDrawFlag(tradeRoom->capsuleIconSprites[i], FALSE);
    }

    aslTemplate.position.x = FX32_ONE * (128 - 4 * 8);
    aslTemplate.position.y = FX32_ONE * (8 * 8 + 2);
    tradeRoom->convergeIndicatorSprite = SpriteList_AddAffine(&aslTemplate);
    Sprite_SetAnimateFlag(tradeRoom->convergeIndicatorSprite, 1);
    Sprite_SetAnim(tradeRoom->convergeIndicatorSprite, 20);
    Sprite_SetDrawFlag(tradeRoom->convergeIndicatorSprite, FALSE);

    for (int i = 0; i < 6; i++) {
        aslTemplate.resourceData = &tradeRoom->subSpriteResourcesHeader;
        aslTemplate.position.x = FX32_ONE * sDetailCardSpriteLayout[i][0];
        aslTemplate.position.y = FX32_ONE * (sDetailCardSpriteLayout[i][1]) + (192 << FX32_SHIFT);
        aslTemplate.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
        tradeRoom->detailCardSprites[i] = SpriteList_AddAffine(&aslTemplate);
        Sprite_SetDrawFlag(tradeRoom->detailCardSprites[i], FALSE);
        Sprite_SetAnimateFlag(tradeRoom->detailCardSprites[i], 0);
        Sprite_SetAnim(tradeRoom->detailCardSprites[i], sDetailCardSpriteLayout[i][2]);
    }
}

void TradeRoom_PollDPadDirection(u32 *direction)
{
    int pressedCount = 0;
    int dir = 0;

    if (JOY_REPEAT(PAD_KEY_UP)) {
        dir = 1;
        pressedCount++;
    }

    if (JOY_REPEAT(PAD_KEY_DOWN)) {
        dir = 2;
        pressedCount++;
    }

    if (JOY_REPEAT(PAD_KEY_LEFT)) {
        dir = 3;
        pressedCount++;
    }

    if (JOY_REPEAT(PAD_KEY_RIGHT)) {
        dir = 4;
        pressedCount++;
    }

    if (pressedCount) {
        *direction = dir;
    }
}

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

int TradeRoom_HandleMutualQuitSync(TradeRoom *tradeRoom);

int TradeRoom_ShowMonActionMenu(TradeRoom *tradeRoom);

int TradeRoom_HandleMonActionInput(TradeRoom *tradeRoom);

int TradeRoom_AnnounceTradeChoice(TradeRoom *tradeRoom);

int TradeRoom_HandleMutualTradeSync(TradeRoom *tradeRoom);

int TradeRoom_PrepareMonSlideAnimation(TradeRoom *tradeRoom);

void TradeRoom_SetSlideAnimPath(VecFx32 path[], int startX, int startY, int endX, int endY);

void TradeRoom_ApplySlideAnimStep(Sprite *iconSprite, Sprite *itemSprite, Sprite *capsuleSprite, int step, VecFx32 path[], TradeRoomMonDisplayData *displayData);

int TradeRoom_UpdateSlideAnimation(TradeRoom *tradeRoom);

void TradeRoom_RestoreFullPartyGrid(TradeRoom *tradeRoom);

int TradeRoom_PromptTradeConfirm(TradeRoom *tradeRoom);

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
