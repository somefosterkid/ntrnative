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
void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom);
void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom);
void TradeRoom_CreateSprites(TradeRoom *tradeRoom);
void TradeRoom_PollDPadDirection(u32 *direction);
void TradeRoom_PlayTouchedMonCry(TradeRoom *tradeRoom);
void TradeRoom_UpdateCursorGlowColor(u16 *angle);
int TradeRoom_ResolveCursorMoveTarget(int currentSlot, int direction, TradeRoomMonDisplayData *displayData);
void TradeRoom_MoveCursorSprite(int slot, Sprite *sprite, int cursorIdx);
int TradeRoom_UpdateCursor(u32 *directionFlag, int *slotIdx, Sprite *sprite, TradeRoomMonDisplayData *displayData, int side);
int TradeRoom_LoadMonPreviewSprite(int side, Pokemon *mon, u8 *destination, PokemonSpriteTemplate *psTemplate);
void TradeRoom_RecordTradeInJournal(JournalEntry *journalEntry, Pokemon *mon);
void TradeRoom_SendChatotCry(ChatotCry *chatotCryData);
void TradeRoom_AddWaitDialHandle(TradeRoom *tradeRoom);
void TradeRoom_HideWaitDial(TradeRoom *tradeRoom);
BOOL TradeRoom_HasUsablePartyAfterTrade(TradeRoom *tradeRoom);
int TradeRoom_ValidatePartyChecksums(TradeRoom *tradeRoom);
void TradeRoom_ArmConnectionTimeout(TradeRoom *tradeRoom);
void TradeRoom_CheckConnectionTimeout(TradeRoom *tradeRoom);
void TradeRoom_SetPartyNicknames(StringTemplate *strTemplate, Party *party, int templateSlotBase);
void TradeRoom_PrintPartyNicknames(Window *window, StringTemplate *strTemplate, MessageLoader *msgLoader, Party *party, int templateSlotBase);
void TradeRoom_ShowMonDetailCard(Window *window, int side, Party *party, int slot, TradeRoom *tradeRoom);
void TradeRoom_ExecuteTrade(Party *sender, Party *receiver, int senderSlot, int receiverSlot, TradeRoomArgs *trArgs);
void TradeRoom_FreeSpriteRendering(TradeRoom *tradeRoom);
void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);
void TradeRoom_FreePartyIconGraphics(TradeRoom *tradeRoom);
void TradeRoom_RefreshFocusedMonDetails(TradeRoom *tradeRoom);
void TradeRoom_HideMonDetailCard(Window *window, int side, TradeRoom *tradeRoom);
void TradeRoom_CachePokemonDisplayData(Pokemon *mon, TradeRoomMonDisplayData *displayData);
void TradeRoom_SetSpritePosition(Sprite *sprite, int x, int y);
int TradeRoom_ResolveGenderIconState(TradeRoomMonDisplayData *displayData, Party *party, int slot, int genderValue);
void TradeRoom_SendRibbonData(SaveData *saveData);
int TradeRoom_ConnectAndSyncParties(TradeRoom *tradeRoom);
int TradeRoom_UpdateMainLoop(TradeRoom *tradeRoom);
void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);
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
void TradeRoom_AnnounceTradeConfirmed(TradeRoom *tradeRoom);
void TradeRoom_ClearAndPrintMessage(TradeRoom *tradeRoom, int windowIdx, int msgID);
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
void TradeRoom_CreateNetworkObject(TrainerInfo *trainerInfo, PalPad *source, PalPad *destination);

extern const int sSlotScreenPositions[13][2];

extern const int sDetailCardSpriteLayout[6][3];

extern const u8 sCursorMoveCandidates[13][4][6];

#define DP_TEXT_BANK_TRADE_ROOM          316 // D/P msg narc 316 (Platinum TEXT_BANK_TRADE_ROOM 354)
#define DP_TradeRoom_Text_Communicating  20  // narc_0316_00020
#define DP_SEQ_PC_01                     1085 // D/P SEQ_PC_01
#define DP_SEQ_PC_02                     1086 // D/P SEQ_PC_02

// D/P: TradeRoom_LoadBgGraphics and TradeRoom_InitSpriteRendering load their graphics by NARC id (no open NARC),
// and there is no voice chat volume adjust after the BGM
int TradeRoom_Init(ApplicationManager *appMan, int *unused);

void TradeRoom_LoadPartyIconGraphics(NNSG2dCharacterData *charData, int species, int form, int isEgg, int slotIdx, Sprite *sprite);

void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom);

void TradeRoom_RestoreScreenAfterSummary(TradeRoom *tradeRoom);

void TradeRoom_DisplayPartyNicknames(TradeRoom *tradeRoom);

int TradeRoom_Main(ApplicationManager *appMan, int *state);

void TradeRoom_SetPartyNicknames(StringTemplate *strTemplate, Party *party, int templateSlotBase);

void TradeRoom_PrintPartyNicknames(Window *window, StringTemplate *strTemplate, MessageLoader *msgLoader, Party *party, int templateSlotBase);

void TradeRoom_LoadPartyIconSprites(Party *party, int templateSlotBase, TradeRoom *tradeRoom);

int TradeRoom_ConnectAndSyncParties(TradeRoom *tradeRoom)
{
    TradeRoom_CheckConnectionTimeout(tradeRoom);

    switch (tradeRoom->connectStep) {
    case TRADE_CONNECT_LOCK_SHAYMIN_FORM:
        CommTiming_StartSync(80);
        ResetLock(RESET_LOCK_0x2);
        TradeRoom_AddWaitDialHandle(tradeRoom);

        // D/P: no Shaymin form lock (D/P has no Sky Forme)
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_INITIAL_SYNC:
        if (CommTiming_IsSyncState(80)) {
            if (tradeRoom->args->tradeCount == 0) {
                tradeRoom->connectStep = TRADE_CONNECT_START_SYNC_2;
            } else {
                tradeRoom->connectStep = TRADE_CONNECT_WAIT_STAGGER_START;
            }

            if (CommSys_CurNetId() == 0) {
                TradeRoom_SendCommByte(CommSys_CurNetId(), TRADE_CMD_STAGGER_DELAY, LCRNG_RandMod(60) + 3);
            }

            TradeRoom_SendRibbonData(tradeRoom->saveData);
            TradeRoom_ArmConnectionTimeout(tradeRoom);
        }
        break;
    case TRADE_CONNECT_WAIT_STAGGER_START:
        if (tradeRoom->staggerCountdown != 0) {
            tradeRoom->connectStep++;
        }
        break;
    case TRADE_CONNECT_STAGGER_COUNTDOWN:
        tradeRoom->staggerCountdown--;

        if (tradeRoom->staggerCountdown == 0) {
            tradeRoom->connectStep = TRADE_CONNECT_INIT_SYNC_SAVE;
        }
        break;
    case TRADE_CONNECT_INIT_SYNC_SAVE:
        sub_02038ED4(&tradeRoom->syncSaveState);
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_SYNC_SAVE:
        if (sub_02038EDC(tradeRoom->saveData, 2, &tradeRoom->syncSaveState)) {
            tradeRoom->connectStep++;
        }
        break;
    case TRADE_CONNECT_START_SYNC_2:
        sub_0203632C(1);
        CommTiming_StartSync(81);
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_SYNC_2:
        if (CommTiming_IsSyncState(81)) {
            tradeRoom->connectStep++;
        }
        break;
    case TRADE_CONNECT_SEND_PARTY:
        tradeRoom->partySendCount = 0;
        tradeRoom->commMilestone = 0;
        tradeRoom->partyReceiveCount = 0;

        if (CommSys_CurNetId() == 1) {
            TradeRoom_SendParty(CommSys_CurNetId(), tradeRoom->playerParty, tradeRoom->partySendCount);
            tradeRoom->partySendCount++;
        }

        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_PARTY_RECEIVED:
        if (tradeRoom->commMilestone != 0) {
            tradeRoom->connectStep = TRADE_CONNECT_DISPLAY_NICKNAMES;
        }
        break;
    case TRADE_CONNECT_DISPLAY_NICKNAMES:
        tradeRoom->connectStep++;
        TradeRoom_DisplayPartyNicknames(tradeRoom);
        break;
    case TRADE_CONNECT_CACHE_MON_DISPLAY_DATA:
        for (int i = 0; i < TRADE_SLOT_QUIT + 1; i++) {
            tradeRoom->monDisplayData[i].species = 0;
        }

        for (int i = 0; i < Party_GetCurrentCount(tradeRoom->playerParty); i++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(tradeRoom->playerParty, i);
            TradeRoom_CachePokemonDisplayData(mon, &tradeRoom->monDisplayData[i]);
        }

        for (int i = 0; i < Party_GetCurrentCount(tradeRoom->partnerParty); i++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(tradeRoom->partnerParty, i);
            TradeRoom_CachePokemonDisplayData(mon, &tradeRoom->monDisplayData[i + MAX_PARTY_SIZE]);
        }

        tradeRoom->monDisplayData[12].species = 1;
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_CREATE_PALPAD_OBJECT:
        TradeRoom_CreateNetworkObject(CommInfo_TrainerInfo(CommSys_CurNetId()), tradeRoom->palPad, &tradeRoom->palPadNetworkObject);
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_PALPAD_SENT:
        if (tradeRoom->commMilestone == TRADE_MILESTONE_PALPAD_RECEIVED) {
            tradeRoom->connectStep++;
        }
        break;
    case TRADE_CONNECT_SEND_CHATOT_CRY:
        TradeRoom_SendChatotCry(SaveData_GetChatotCry(tradeRoom->saveData));
        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_CHATOT_CRY_AND_SHOW_ICONS:
        if (tradeRoom->commMilestone == TRADE_MILESTONE_CHATOT_CRY_RECEIVED) {
            tradeRoom->connectStep++;

            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 0);
            TradeRoom_LoadPartyIconSprites(tradeRoom->playerParty, 0, tradeRoom);
            TradeRoom_LoadPartyIconSprites(tradeRoom->partnerParty, MAX_PARTY_SIZE, tradeRoom);

            for (int i = 0; i < 2; i++) {
                Sprite_SetDrawFlag(tradeRoom->cursorSprites[i], TRUE);
            }
        }
        break;
    case TRADE_CONNECT_FADE_IN_MAIN_SCREEN:
        BrightnessController_StartTransition(8, 0, -16, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_MAIN_SCREEN);
        Bg_ToggleLayer(BG_LAYER_MAIN_1, 1);
        Bg_ToggleLayer(BG_LAYER_MAIN_2, 1);
        Bg_ToggleLayer(BG_LAYER_MAIN_3, 1);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);

        tradeRoom->connectStep++;
        break;
    case TRADE_CONNECT_WAIT_MAIN_FADE_AND_SHOW_DETAILS:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN)) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(tradeRoom->playerParty, 0);

            tradeRoom->pendingPreviewLoadSide = TradeRoom_LoadMonPreviewSprite(0, mon, tradeRoom->previewSpritePixelBuf[0], &tradeRoom->previewSpriteTemplate[0]);
            TradeRoom_ShowMonDetailCard(tradeRoom->windows, 0, tradeRoom->playerParty, 0, tradeRoom);
            tradeRoom->connectStep++;
        }
        break;
    case TRADE_CONNECT_FADE_IN_SUB_SCREEN:
        BrightnessController_StartTransition(8, 0, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_SUB_SCREEN);
        Bg_ToggleLayer(BG_LAYER_SUB_0, 1);
        Bg_ToggleLayer(BG_LAYER_SUB_1, 1);
        Bg_ToggleLayer(BG_LAYER_SUB_2, 1);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

        tradeRoom->connectStep++;
        TradeRoom_HideWaitDial(tradeRoom);
        break;
    case TRADE_CONNECT_WAIT_SUB_FADE_AND_FINISH:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN)) {
            Window_EraseMessageBox(&tradeRoom->windows[23], 0);
            Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
            TradeRoom_PrintMessage(&tradeRoom->windows[21], TradeRoom_Text_ChoosePokemon, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
            ResetUnlock(RESET_LOCK_0x2);

            return TRADE_PHASE_BROWSING;
        }

        break;
    }

    return TRADE_PHASE_CONNECTING;
}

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

void TradeRoom_LoadBgGraphics(TradeRoom *tradeRoom);

void TradeRoom_InitTransferSystems(void);

void TradeRoom_InitSpriteRendering(TradeRoom *tradeRoom);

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
