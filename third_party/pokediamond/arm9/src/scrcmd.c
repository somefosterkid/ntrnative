#include "scrcmd.h"

#include "global.h"

#include "constants/global_fieldmap.h"
#include "constants/items.h"
#include "constants/sndseq.h"
#include "constants/weather.h"

#include "msgdata/msg.naix"
#include "msgdata/msg/narc_0327.h"

#include "PAD_pad.h"
#include "bag.h"
#include "bg_window.h"
#include "blackout.h"
#include "camera.h"
#include "easy_chat.h"
#include "encounter.h"
#include "fashion_case.h"
#include "gf_rtc.h"
#include "hall_of_fame.h"
#include "main.h"
#include "map_object.h"
#include "math_util.h"
#include "message_format.h"
#include "msgdata.h"
#include "options.h"
#include "party.h"
#include "player_avatar.h"
#include "player_data.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "poketch.h"
#include "render_window.h"
#include "safari_zone.h"
#include "save.h"
#include "save_system_info.h"
#include "seal.h"
#include "task.h"
#include "text.h"
#include "text_02054590.h"
#include "unk_020040F4.h"
#include "unk_0200CA44.h"
#include "unk_02022504.h"
#include "unk_02029FB0.h"
#include "unk_020337E8.h"
#include "unk_020377F0.h"
#include "unk_0204AF24.h"
#include "unk_0204B0A0.h"
#include "unk_0205EC84.h"
#include "unk_0206015C.h"
#include "unk_02064E20.h"
#include "unk_0208890C.h"

struct FieldMenuManager;
struct DressUpPhoto;
struct UndergroundRecord;
struct Underground;
struct WiFiList;

extern void *FieldSysGetAttrAddr(FieldSystem *fieldSystem, enum ScriptEnvField id);
extern ScriptContext *CreateScriptContext(FieldSystem *fieldSystem, u16 id);
extern void FieldSystem_FlagSet(FieldSystem *fieldSystem, u16 flag);
extern void FlagClear(FieldSystem *fieldSystem, u16 flag);
extern u8 FieldSystem_FlagCheck(FieldSystem *fieldSystem, u16 flag);
extern void TrainerFieldSystem_FlagSet(FieldSystem *fieldSystem, u16 flag);
extern void TrainerFlagClear(FieldSystem *fieldSystem, u16 flag);
extern u8 TrainerFieldSystem_FlagCheck(FieldSystem *fieldSystem, u16 flag);
extern void ov05_ShowMessageInField(ScriptContext *ctx, MsgData *msgData, u16 id);
extern void ScriptMessage_Show(ScriptContext *ctx, MsgData *msgData, u16 msgId, u32 param4, void *param5);
extern void ScriptMessage_ShowSentence(ScriptContext *ctx, u16 typ, u16 id, u16 word1, s16 word2, u8 param5);
extern MessageFormat *ov06_02244210(SaveData *sav, u16 poke, u16 sex, u8 flag, u8 *unk);
extern void ScriptMessage_ShowTemplate(ScriptContext *ctx, MessageFormat *messageFormat, u8 param2, u32 param3);
extern void ScriptMessageOptions_Init(void *param0, ScriptContext *ctx);
extern BOOL CommSys_IsInitialized(void);
extern void FieldSystem_ShowStartMenu(FieldSystem *arg);
extern void Signpost_SetTypeAndNARCMemberIdx(struct Signpost *param0, u8 type, u16 map);
extern void Signpost_SetCommand(struct Signpost *param0, u32 param1);
extern void Signpost_DoCurrentCommand(FieldSystem *fieldSystem);
extern Window *Signpost_GetWindow(struct Signpost *param0);
extern BOOL Signpost_IsDone(struct Signpost *param0);
extern void Signpost_GetType(struct Signpost *param0);
extern u32 Std_CreateYesNoMenu(BgConfig *param0, u8 **param1, u32 param2, u32 param3, u32 param4);
extern u32 sub_020021AC(u32 param0, u32 param1);
extern struct FieldMenuManager *FieldMenuManager_New(FieldSystem *fieldSystem, u8 param1, u8 param2, u8 param3, u8 param4, u16 *param5, MessageFormat *messageFormat, Window *window, MsgData *msgData);
extern void FieldMenuManager_AddMenuEntry(struct FieldMenuManager *param0, u32 param1, u32 param2);
extern void FieldMenuManager_ShowSingleColumnMenu(struct FieldMenuManager *param0);
extern u32 UnionRoom_HasChatEnded(struct UnionRoomManager *param0);
extern void ov05_021E1ECC(struct FieldMenuManager *param0);
extern struct FieldMenuManager *FieldMenuManager_New2(FieldSystem *fieldSystem, u8 param1, u8 param2, u8 param3, u8 param4, u16 *param5, MessageFormat *messageFormat, Window *window, MsgData *msgData);
extern void FieldMenuManager_AddListMenuEntry(struct FieldMenuManager *param0, u8 param1, u8 param2, u8 param3);
extern void FieldMenuManager_ShowListMenuWithCursorPosition(struct FieldMenuManager *param0);
extern void FieldMenuManager_ShowMultiColumnMenu(struct FieldMenuManager *param0, u8 param1);
extern void FieldMenuManager_SetHorizontalAnchor(struct FieldMenuManager *param0, u8 param1);
extern void FieldMenuManager_SetVerticalAnchor(struct FieldMenuManager *param0, u8 param1);
extern SysTask *MapObject_StartAnimation(LocalMapObject *event, const void *ptr);
extern BOOL MapObject_HasAnimationEnded(SysTask *param0);
extern void MapObject_FinishAnimation(SysTask *param0);
extern u32 LocalMapObj_CheckAnimationFinished(LocalMapObject *event);
extern LocalMapObject *sub_0205E7C4(LocalMapObject *event);
extern u32 sub_02034B64(FieldSystem *fieldSystem);
extern const ObjectEvent *MapHeaderData_GetObjectEvents(FieldSystem *fieldSystem);
extern u32 MapObject_RecalculateObjectHeight(LocalMapObject *target);
extern VecFx32 *MapObject_GetPositionVector(LocalMapObject *target);
extern void LandDataManager_TrackTarget(VecFx32 *target, struct LandDataManager *param1);
extern u32 Direction_GetOpposite(u32 direction);
extern void ov05_021F1EC0(LocalMapObject *event, u32 param1);
extern u16 SealCase_CountUniqueSeals(SealCase *sealCase);
extern u16 SealCase_CountSealOccurrenceAnywhere(SealCase *sealCase, u16 sealId);
extern void GiveOrTakeSeal(SealCase *sealCase, u16 sealId, s16 amount);
extern PartyMenuAppData *FieldSystem_OpenPartyMenu_SelectPokemon(u32 param0, FieldSystem *fieldSystem);
extern PartyMenuAppData *FieldSystem_OpenPartyMenu_SelectForTrade(u32 param0, FieldSystem *fieldSystem);
extern PartyMenuAppData *FieldSystem_OpenPartyMenu_SelectForUnionRoomBattle(FieldTask *taskManager, u32 param1);
extern u16 PartyMenu_GetSelectedSlot(PartyMenuAppData *partyMenu);
extern u16 PartyMenu_GetMenuSelectionResult(PartyMenuAppData *partyMenu);
extern void *FieldSystem_OpenPartyMenu_SelectForContest(u32 param0, FieldSystem *fieldSystem, u16 param2, u16 param3, u16 param4, u16 param5);
extern void *FieldSystem_GetPartyMenuMonSummary(u32 param0, FieldSystem *fieldSystem, u16 param2);
extern u16 PokemonSummary_GetPartySlot(void *runningAppData);
extern u16 VsSeeker_GetRematchTrainerID(FieldSystem *fieldSystem, LocalMapObject *event, u16 param2);
extern void *JournalEntry_CreateEventUsedPCBox(u32 param0);
extern void JournalEntry_SaveData(struct JournalEntry *param0, void *param1, u32 param2);
extern SaveFashionData *Save_FashionData_Get(SaveData *save);
extern BOOL CheckPortraitSlotFull(SaveFashionData *fashionData, u32 portraitSlot);
extern BOOL CheckContestPortraitSlotFull(SaveFashionData *fashionData, u32 portraitSlot);
extern void ov05_021F02C4(FieldSystem *fieldSystem);
extern void sub_0206F3B8(FieldTask *taskManager);
extern u16 CommSys_CurNetId(void);
extern void VsSeeker_Start(FieldTask *taskManager, MessageFormat *messageFormat, u16 *ptr);
extern void VsSeeker_SetMoveCodeForFacingDirection(FieldSystem *fieldSystem, LocalMapObject *lastInteracted);
extern void sub_0208A338(FieldTask *taskManager);
extern void sub_020380CC(FieldTask *taskManager, u16 *param1, SaveData *save, u16 partyPos, u16 param4);
extern void sub_02038130(FieldSystem *fieldSystem, FashionAppData *fashionData);
extern struct DressUpPhoto *sub_02027008(SaveFashionData *fashionData, u32 param1);
extern void DressUpPhoto_SetTitle(struct DressUpPhoto *param0, u16 param1);
extern void ShowGeonetScreen(FieldSystem *fieldSystem);
extern void ShowSealCapsuleEditor(FieldTask *taskManager, SaveData *save);
extern void TownMapContext_Init(FieldSystem *fieldSystem, TownMapContext *townMap, u32 param2);
extern void TownMap_Show(FieldSystem *fieldSystem, TownMapContext *townMap);
extern SavePoffinData *Save_PoffinData_Get(SaveData *save);
extern u32 PoffinCase_CountFilledSlots(SavePoffinData *savePoffinData);
extern void FieldSystem_OpenBattleTowerRecordsApp(FieldSystem *fieldSystem, ScrCmdUnkStruct01D9 *param1);
extern void LaunchStoragePCInterface(FieldSystem *fieldSystem, PCBoxAppData *pcBoxAppData);
extern void sub_020383F8(FieldSystem *fieldSystem);
extern void TrainerCase_OpenUnionRoomCase(FieldSystem *fieldSystem);
extern void sub_020383D8(FieldTask *taskManager);
extern void *sub_0203842C(FieldSystem *fieldSystem);
extern void CallTask_GameClear(FieldTask *taskManager);
extern HallOfFame *FieldTask_OpenPCHallOfFameScreen(FieldSystem *fieldSystem);
extern void FieldSystem_LaunchGTSApp(FieldSystem *fieldSystem, u16 param1);
extern void sub_0206F3D8(FieldTask *taskManager, u16 *param1);
extern void sub_020386A4(FieldSystem *fieldSystem, StarterSelectionData *starterSelectionData);
extern void SystemVars_SetPlayerStarter(SaveVarsFlags *flags, u16 state);
extern BagScreenAppData *FieldSystem_CreateBagContext(FieldSystem *fieldSystem, u8 mode);
extern u16 BagContext_GetSelectedItem(BagScreenAppData *bagScreenAppData);
extern void sub_02037E18(FieldTask *taskManager, u16 *param1, u16 *param2, u16 *param3);
extern void BeginNormalPaletteFade(u32 pattern, u32 typeTop, u32 typeBottom, u16 colour, u32 duration, u32 framesPer, enum HeapID heapID);
extern void ResetVisibleHardwareWindows(u32 param0);
extern BOOL IsPaletteFadeFinished(void);
extern void CallTask_ScriptWarp(FieldTask *taskManager, u16 mapId, s32 param2, u16 x, u16 y, u16 dir);
extern void FieldTask_StartChangeMapColosseum(FieldTask *taskManager, u16 mapId, s32 param2, u16 x, u16 y, u16 dir);
extern void sub_02049FFC(FieldTask *taskManager);
extern LocalFieldData *Save_LocalFieldData_Get(SaveData *save);
extern Location *sub_02034DC8(LocalFieldData *localFieldData);
extern void CallFieldTask_RockClimb(FieldTask *taskManager, u32 playerDirection, u16 partyPosition);
extern void RadarChain_Clear(struct RadarChain *param0);
extern void CallFieldTask_Surf(FieldTask *taskManager, u32 playerDirection, u16 partyPosition);
extern void FieldTask_StartMapChangeFly(FieldSystem *fieldSystem, u16 mapId, s32 warpId, u16 x, u16 y, u32 direction);
extern u32 LocalFieldData_GetWeatherType(LocalFieldData *localFieldData);
extern void ov05_021DC174(struct UnkStruct_ov5_021D5EF8_t *param0, u32 weather);
extern void LocalFieldData_SetWeatherType(LocalFieldData *localFieldData, u32 weather);
extern void CallFieldTask_Waterfall(FieldTask *taskManager, u32 playerDirection, u16 partyPosition);
extern void *HMCutIn_StartTask(FieldSystem *fieldSystem, u32 param1, Pokemon *mon, u32 playerGender);
extern BOOL HMCutIn_IsFinished(void *param0);
extern void HMCutIn_EndTask(void *param0);
extern void ov05_021E7030(FieldTask *taskManager);
extern void FieldSystem_SetSavedMusicId(FieldSystem *fieldSystem, u16 musicId);
extern void FieldSystem_PlayOrFadeToNewMusicId(FieldSystem *fieldSystem, u16 musicId, u32 param2);
extern void Field_PlayerAvatar_OrrTransitionFlags(PlayerAvatar *playerAvatar, u32 transitionFlags);
extern void Field_PlayerAvatar_ApplyTransitionFlags(PlayerAvatar *playerAvatar);
extern u16 FieldSystem_GetOverriddenMusicId(FieldSystem *fieldSystem, u32 mapId);
extern RoamerSaveData *Save_Roamers_Get(SaveData *save);
extern u32 Roamers_GetRand(RoamerSaveData *roamerSaveData, u32 index);
extern void GetSwarmInfoFromRand(u32 rand, u16 *map, u16 *species);
extern u16 Save_VarsFlags_GetStarter(SaveVarsFlags *state);
extern u32 CommClub_CheckWindowOpenClient(void);
extern void CommClub_StartBattleClient(FieldSystem *fieldSystem, u16 param1, u16 param2, u16 param3);
extern void CommClub_StartBattleServer(FieldSystem *fieldSystem, u16 param1, u16 param2, u16 param3);
extern u32 CommClub_CheckWindowOpenServer(void);
extern void LocalFieldData_SetDynamicWarp(LocalFieldData *localFieldData, Location *warp);
extern void sub_02080C38(FieldTask *taskManager);
extern Location *LocalFieldData_GetDynamicWarp(LocalFieldData *localFieldData);
extern u16 MapNumToFloorNo(u32 mapId);
extern void PrintCurrentFloorInNewWindow(FieldSystem *fieldSystem, u32 x, u32 y, u16 *var, MessageFormat *messageFormat);
extern u16 Pokedex_GetRatingMessageID_Local(u32 param0, u16 param1);
extern u16 Pokedex_GetRatingMessageID_National(u32 param0, u16 param1);
extern void UpdateHoneyTree(FieldSystem *fieldSystem);
extern u16 CheckHoneyTree(FieldSystem *fieldSystem);
extern void HoneyTree_StopShaking(FieldSystem *fieldSystem);
extern void FieldSystem_LaunchSignatureApp(FieldSystem *fieldSystem);
extern u16 Field_SaveGame(FieldSystem *fieldSystem);
extern void Field_GivePoketch(FieldTask *taskManager);
extern void CommTiming_StartSync(u8 param0);
extern s32 CommSys_ConnectedCount(void);
extern BOOL CommTiming_IsSyncState(u8 param0);
extern void sub_0203168C(void);
extern u16 UnionRoom_GetTrainerCasePlayerMessage(MessageFormat *messageFormat);
extern u16 UnionRoom_GetTealaMessage(struct UnionRoomManager *param0, MessageFormat *messageFormat);
extern void sub_02031C54(void);
extern void sub_02031C64(void);
extern void UnionRoom_SetStatus(u16 param0);
extern void UnionRoom_DoGreeting(MessageFormat *messageFormat, u32 unk0, u16 objId, PlayerProfile *playerProfile, SaveEasyChat *easyChat);
extern void CommFieldCmd_Init(FieldSystem *fieldSystem);
extern void sub_02052F74(struct UnkStruct_0205C22C_t *param0);
extern void CommManager_UnionRestartSearch(void);
extern u16 UnionRoom_GetPartySelectionCancelState(struct UnionRoomManager *param0);
extern u16 sub_02052A10(struct UnionRoomManager *param0, u32 objectId, u32 param2, MessageFormat *messageFormat);
extern u16 UnionRoom_GetInteractionType(struct UnionRoomManager *param0, u32 objectId);
extern u16 sub_02052544(struct UnionRoomManager *param0, u32 objectId, u32 param2);
extern u32 UnionRoom_GetConnectState(struct UnionRoomManager *param0);
extern void sub_020534DC(MapObjectManager *mapObjectManager, struct UnkStruct_0205C22C_t *param1);
extern void sub_02031C2C(void);
extern void UnionRoom_SendActivity(struct UnionRoomManager *param0, u32 param1, u32 param2);
extern u32 UnionRoom_GetActivityAnswer(struct UnionRoomManager *param0);
extern void UnionRoom_ResetActivity(struct UnionRoomManager *param0);
extern u32 UnionRoom_GetActivityProposal(struct UnionRoomManager *param0);
extern u32 UnionRoom_SendChatEnded(struct UnionRoomManager *param0, u32 param1);
extern void Appearance_LoadVariants(u32 trainerId, u32 playerGender, MessageFormat *messageFormat);
extern u16 Appearance_CalculateFromTrainerInfo(u32 trainerId, u32 playerGender, u32 param2);
extern u16 Appearance_GetData(u32 playerGender, u16 param1, u16 param2);
extern void sub_02049EA4(FieldTask *taskManager);
extern void LocalFieldData_SetBlackoutSpawn(LocalFieldData *localFieldData, u16 spawnPoint);
extern void HealParty(Party *playerParty);
extern void FieldCommManager_EndBattleNoSync(void);
extern u32 sub_02031810(void);
extern u32 CommServerClient_IsInitialized(void);
extern void FieldCommManager_EndBattleSync(void);
extern void FieldCommManager_EnterBattleRoom(FieldSystem *fieldSystem);
extern void CommPlayer_SetDir(u16 param0);
extern void SetEventDefaultXYPos(FieldSystem *fieldSystem, u16 objectId, u16 x, u16 y);
extern void SetEventDefaultDirection(FieldSystem *fieldSystem, u16 objectId, u16 direction);
extern void SetWarpXYPos(FieldSystem *fieldSystem, u16 warpId, u16 x, u16 y);
extern void SetBgEventXYPos(FieldSystem *fieldSystem, u16 bgEventId, u16 x, u16 y);
extern void SetEventDefaultMovement(FieldSystem *fieldSystem, u16 objectId, u16 movement);
extern void DoorAnimation_FindDoorAndLoad(FieldSystem *fieldSystem, u32 x, u32 y, u8 doorId);
extern void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, u8 doorId);
extern void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, u8 doorId);
extern void DoorAnimation_PlayOpenAnimation(FieldSystem *fieldSystem, u8 doorId);
extern void DoorAnimation_PlayCloseAnimation(FieldSystem *fieldSystem, u8 doorId);
extern void InitPastoriaGym(FieldSystem *fieldSystem);
extern void CheckPastoriaGymButton(FieldSystem *fieldSystem);
extern void InitHearthomeGym(FieldSystem *fieldSystem);
extern void MoveHearthomeGymElevator(FieldSystem *fieldSystem);
extern void InitCanalaveGym(FieldSystem *fieldSystem);
extern void InitVeilstoneGym(FieldSystem *fieldSystem);
extern void InitSunyshoreGym(FieldSystem *fieldSystem, u8 room);
extern void RotateSunyshoreGymGear(FieldSystem *fieldSystem, u8 rotation);
extern void HatchEggInParty(FieldSystem *fieldSystem);
extern void *UndergroundVendors_ReturnNull(u16 param0, FieldSystem *fieldSystem, u32 mapObjectId);
extern u16 UndergroundVendors_ReturnFFFE(void *param0);
extern u8 UndergroundVendors_PrintNPCMessage(u16 param0);
extern void UndergroundVendors_EraseMessageBoxWindow(void);
extern void UndergroundVendors_SetTreasureNameForPrinter(u8 param0, u16 param1);
extern void UndergroundVendors_SetTrapNameForPrinter(u8 param0, u16 param1);
extern void SetEternaGymFlowerClockState(FieldTask *taskManager, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5);
extern void sub_02066818(FieldTask *taskManager);
extern void RankingsMachine_InitFieldTask(FieldTask *taskManager, u16 param1);
extern u16 Field_CheckPokemonSizeRecord(FieldSystem *fieldSystem, u16 partyPosition);
extern void Field_SetPokemonSizeRecord(FieldSystem *fieldSystem, u16 partyPosition);
extern void Field_BufferPartyPokemonSize(FieldSystem *fieldSystem, u8 intStrBuffer, u8 decimalStrBuffer, u16 partyPosition);
extern void Field_BufferPokemonRecordSize(FieldSystem *fieldSystem, u8 intStrBuffer, u8 decimalStrBuffer, u16 species);
extern struct Journal *SaveData_GetJournal(SaveData *saveData);
extern struct JournalEntry *Journal_GetSavedPage(struct Journal *param0, u32 param1);
extern void sub_02048C58(FieldSystem *fieldSystem);
extern void *JournalEntry_CreateEventGameCorner(u32 param0);
extern void *JournalEntry_CreateEventSafariGame(u32 param0);
extern void *JournalEntry_CreateEventObtainedItem(u16 param0, u32 param1);
extern void *JournalEntry_CreateEventUsedMove(u8 param0, u16 param1, u32 param2);
extern void SystemVars_SetSizeContestRecord(SaveVarsFlags *state, u32 param1);
extern FashionCase *Save_FashionData_GetFashionCase(SaveFashionData *saveFashionData);
extern void sub_020271A4(FashionCase *fashionCase, u16 param1, u16 param2);
extern BOOL FashionCase_CanFitAccessoryCount(FashionCase *fashionCase, u32 param1, u16 param2);
extern u16 FashionCase_GetAccessoryCount(FashionCase *fashionCase, u16 param1);
extern void FashionCase_AddBackdrop(FashionCase *fashionCase, u16 param1);
extern u16 FashionCase_HasBackdrop(FashionCase *fashionCase, u16 param1);
extern PokedexAppData *FieldSystem_ShowDiploma(FieldSystem *fieldSystem, enum HeapID heapID, BOOL isNational);
extern void TrophyGarden_AddNewMon(SaveData *saveData);
extern u16 TrophyGarden_GetSlot1Species(SaveData *saveData);
extern u16 *LocalFieldData_GetSafariBallsCounter(LocalFieldData *localFieldData);
extern u16 *LocalFieldData_GetSafariStepsCounter(LocalFieldData *localFieldData);
extern void Save_VarsFlags_SetSafariSysFlag(SaveVarsFlags *varsFlags);
extern void TVBroadcast_ResetSafariGameData(SafariZone *safariZone);
extern void Save_VarsFlags_ClearSafariSysFlag(SaveVarsFlags *varsFlags);
extern void TVSegment_Save_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem);
extern u16 SpearPillarSequence(FieldSystem *fieldSystem, u8 operation);
extern void GreatMarshTram_MoveToLocation(FieldSystem *fieldSystem, u16 var, u16 type);
extern u16 GreatMarshTram_CheckLocation(FieldSystem *fieldSystem, u16 position);
extern u16 Save_VarsFlags_GetSpiritombTalkCounter(SaveVarsFlags *varsFlags);
extern void SystemVars_SetNewsPressDeadline(SaveVarsFlags *varsFlags, u16 param1);
extern u16 SystemVars_GetNewsPressDeadline(SaveVarsFlags *varsFlags);
extern void sub_0202AA00(SaveData *saveData);
extern void Save_CreateRoamerByID(SaveData *saveData, u8 roamer);
extern NPCTradeAppData *NPCTradeApp_Init(enum HeapID heapID, u8 tradeId);
extern u16 NPCTradeApp_GetOfferedSpecies(NPCTradeAppData *npcTradeAppData);
extern u16 NPCTradeApp_GetRequestedSpecies(NPCTradeAppData *npcTradeAppData);
extern void CallTask_NPCTrade(FieldTask *taskManager, NPCTradeAppData *npcTradeAppData, u16 partyPosition, enum HeapID heapID);
extern void NPCTradeApp_Delete(NPCTradeAppData *npcTradeAppData);
extern void OpenBattleRegulationMenu(FieldTask *taskManager, u16 *var);
extern u16 FootprintType_SpeciesHasPrint(u16 species);
extern u16 FootprintType_GetTypeFromSpecies(u16 species);
extern void CallTask_PokecenterAnimation(FieldSystem *fieldSystem, u8 balls);
extern void FieldSystem_PlayElevatorAnimation(FieldSystem *fieldSystem, u8 direction, u8 length);
extern void FieldSystem_PlayBoatCutscene(FieldSystem *fieldSystem, u8 shipDirection, u8 playerOrientation, u16 destId, u16 destX, u16 destZ);
extern s32 ov06_0224D14C(PlayerProfile *playerProfile, u16 param1, u16 param2, u16 param3, u16 param4);
extern struct UndergroundRecord *SaveData_GetUndergroundRecord(SaveData *saveData);
extern u16 UndergroundRecord_GetCapturedFlagCount(struct UndergroundRecord *param0);
extern void ov06_0224C678(FieldSystem *fieldSystem, u8 param1);
extern void ov06_0224C6E8(FieldSystem *fieldSystem, u8 param1);
extern void ov06_0224C6F4(FieldSystem *fieldSystem, u8 param1);
extern u16 ov05_021E7184(FieldSystem *fieldSystem);
extern void ov05_021E71E8(u32 playerState);
extern void FieldSystem_PlayHealingAnimation_HallOfFame(FieldSystem *fieldSystem, u8 param0);
extern void sub_0206486C(FieldSystem *fieldSystem);
extern void PlatformLift_Trigger(FieldSystem *fieldSystem);
extern BOOL PlatformLift_WasNotUsedWhenEnteredMap(FieldSystem *fieldSystem);
extern void LakeGuardianContainmentUnit_InitAnimations(FieldSystem *fieldSystem);
extern void LakeGuardianContainmentUnit_Deactivate(FieldSystem *fieldSystem);
extern void sub_020389CC(FieldTask *taskManager, u16 param1);
extern void MapObject_Shake(FieldTask *taskManager, LocalMapObject *mapObject, u16 count, u16 frames, u16 x, u16 y);
extern void MapObject_Flicker(FieldTask *taskManager, LocalMapObject *mapObject, u16 count, u16 frames);
extern u16 Save_PlayerHasAllRegisInParty(SaveData *saveData);
extern void Save_VarsFlags_SetSpiritombTalkCounter(SaveVarsFlags *varsFlags, u32 value);
extern void SystemVars_SetHiddenLocationMagic(SaveVarsFlags *varsFlags, u16 alternativeId);
extern void sub_0205F50C(SaveVarsFlags *varsFlags, u16 alternativeId);
extern u32 SystemVars_GetConsecutiveBonusRoundWins(SaveVarsFlags *varsFlags);
extern u16 SystemVars_GetDailyRandomLevel(SaveVarsFlags *varsFlags);
extern void FashionCase_RemoveAccessory(FashionCase *fashionCase, u16 param1, u16 param2);
extern void CallTask_UseSunyshoreBinoculars(FieldSystem *fieldSystem);
extern void SystemVars_InitDailyRandomLevel(SaveData *saveData);
extern u16 SystemVars_GetDepartmentStoreBuyCount(SaveVarsFlags *varsFlags);
extern void MapHeaderData_SetWarpEventDestHeaderID(FieldSystem *fieldSystem, u8 param1, u16 param2);
extern u16 sub_0205F720(SaveVarsFlags *varsFlags);
extern u16 SystemVars_GetUndergroundFossilsUnearthed(SaveVarsFlags *varsFlags);
extern u16 SystemVars_GetUndergroundTrapsSet(SaveVarsFlags *varsFlags);
extern Poffin *Poffin_New(enum HeapID heapID);
extern u32 Poffin_MakePoffin(Poffin *poffin, u8 *bytes, u8 param2, u32 param3);
extern u16 PoffinCase_AddPoffin(SavePoffinData *savePoffinData, Poffin *poffin);
extern u16 PoffinCase_GetEmptySlot(SavePoffinData *savePoffinData);
extern u16 SystemVars_CheckDistributionEvent(SaveVarsFlags *varsFlags, u8 eventId);
extern void *FieldSystem_OpenPartyMenu_SelectForDaycare(enum HeapID heapID, FieldSystem *fieldSystem, u16 param2);
extern void ov06_0224F12C(FieldSystem *fieldSystem, u16 *var, u32 param2, enum HeapID heapID);
extern u16 SystemVars_GetUndergroundTalkCounter(SaveVarsFlags *varsFlags);
extern void ov06_02239944(FieldTask *taskManager);
extern void ov06_02239AAC(FieldTask *taskManager);
extern struct WiFiList *SaveData_GetWiFiList(SaveData *saveData);
extern u16 WiFiList_GetValidFriendsCount(struct WiFiList *param0);
extern struct Underground *SaveData_GetUnderground(SaveData *saveData);
extern void Underground_SetUnusedCollectedOrbFlag(struct Underground *param0);
extern void NetworkIcon_Init(void);
extern void NetworkIcon_Destroy(void);
extern void FieldSystem_SyncMapObjectsToSave(FieldSystem *fieldSystem);
extern Location *LocalFieldData_GetSpecialSpawnWarpPtr(LocalFieldData *localFieldData);
extern u16 GetTrainerCardLevel(FieldSystem *fieldSystem);
extern SaveStatsPrinter *Field_SaveStatsPrinter_New(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);
extern void Field_SaveStatsPrinter_Print(SaveStatsPrinter *saveStatsPrinter);
extern void Field_SaveStatsPrinter_RemoveFromScreen(SaveStatsPrinter *saveStatsPrinter);
extern void Field_SaveStatsPrinter_Delete(SaveStatsPrinter *saveStatsPrinter);
extern void FieldSystem_SetTemporaryMapChange(FieldSystem *fieldSystem, u8 value);

u8 UNK_021C5A0C[4];

extern u8 *UNK_020F34E0;
extern const u32 UNK_020F34FC[PARTY_SIZE];
extern const u16 UNK_020F3538[18];

BOOL sub_0203BC04(ScriptContext *ctx); // can't be static, referenced in scrcmd_move_relearner.c

static BOOL RunPauseTimer(ScriptContext *ctx);
static u32 Compare(u16 a, u16 b);
static BOOL sub_02039CC8(ScriptContext *ctx);
static BOOL sub_0203A2F0(ScriptContext *ctx);
static BOOL sub_0203A46C(ScriptContext *ctx);
static BOOL sub_0203A4AC(ScriptContext *ctx);
static BOOL sub_0203A4E0(ScriptContext *ctx);
static BOOL sub_0203A570(ScriptContext *ctx);
static BOOL sub_0203A6C8(ScriptContext *ctx);
static BOOL sub_0203A8A0(ScriptContext *ctx);
static BOOL sub_0203A94C(ScriptContext *ctx);
static BOOL sub_0203AA0C(ScriptContext *ctx);
static BOOL sub_0203AB00(ScriptContext *ctx);
static BOOL sub_0203AD2C(ScriptContext *ctx);
static BOOL sub_0203AD78(ScriptContext *ctx);
static LocalMapObject *sub_0203B120(FieldSystem *fieldSystem, u16 eventId);
static BOOL IsAllMovementFinished(ScriptContext *ctx);
static void sub_0203B174(FieldSystem *fieldSystem, SysTask *param1, void *param2);
static void sub_0203B1A8(SysTask *task, UnkStruct_0203B174 *param1);
static BOOL sub_0203B218(ScriptContext *ctx);
 BOOL sub_0203BB90(ScriptContext *ctx);
static BOOL sub_0203BBBC(ScriptContext *ctx);
static BOOL Script_CheckPortraitSlotFull(FieldSystem *fieldSystem, BOOL isContest, u32 portraitSlot);
static FashionAppData *sub_0203BC6C(enum HeapID heapID, FieldSystem *fieldSystem, BOOL isContest, u32 portraitSlot);
static BOOL sub_0203BE9C(ScriptContext *ctx);
static BOOL sub_0203C71C(ScriptContext *ctx);
static BOOL sub_0203C9F8(ScriptContext *ctx);
static BOOL sub_0203CCF8(ScriptContext *ctx);
static BOOL sub_0203CD90(ScriptContext *ctx);
static BOOL sub_0203D314(ScriptContext *ctx);
static BOOL sub_0203D47C(ScriptContext *ctx);
static BOOL sub_0203D5CC(ScriptContext *ctx);
static BOOL sub_0203D688(ScriptContext *ctx);
static BOOL sub_0203D6E0(ScriptContext *ctx);
static BOOL sub_0203D904(ScriptContext *ctx);
static BOOL sub_0203DDC0(ScriptContext *ctx);
static BOOL sub_0203DE38(ScriptContext *ctx);
static void Script_SetMonSeenFlagBySpecies(FieldSystem *fieldSystem, u16 species);

extern u8 sScriptConditionTable[6][3];

BOOL ScrCmd_Nop(ScriptContext *ctx) // 0000
{
#pragma unused(ctx)
    return FALSE;
}

BOOL ScrCmd_Dummy(ScriptContext *ctx) // 0001
{
#pragma unused(ctx)
    return FALSE;
}

BOOL ScrCmd_End(ScriptContext *ctx) // 0002
{
    StopScript(ctx);
    return FALSE;
}

BOOL ScrCmd_Wait(ScriptContext *ctx) // 0003
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 num = ScriptReadHalfword(ctx);
    u16 wk = ScriptReadHalfword(ctx);
    u16 *VarPointer = GetVarPointer(fieldSystem, wk);
    *VarPointer = num;
    ctx->data[0] = wk;
    SetupNativeScript(ctx, RunPauseTimer);
    return TRUE;
}

static BOOL RunPauseTimer(ScriptContext *ctx) {
    u16 *VarPointer = GetVarPointer(ctx->fieldSystem, (u16)ctx->data[0]);
    *VarPointer = (u16)(*VarPointer - 1);
    return !(*VarPointer);
}

BOOL ScrCmd_DebugWatch(ScriptContext *ctx) // 01F9
{
    ScriptGetVar(ctx);
    return FALSE;
}

BOOL ScrCmd_LoadByte(ScriptContext *ctx) // 0004
{
    u8 index = ScriptReadByte(ctx);
    ctx->data[index] = ScriptReadByte(ctx);
    return FALSE;
}

BOOL ScrCmd_LoadWord(ScriptContext *ctx) // 0005
{
    u8 index = ScriptReadByte(ctx);
    ctx->data[index] = ScriptReadWord(ctx);
    return FALSE;
}

BOOL ScrCmd_LoadByteFromAddr(ScriptContext *ctx) // 0006
{
    u8 index = ScriptReadByte(ctx);
    ctx->data[index] = *ScriptReadAddr(ctx);
    return FALSE;
}

BOOL ScrCmd_WriteByteToAddr(ScriptContext *ctx) // 0007
{
    u8 *ptr = ScriptReadAddr(ctx);
    *ptr = ScriptReadByte(ctx);
    return FALSE;
}

BOOL ScrCmd_SetPtrByte(ScriptContext *ctx) // 0008
{
    u8 *ptr = ScriptReadAddr(ctx);
    *ptr = (u8)ctx->data[ScriptReadByte(ctx)];
    return FALSE;
}

BOOL ScrCmd_CopyLocal(ScriptContext *ctx) // 0009
{
    u8 index_store = ScriptReadByte(ctx);
    u8 index_load = ScriptReadByte(ctx);
    ctx->data[index_store] = ctx->data[index_load];
    return FALSE;
}

BOOL ScrCmd_CopyByte(ScriptContext *ctx) // 000A
{
    u8 *target = ScriptReadAddr(ctx);
    u8 *source = ScriptReadAddr(ctx);
    *target = *source;
    return FALSE;
}

static u32 Compare(u16 a, u16 b) {
    if (a < b) {
        return 0;
    } else if (a == b) {
        return 1;
    } else {
        return 2;
    }
}

BOOL ScrCmd_CompareLocalToLocal(ScriptContext *ctx) // 000B
{
    u8 a = (u8)ctx->data[ScriptReadByte(ctx)];
    u8 b = (u8)ctx->data[ScriptReadByte(ctx)];
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareLocalToValue(ScriptContext *ctx) // 000C
{
    u8 a = (u8)ctx->data[ScriptReadByte(ctx)];
    u8 b = ScriptReadByte(ctx);
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareLocalToAddr(ScriptContext *ctx) // 000D
{
    u8 a = (u8)ctx->data[ScriptReadByte(ctx)];
    u8 b = *ScriptReadAddr(ctx);
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareAddrToLocal(ScriptContext *ctx) // 000E
{
    u8 a = *ScriptReadAddr(ctx);
    u8 b = (u8)ctx->data[ScriptReadByte(ctx)];
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareAddrToValue(ScriptContext *ctx) // 000F
{
    u8 a = *ScriptReadAddr(ctx);
    u8 b = (u8)ScriptReadByte(ctx);
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareAddrToAddr(ScriptContext *ctx) // 0010
{
    u8 a = *ScriptReadAddr(ctx);
    u8 b = *ScriptReadAddr(ctx);
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareVarToValue(ScriptContext *ctx) // 0011
{
    u16 a = *ScriptGetVarPointer(ctx);
    u16 b = ScriptReadHalfword(ctx);
    ctx->comparisonResult = (u8)Compare(a, b);
    return FALSE;
}

BOOL ScrCmd_CompareVarToVar(ScriptContext *ctx) // 0012
{
    u16 *a = ScriptGetVarPointer(ctx);
    u16 *b = ScriptGetVarPointer(ctx);
    ctx->comparisonResult = (u8)Compare(*a, *b);
    return FALSE;
}

BOOL ScrCmd_RunScript(ScriptContext *ctx) // 0013
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 *activeScriptContextsNumber = (u8 *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_ACTIVE_SCRIPTCONTEXT_COUNT);
    ScriptContext **scriptContext1 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SCRIPT_CONTEXT_1);
    u16 id = ScriptReadHalfword(ctx);

    *scriptContext1 = CreateScriptContext(fieldSystem, id);
    (*activeScriptContextsNumber)++;
    return TRUE;
}

BOOL ScrCmd_RunScriptWait(ScriptContext *ctx) // 0014
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 *unk1 = (u8 *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_UNKNOWN_05);
    u8 *activeScriptContextsNumber = (u8 *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_ACTIVE_SCRIPTCONTEXT_COUNT);
    ScriptContext **scriptContext1 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SCRIPT_CONTEXT_1);

    u16 id = ScriptReadHalfword(ctx);
    *unk1 = 1;
    *scriptContext1 = CreateScriptContext(fieldSystem, id);
    (*activeScriptContextsNumber)++;

    SetupNativeScript(ctx, sub_02039CC8);
    return TRUE;
}

static BOOL sub_02039CC8(ScriptContext *ctx) {
    u8 *unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_UNKNOWN_05);

    if (*unk == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_RestartCurrentScript(ScriptContext *ctx) // 0015
{
    u8 *unk = (u8 *)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_UNKNOWN_05);

    *unk = 0;
    return FALSE;
}

BOOL ScrCmd_GoTo(ScriptContext *ctx) // 0016
{
    s32 offset = (s32)ScriptReadWord(ctx);
    ScriptJump(ctx, ctx->scriptPtr + offset);
    return FALSE;
}

BOOL ScrCmd_ObjectGoTo(ScriptContext *ctx) // 0017
{
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u8 id = ScriptReadByte(ctx);
    s32 offset = (s32)ScriptReadWord(ctx);
    if (MapObject_GetID(*lastInteracted) == id) {
        ScriptJump(ctx, ctx->scriptPtr + offset);
    }
    return FALSE;
}

BOOL ScrCmd_BgGoTo(ScriptContext *ctx) // 0018
{
    u32 bgId = sub_02046534(ctx->taskManager);
    u8 id = ScriptReadByte(ctx);
    s32 offset = (s32)ScriptReadWord(ctx);

    if (bgId == id) {
        ScriptJump(ctx, ctx->scriptPtr + offset);
    }
    return FALSE;
}

BOOL ScrCmd_DirectionGoTo(ScriptContext *ctx) // 0019
{
    u32 *playerDirection = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_FACING_DIRECTION);
    u8 dir = ScriptReadByte(ctx);
    s32 offset = (s32)ScriptReadWord(ctx);

    if (*playerDirection == dir) {
        ScriptJump(ctx, ctx->scriptPtr + offset);
    }
    return FALSE;
}

BOOL ScrCmd_Call(ScriptContext *ctx) // 001A
{
    s32 offset = (s32)ScriptReadWord(ctx);
    ScriptCall(ctx, ctx->scriptPtr + offset);
    return FALSE;
}

BOOL ScrCmd_Return(ScriptContext *ctx) // 001B
{
    ScriptReturn(ctx);
    return FALSE;
}

BOOL ScrCmd_GoToIf(ScriptContext *ctx) // 001C
{
    u8 compareType = ScriptReadByte(ctx);
    s32 offset = (s32)ScriptReadWord(ctx);

    if (sScriptConditionTable[compareType][ctx->comparisonResult] == TRUE) {
        ScriptJump(ctx, ctx->scriptPtr + offset);
    }
    return FALSE;
}

BOOL ScrCmd_CallIf(ScriptContext *ctx) // 001D
{
    u8 compareType = ScriptReadByte(ctx);
    s32 offset = (s32)ScriptReadWord(ctx);

    if (sScriptConditionTable[compareType][ctx->comparisonResult] == TRUE) {
        ScriptCall(ctx, ctx->scriptPtr + offset);
    }
    return FALSE;
}

BOOL ScrCmd_SetFlag(ScriptContext *ctx) // 001E
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptReadHalfword(ctx);
    FieldSystem_FlagSet(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_ClearFlag(ScriptContext *ctx) // 001F
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptReadHalfword(ctx);
    FlagClear(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_CheckFlag(ScriptContext *ctx) // 0020
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptReadHalfword(ctx);
    ctx->comparisonResult = FieldSystem_FlagCheck(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_CheckFlagVar(ScriptContext *ctx) // 0021
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *wk1 = ScriptGetVarPointer(ctx);
    u16 *wk2 = ScriptGetVarPointer(ctx);
    *wk2 = FieldSystem_FlagCheck(fieldSystem, *wk1);
    return FALSE;
}

BOOL ScrCmd_SetFlagVar(ScriptContext *ctx) // 0022
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *wk = ScriptGetVarPointer(ctx);
    FieldSystem_FlagSet(fieldSystem, *wk);
    return FALSE;
}

BOOL ScrCmd_SetTrainerFlag(ScriptContext *ctx) // 0023
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptGetVar(ctx);
    TrainerFieldSystem_FlagSet(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_ClearTrainerFlag(ScriptContext *ctx) // 0024
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptGetVar(ctx);
    TrainerFlagClear(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_CheckTrainerFlag(ScriptContext *ctx) // 0025
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 flag = ScriptGetVar(ctx);
    ctx->comparisonResult = TrainerFieldSystem_FlagCheck(fieldSystem, flag);
    return FALSE;
}

BOOL ScrCmd_AddVar(ScriptContext *ctx) // 0026
{
    u16 *wk1 = ScriptGetVarPointer(ctx);
    u16 wk2 = ScriptGetVar(ctx);
    *wk1 = (u16)(*wk1 + wk2);
    return FALSE;
}

BOOL ScrCmd_SubVar(ScriptContext *ctx) // 0027
{
    u16 *wk1 = ScriptGetVarPointer(ctx);
    u16 wk2 = ScriptGetVar(ctx);
    *wk1 = (u16)(*wk1 - wk2);
    return FALSE;
}

BOOL ScrCmd_SetVar(ScriptContext *ctx) // 0028
{
    u16 *wk = ScriptGetVarPointer(ctx);
    *wk = ScriptReadHalfword(ctx);
    return FALSE;
}

BOOL ScrCmd_CopyVar(ScriptContext *ctx) // 0029
{
    u16 *wk1 = ScriptGetVarPointer(ctx);
    u16 *wk2 = ScriptGetVarPointer(ctx);
    *wk1 = *wk2;
    return FALSE;
}

BOOL ScrCmd_SetOrCopyVar(ScriptContext *ctx) // 002A - todo: better name
{
    u16 *wk1 = ScriptGetVarPointer(ctx);
    u16 wk2 = ScriptGetVar(ctx);
    *wk1 = wk2;
    return FALSE;
}

BOOL ScrCmd_Message(ScriptContext *ctx) // 002B - todo: MessageAll?
{
    u8 id = ScriptReadByte(ctx);
    ov05_ShowMessageInField(ctx, ctx->msgData, id);
    return FALSE;
}

BOOL ScrCmd_MessageFrom(ScriptContext *ctx) // 01FA - todo: MessageAllFromNarc?
{
    u16 arc = ScriptGetVar(ctx);
    u16 msg = ScriptGetVar(ctx);
    MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, arc, HEAP_ID_32);
    ov05_ShowMessageInField(ctx, msgData, msg);
    DestroyMsgData(msgData);
    return FALSE;
}

BOOL ScrCmd_MessageFrom2(ScriptContext *ctx) // 01FB - todo: MessageFromNarc?
{
    u16 arc = ScriptGetVar(ctx);
    u16 msg = ScriptGetVar(ctx);
    MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, arc, HEAP_ID_32);
    ScriptMessage_Show(ctx, msgData, msg, 1, NULL);
    DestroyMsgData(msgData);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk01FC(ScriptContext *ctx) // 01FC
{
    u16 typ = ScriptReadHalfword(ctx);
    u16 id = ScriptReadHalfword(ctx);
    u16 word1 = ScriptReadHalfword(ctx);
    s16 word2 = (s16)ScriptReadHalfword(ctx);

    ScriptMessage_ShowSentence(ctx, typ, id, word1, word2, 0xff);
    return FALSE;
}

BOOL ScrCmd_Unk01FD(ScriptContext *ctx) // 01FD
{
    u16 typ = ScriptReadHalfword(ctx);
    u16 id = ScriptReadHalfword(ctx);
    u16 word1 = ScriptReadHalfword(ctx);
    s16 word2 = (s16)ScriptReadHalfword(ctx);

    ScriptMessage_ShowSentence(ctx, typ, id, word1, word2, 1);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk01FE(ScriptContext *ctx) // 01FE
{
    u8 id = ScriptReadByte(ctx);

    if (ctx->fieldSystem->battleTower == NULL) {
        return FALSE;
    }

    u16 *unkArr = ctx->fieldSystem->battleTower->unk90[id].unk0;
    if (unkArr[0] == 0xFFFF) {
        MsgData *msgdata = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, NARC_msg_narc_0555_bin, HEAP_ID_32);
        ScriptMessage_Show(ctx, msgdata, unkArr[1], 1, NULL);
        DestroyMsgData(msgdata);
    } else {
        ScriptMessage_ShowSentence(ctx, unkArr[0], unkArr[1], unkArr[2], (s16)unkArr[3], 1);
    }
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk01FF(ScriptContext *ctx) // 01FF
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 msg = ScriptReadByte(ctx);
    u16 poke = ScriptGetVar(ctx);
    u16 sex = ScriptReadHalfword(ctx);
    u8 flag = ScriptReadByte(ctx);
    u8 unk = 0;

    MessageFormat *messageFormat = ov06_02244210(fieldSystem->saveData, poke, sex, flag, &unk);
    ScriptMessage_ShowTemplate(ctx, messageFormat, (u8)(msg + unk), 1);
    MessageFormat_Delete(messageFormat);

    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_MessageUnown(ScriptContext *ctx) // 026D
{
    UnkStruct_0203A288 unkStruct;
    u16 msg = ScriptReadHalfword(ctx);

    ScriptMessageOptions_Init(&unkStruct, ctx);
    unkStruct.unk2 = 3;

    ScriptMessage_Show(ctx, ctx->msgData, msg, 0, &unkStruct);
    SetupNativeScript(ctx, sub_0203A2F0);

    return TRUE;
}

BOOL ScrCmd_Unk002C(ScriptContext *ctx) // 002C - todo: Message?
{
    u8 msg = ScriptReadByte(ctx);
    ScriptMessage_Show(ctx, ctx->msgData, msg, 1, NULL);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

static BOOL sub_0203A2F0(ScriptContext *ctx) {
    u8 *textPrinterNumber = (u8 *)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);
    return FieldMessage_FinishedPrinting(*textPrinterNumber);
}

BOOL ScrCmd_Unk002D(ScriptContext *ctx) // 002D - todo: MessageFromVar? MessageFlex?
{
    u16 msg = ScriptGetVar(ctx);
    ScriptMessage_Show(ctx, ctx->msgData, (u8)msg, 1, NULL);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk02C0(ScriptContext *ctx) // 02C0
{
    UnkStruct_0203A288 unkStruct;
    u16 msg = ScriptGetVar(ctx);

    ScriptMessageOptions_Init(&unkStruct, ctx);
    unkStruct.unk1 = 1;

    ScriptMessage_Show(ctx, ctx->msgData, (u8)msg, 1, &unkStruct);
    SetupNativeScript(ctx, sub_0203A2F0);

    return TRUE;
}

BOOL ScrCmd_Unk002E(ScriptContext *ctx) // 002E - todo: MessageWait? MessageNoSkip?
{
    u16 msg = ScriptGetVar(ctx);
    ScriptMessage_Show(ctx, ctx->msgData, (u8)msg, 0, NULL);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk020C(ScriptContext *ctx) // 020C
{
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u8 msg = (u8)MapObject_GetType(*lastInteracted);
    ScriptMessage_Show(ctx, ctx->msgData, msg, 1, NULL);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk002F(ScriptContext *ctx) // 002F
{
    u8 msg = ScriptReadByte(ctx);

    if (!CommSys_IsInitialized()) {
        ScriptMessage_Show(ctx, ctx->msgData, msg, 1, NULL);
    } else {
        UnkStruct_0203A288 unkStruct;
        ScriptMessageOptions_Init(&unkStruct, ctx);
        unkStruct.unk0 = 1;
        unkStruct.unk1 = 1;
        ScriptMessage_Show(ctx, ctx->msgData, msg, 0, &unkStruct);
    }

    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_WaitButtonAB(ScriptContext *ctx) // 0030
{
    SetupNativeScript(ctx, sub_0203A46C);
    return TRUE;
}

static BOOL sub_0203A46C(ScriptContext *ctx) {
#pragma unused(ctx)
    if (gSystem.newKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_WaitButtonABTime(ScriptContext *ctx) // 0190
{
    ctx->data[0] = ScriptGetVar(ctx);
    SetupNativeScript(ctx, sub_0203A4AC);
    return TRUE;
}

static BOOL sub_0203A4AC(ScriptContext *ctx) {
    if (gSystem.newKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        return TRUE;
    }
    ctx->data[0] = ctx->data[0] - 1;

    if (ctx->data[0] == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_WaitButton(ScriptContext *ctx) // 0031
{
    SetupNativeScript(ctx, sub_0203A4E0);
    return TRUE;
}

static BOOL sub_0203A4E0(ScriptContext *ctx) {
    if (gSystem.newKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        return TRUE;
    } else if (gSystem.newKeys & PAD_KEY_UP) {
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, 0);
    } else if (gSystem.newKeys & PAD_KEY_DOWN) {
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, 1);
    } else if (gSystem.newKeys & PAD_KEY_LEFT) {
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, 2);
    } else if (gSystem.newKeys & PAD_KEY_RIGHT) {
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, 3);
    } else if (gSystem.newKeys & PAD_BUTTON_X) {
        FieldSystem_ShowStartMenu(ctx->fieldSystem);
    } else {
        return FALSE;
    }
    return TRUE;
}

BOOL ScrCmd_WaitButtonABPad(ScriptContext *ctx) // 0032
{
    SetupNativeScript(ctx, sub_0203A570);
    return TRUE;
}

static BOOL sub_0203A570(ScriptContext *ctx) {
#pragma unused(ctx)
    if (gSystem.newKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        return TRUE;
    } else if (gSystem.newKeys & (PAD_KEY_RIGHT | PAD_KEY_LEFT | PAD_KEY_UP | PAD_KEY_DOWN)) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_Unk0033(ScriptContext *ctx) // 0033 - todo: OpenMessageBox?
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 *unk = (u8 *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_UNKNOWN_06);
    FieldMessage_AddWindow(fieldSystem->bgConfig, (Window *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW), 3);
    FieldMessage_DrawWindow((Window *)FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW), Save_PlayerData_GetOptionsAddr(ctx->fieldSystem->saveData));
    *unk = 1;
    return FALSE;
}

BOOL ScrCmd_CloseMessageBox(ScriptContext *ctx) // 0034
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    Window *window = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW);
    u8 *unk2 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_UNKNOWN_06);
    ClearFrameAndWindow2(window, FALSE);
    RemoveWindow(window);
    *unk2 = 0;
    return FALSE;
}

BOOL ScrCmd_Unk0035(ScriptContext *ctx) // 0035 - todo: FreezeMessageBox?
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    Window *window = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW);
    u8 *unk2 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_UNKNOWN_06);
    RemoveWindow(window);
    *unk2 = 0;
    return FALSE;
}

BOOL ScrCmd_ScrollBg(ScriptContext *ctx) // 003C
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *xval = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8008);
    u16 *xcnt = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8004);
    u16 *xdir = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8009);
    u16 *yval = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_800A);
    u16 *ycnt = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8005);
    u16 *ydir = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_800B);

    *xval = ScriptReadByte(ctx);
    *xcnt = ScriptReadByte(ctx);
    *xdir = ScriptReadByte(ctx);
    *yval = ScriptReadByte(ctx);
    *ycnt = ScriptReadByte(ctx);
    *ydir = ScriptReadByte(ctx);

    SetupNativeScript(ctx, sub_0203A6C8);
    return TRUE;
}

static BOOL sub_0203A6C8(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *xval = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8008);
    u16 *xdir = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8009);
    u16 *yval = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_800A);
    u16 *ydir = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_800B);
    u16 *xcnt = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8004);
    u16 *ycnt = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SPECIAL_VAR_8005);

    if (*xcnt == 0 && *ycnt == 0) {
        return TRUE;
    }

    if (*xval != 0) {
        if (*xdir == 0) {
            BgSetPosTextAndCommit(fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, BG_POS_OP_ADD_X, *xval);
        } else {
            BgSetPosTextAndCommit(fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, BG_POS_OP_SUB_X, *xval);
        }
    }

    if (*yval != 0) {
        if (*ydir == 0) {
            BgSetPosTextAndCommit(fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, BG_POS_OP_ADD_Y, *yval);
        } else {
            BgSetPosTextAndCommit(fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, BG_POS_OP_SUB_Y, *yval);
        }
    }

    if (*xcnt != 0) {
        *xcnt = (u16)(*xcnt - 1);
    }

    if (*ycnt != 0) {
        *ycnt = (u16)(*ycnt - 1);
    }

    return FALSE;
}

BOOL ScrCmd_CreateMessageBox(ScriptContext *ctx) // 003C
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    String **stringBuffer1 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_STRING_BUFFER_1);
    String **stringBuffer0 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_STRING_BUFFER_0);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 typ, msg;
    u16 wk, map;

    msg = ScriptReadByte(ctx);
    typ = ScriptReadByte(ctx);
    map = ScriptReadHalfword(ctx);
    wk = ScriptReadHalfword(ctx);

    if (map == 0) {
        LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);
        map = (u16)MapObject_GetParam(*lastInteracted, 0);
    }

    Signpost_SetTypeAndNARCMemberIdx(fieldSystem->signpost, typ, map);
    Signpost_SetCommand(fieldSystem->signpost, 1);
    Signpost_DoCurrentCommand(fieldSystem);
    ReadMsgDataIntoString(ctx->msgData, msg, *stringBuffer1);
    StringExpandPlaceholders(*messageFormat, *stringBuffer0, *stringBuffer1);
    AddTextPrinterParameterized(Signpost_GetWindow(fieldSystem->signpost), 1, *stringBuffer0, 0, 0, 0, NULL);

    return TRUE;
}

BOOL ScrCmd_Unk0037(ScriptContext *ctx) // 0037 - todo: SetTextBoard? ColourMessageBox?
{
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 typ = ScriptReadByte(ctx);
    u16 map = ScriptReadHalfword(ctx);

    Signpost_SetTypeAndNARCMemberIdx(fieldSystem->signpost, typ, map);
    Signpost_SetCommand(fieldSystem->signpost, 1);

    return TRUE;
}

BOOL ScrCmd_Unk0038(ScriptContext *ctx) { // 0038 - todo: ShowMessageBox?
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 req = ScriptReadByte(ctx);
    Signpost_SetCommand(fieldSystem->signpost, req);
    return TRUE;
}

BOOL ScrCmd_Unk0039(ScriptContext *ctx) { // 0039 - todo: MessageBoxWait? WaitMessageBox?
    if (Signpost_IsDone(ctx->fieldSystem->signpost) == TRUE) {
        return FALSE;
    }

    SetupNativeScript(ctx, sub_0203A8A0);
    return TRUE;
}

static BOOL sub_0203A8A0(ScriptContext *ctx) {
    if (Signpost_IsDone(ctx->fieldSystem->signpost) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

BOOL ScrCmd_Unk003A(ScriptContext *ctx) { // 003A - todo: CreateMessageBoxText?
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 *printerNumber = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);
    String **stringBuffer1 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_STRING_BUFFER_1);
    String **stringBuffer0 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_STRING_BUFFER_0);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);

    u8 msg = ScriptReadByte(ctx);
    u16 wk = ScriptReadHalfword(ctx);

    ReadMsgDataIntoString(ctx->msgData, msg, *stringBuffer1);
    StringExpandPlaceholders(*messageFormat, *stringBuffer0, *stringBuffer1);

    *printerNumber = (u8)FieldMessage_Print(Signpost_GetWindow(fieldSystem->signpost), *stringBuffer0, Save_PlayerData_GetOptionsAddr(ctx->fieldSystem->saveData), 1);
    ctx->data[0] = wk;
    SetupNativeScript(ctx, sub_0203A94C);
    return TRUE;
}

static BOOL sub_0203A94C(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 *printerNumber = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);
    u16 *varPtr = GetVarPointer(fieldSystem, (u16)ctx->data[0]);
    Signpost_GetType(fieldSystem->signpost);

    u32 tmp = 0xFFFF;
    if (FieldMessage_FinishedPrinting(*printerNumber) == TRUE) {
        *varPtr = 2;
        return TRUE;
    }

    if (gSystem.newKeys & PAD_KEY_UP) {
        tmp = 0;
    } else if (gSystem.newKeys & PAD_KEY_DOWN) {
        tmp = 1;
    } else if (gSystem.newKeys & PAD_KEY_LEFT) {
        tmp = 2;
    } else if (gSystem.newKeys & PAD_KEY_RIGHT) {
        tmp = 3;
    }

    if (tmp != 0xFFFF) {
        sub_0201BD7C(*printerNumber);
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, tmp);
        *varPtr = 0;
        return TRUE;
    } else {
        if (gSystem.newKeys & PAD_BUTTON_X) {
            sub_0201BD7C(*printerNumber);
            *varPtr = 1;
            return TRUE;
        }
        return FALSE;
    }
}

BOOL ScrCmd_Unk003B(ScriptContext *ctx) { // 003B - todo: CloseMessageBox?
    ctx->data[0] = ScriptReadHalfword(ctx);

    SetupNativeScript(ctx, sub_0203AA0C);
    return TRUE;
}

static BOOL sub_0203AA0C(ScriptContext *ctx) {
    u16 *unk = GetVarPointer(ctx->fieldSystem, (u16)ctx->data[0]);

    u32 tmp = 0xFFFF;
    if (gSystem.newKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) {
        *unk = 0;
        return TRUE;
    } else if (gSystem.newKeys & PAD_KEY_UP) {
        tmp = 0;
    } else if (gSystem.newKeys & PAD_KEY_DOWN) {
        tmp = 1;
    } else if (gSystem.newKeys & PAD_KEY_LEFT) {
        tmp = 2;
    } else if (gSystem.newKeys & PAD_KEY_RIGHT) {
        tmp = 3;
    }

    if (tmp != 0xFFFF) {
        PlayerAvatar_SetFacingDirection(ctx->fieldSystem->playerAvatar, tmp);
        *unk = 0;
        return TRUE;
    } else {
        if (gSystem.newKeys & PAD_BUTTON_X) {
            *unk = 1;
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

BOOL ScrCmd_Menu(ScriptContext *ctx) { // 003C
    FieldSystem_ShowStartMenu(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_YesNoMenu(ScriptContext *ctx) { // 003E
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u32 *unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LIST_MENU_2D);
    u16 wk = ScriptReadHalfword(ctx);
    LoadUserFrameGfx1(fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, 985, 11, 0, HEAP_ID_4);
    *unk = Std_CreateYesNoMenu(fieldSystem->bgConfig, &UNK_020F34E0, 985, 11, 4);
    ctx->data[0] = wk;
    SetupNativeScript(ctx, sub_0203AB00);
    return TRUE;
}

static BOOL sub_0203AB00(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u32 *unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LIST_MENU_2D);
    u16 *ptr = GetVarPointer(fieldSystem, (u16)ctx->data[0]);
    u32 unk2 = sub_020021AC(*unk, 4);

    if (unk2 == -1) {
        return FALSE;
    }

    if (unk2 == 0) {
        *ptr = 0;
    } else {
        *ptr = 1;
    }
    return TRUE;
}

BOOL ScrCmd_ShowWaitingIcon(ScriptContext *ctx) { // 018D
    Window *window = (Window *)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WINDOW);
    WaitingIcon **waitingIcon = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WAITING_ICON);
    *waitingIcon = WaitingIcon_New(window, 994);
    return FALSE;
}

BOOL ScrCmd_HideWaitingIcon(ScriptContext *ctx) { // 018E
    WaitingIcon **waitingIcon = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WAITING_ICON);
    sub_0200DBFC(*waitingIcon);
    return FALSE;
}

BOOL ScrCmd_Unk0040(ScriptContext *ctx) { // 0040
    FieldSystem *fieldSystem = ctx->fieldSystem;
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 unk3 = ScriptReadByte(ctx);
    u8 unk4 = ScriptReadByte(ctx);
    u8 unk5 = ScriptReadByte(ctx);
    u8 unk6 = ScriptReadByte(ctx);
    u16 unk7 = ScriptReadHalfword(ctx);
    u16 *ptr = GetVarPointer(fieldSystem, unk7);
    Window *window = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WINDOW);
    *unk = FieldMenuManager_New(fieldSystem, unk3, unk4, unk5, unk6, ptr, *messageFormat, window, NULL);
    ctx->data[0] = unk7;
    return TRUE;
}

BOOL ScrCmd_Unk0041(ScriptContext *ctx) { // 0041
    FieldSystem *fieldSystem = ctx->fieldSystem;
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 unk3 = ScriptReadByte(ctx);
    u8 unk4 = ScriptReadByte(ctx);
    u8 unk5 = ScriptReadByte(ctx);
    u8 unk6 = ScriptReadByte(ctx);
    u16 unk7 = ScriptReadHalfword(ctx);
    u16 *ptr = GetVarPointer(fieldSystem, unk7);
    Window *window = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WINDOW);
    *unk = FieldMenuManager_New(fieldSystem, unk3, unk4, unk5, unk6, ptr, *messageFormat, window, ctx->msgData);
    ctx->data[0] = unk7;
    return TRUE;
}

BOOL ScrCmd_Unk0042(ScriptContext *ctx) { // 0042
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    u8 unk2 = ScriptReadByte(ctx);
    u8 unk3 = ScriptReadByte(ctx);
    FieldMenuManager_AddMenuEntry(*unk, unk2, unk3);
    return FALSE;
}

BOOL ScrCmd_Unk029D(ScriptContext *ctx) { // 029D
    FieldSystem *fieldSystem = ctx->fieldSystem;
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptGetVar(ctx);
    FieldMenuManager_AddMenuEntry(*unk, unk2, unk3);
    return FALSE;
}

BOOL ScrCmd_Unk0043(ScriptContext *ctx) { // 0043
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_ShowSingleColumnMenu(*unk);
    SetupNativeScript(ctx, sub_0203AD2C);
    return TRUE;
}

static BOOL sub_0203AD2C(ScriptContext *ctx) {
    u16 *varPtr = GetVarPointer(ctx->fieldSystem, (u16)ctx->data[0]);
    if (*varPtr == 0xEEEE) {
        return FALSE;
    } else {
        return TRUE;
    }
}

BOOL ScrCmd_Unk02B9(ScriptContext *ctx) { // 02B9
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_ShowSingleColumnMenu(*unk);
    SetupNativeScript(ctx, sub_0203AD78);
    return TRUE;
}

static BOOL sub_0203AD78(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *varPtr = GetVarPointer(fieldSystem, (u16)ctx->data[0]);
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);

    if (*varPtr == 0xEEEE) {
        if (UnionRoom_HasChatEnded(fieldSystem->unionRoomMan)) {
            *varPtr = 8;
            ov05_021E1ECC(*unk);
            return TRUE;
        } else {
            return FALSE;
        }
    } else {
        return TRUE;
    }
}

BOOL ScrCmd_Unk0044(ScriptContext *ctx) { // 0044
    FieldSystem *fieldSystem = ctx->fieldSystem;
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 unk3 = ScriptReadByte(ctx);
    u8 unk4 = ScriptReadByte(ctx);
    u8 unk5 = ScriptReadByte(ctx);
    u8 unk6 = ScriptReadByte(ctx);

    u16 halfWord = ScriptReadHalfword(ctx);
    u16 *varPtr = GetVarPointer(fieldSystem, halfWord);
    Window *window = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WINDOW);
    *unk = FieldMenuManager_New2(fieldSystem, unk3, unk4, unk5, unk6, varPtr, *messageFormat, window, NULL);
    ctx->data[0] = halfWord;
    return TRUE;
}

BOOL ScrCmd_Unk0045(ScriptContext *ctx) { // 0045
    FieldSystem *fieldSystem = ctx->fieldSystem;
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MENU_WINDOW);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 unk3 = ScriptReadByte(ctx);
    u8 unk4 = ScriptReadByte(ctx);
    u8 unk5 = ScriptReadByte(ctx);
    u8 unk6 = ScriptReadByte(ctx);

    u16 halfWord = ScriptReadHalfword(ctx);
    u16 *varPtr = GetVarPointer(fieldSystem, halfWord);
    Window *window = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_WINDOW);
    *unk = FieldMenuManager_New2(fieldSystem, unk3, unk4, unk5, unk6, varPtr, *messageFormat, window, ctx->msgData);
    ctx->data[0] = halfWord;
    return TRUE;
}

BOOL ScrCmd_Unk0046(ScriptContext *ctx) { // 0046 - todo: AddListOption?
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptGetVar(ctx);
    u16 unk4 = ScriptGetVar(ctx);
    FieldMenuManager_AddListMenuEntry(*unk, (u8)unk2, (u8)unk3, (u8)unk4);
    return FALSE;
}

BOOL ScrCmd_Unk0047(ScriptContext *ctx) { // 0047 - todo: ShowList?
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_ShowListMenuWithCursorPosition(*unk);
    SetupNativeScript(ctx, sub_0203AD2C);
    return TRUE;
}

BOOL ScrCmd_Unk0048(ScriptContext *ctx) { // 0048
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_ShowMultiColumnMenu(*unk, ScriptReadByte(ctx));
    SetupNativeScript(ctx, sub_0203AD2C);
    return TRUE;
}

BOOL ScrCmd_Unk02CF(ScriptContext *ctx) { // 02CF
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_SetHorizontalAnchor(*unk, ScriptReadByte(ctx));
    return TRUE;
}

BOOL ScrCmd_Unk02D0(ScriptContext *ctx) { // 02D0
    struct FieldMenuManager **unk = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MENU_WINDOW);
    FieldMenuManager_SetVerticalAnchor(*unk, ScriptReadByte(ctx));
    return TRUE;
}

BOOL ScrCmd_Unk005E(ScriptContext *ctx) { // 005E - todo: ApplyMovement?
    u16 unk = ScriptGetVar(ctx);
    u32 unk2 = ScriptReadWord(ctx);

    LocalMapObject *event = sub_0203B120(ctx->fieldSystem, unk);
    GF_ASSERT(event);

    SysTask *unk4 = MapObject_StartAnimation(event, ctx->scriptPtr + unk2);
    u8 *movementCounter = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_ACTIVE_MOVEMENT_COUNTER);
    (*movementCounter)++;

    sub_0203B174(ctx->fieldSystem, unk4, NULL);
    return FALSE;
}

BOOL ScrCmd_Unk02A1(ScriptContext *ctx) { // 02A1
    LocalMapObject *event;                // has to be defined first to match
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);

    event = sub_0203B120(ctx->fieldSystem, unk0);

    GF_ASSERT(event);

    u16 *unk4 = Heap_Alloc(HEAP_ID_4, 0x100);
    u16 xVal = (u16)MapObject_GetXCoord(event);
    u16 zVal = (u16)MapObject_GetZCoord(event);

    u32 pos = 0;

    if (xVal < unk1) {
        unk4[0] = 15;
        pos++;
        unk4[1] = (u16)(unk1 - xVal);
    } else if (xVal > unk1) {
        unk4[0] = 14;
        pos++;
        unk4[1] = (u16)(xVal - unk1);
    }

    if (zVal < unk2) {
        unk4[pos * 2] = 12;
        unk4[pos * 2 + 1] = (u16)(unk2 - zVal);
        pos++;
    } else if (zVal > unk2) {
        unk4[pos * 2] = 13;
        unk4[pos * 2 + 1] = (u16)(zVal - unk2);
        pos++;
    }

    unk4[pos * 2] = 254;
    unk4[pos * 2 + 1] = 0;

    SysTask *unk7 = MapObject_StartAnimation(event, unk4);
    u8 *movementCounter = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_ACTIVE_MOVEMENT_COUNTER);

    (*movementCounter)++;

    sub_0203B174(ctx->fieldSystem, unk7, unk4);
    return FALSE;
}

static LocalMapObject *sub_0203B120(FieldSystem *fieldSystem, u16 eventId) {
    if (eventId == 242) {
        return MapObjectManager_GetFirstActiveObjectWithMovement(fieldSystem->mapObjMan, 48);
    } else if (eventId == 241) {
        LocalMapObject **cameraTarget = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_CAMERA_TARGET);
        return *cameraTarget;
    } else {
        return MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId);
    }
}

BOOL ScrCmd_WaitForMovement(ScriptContext *ctx) { // 005F
    SetupNativeScript(ctx, IsAllMovementFinished);
    return TRUE;
}

static BOOL IsAllMovementFinished(ScriptContext *ctx) {
    u8 *movCounter = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_ACTIVE_MOVEMENT_COUNTER);
    return *movCounter == 0;
}

static void sub_0203B174(FieldSystem *fieldSystem, SysTask *param1, void *param2) {
    UnkStruct_0203B174 *unkStruct = (UnkStruct_0203B174 *)Heap_Alloc(HEAP_ID_4, sizeof(UnkStruct_0203B174));
    if (unkStruct == NULL) {
        GF_AssertFail();
        return;
    }
    unkStruct->fieldSystem = fieldSystem;
    unkStruct->Unk04 = param1;
    unkStruct->Unk08 = param2;
    unkStruct->sysTask = SysTask_CreateOnMainQueue((SysTaskFunc)sub_0203B1A8, unkStruct, 0);
}

void sub_0203B1A8(SysTask *task, UnkStruct_0203B174 *param1) {
#pragma unused(task)
    u8 *movementCounter = (u8 *)FieldSysGetAttrAddr(param1->fieldSystem, SCRIPTENV_ACTIVE_MOVEMENT_COUNTER);

    if (MapObject_HasAnimationEnded(param1->Unk04) != TRUE) {
        return;
    }

    MapObject_FinishAnimation(param1->Unk04);
    SysTask_Destroy(param1->sysTask);

    if (param1->Unk08 != NULL) {
        Heap_Free(param1->Unk08);
    }

    Heap_Free(param1);

    if (*movementCounter == 0) {
        GF_ASSERT(FALSE);
    } else {
        (*movementCounter)--;
    }
}

BOOL ScrCmd_LockAllEvents(ScriptContext *ctx) { // 0060
    FieldSystem *fieldSystem = ctx->fieldSystem;
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);

    if (*lastInteracted == NULL) {
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
    } else {
        ScrCmd_LockAllEvents2(ctx);
    }
    return TRUE;
}

static BOOL sub_0203B218(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);
    LocalMapObject *playerAvatar = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
    if (UNK_021C5A0C[0] & 1) {
        if (LocalMapObj_CheckAnimationFinished(playerAvatar) == 1) {
            MapObject_PauseMovement(playerAvatar);
            UNK_021C5A0C[0] &= 0xfe;
        }
    }
    if (UNK_021C5A0C[0] & 4) {
        if (MapObject_CheckSingleMovement(*lastInteracted) == 0) {
            MapObject_PauseMovement(*lastInteracted);
            UNK_021C5A0C[0] &= 0xfb;
        }
    }
    if (UNK_021C5A0C[0] & 2) {
        LocalMapObject *unk1 = MapObjectManager_GetFirstActiveObjectWithMovement(fieldSystem->mapObjMan, 48);
        if (MapObject_CheckSingleMovement(unk1) == 0) {
            MapObject_PauseMovement(unk1);
            UNK_021C5A0C[0] &= 0xfd;
        }
    }
    if (UNK_021C5A0C[0] & 8) {
        LocalMapObject *modifiedevent = sub_0205E7C4(*lastInteracted);
        if (MapObject_CheckSingleMovement(modifiedevent) == 0) {
            MapObject_PauseMovement(modifiedevent);
            UNK_021C5A0C[0] &= 0xf7;
        }
    }
    if (UNK_021C5A0C[0] == 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL ScrCmd_LockAllEvents2(ScriptContext *ctx) { // 02B4
    FieldSystem *fieldSystem = ctx->fieldSystem;
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);
    LocalMapObject *playerAvatar = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
    LocalMapObject *unk1 = MapObjectManager_GetFirstActiveObjectWithMovement(fieldSystem->mapObjMan, 48);
    LocalMapObject *unk2 = sub_0205E7C4(*lastInteracted);
    MapObjectManager *mapObjectManager = fieldSystem->mapObjMan;
    UNK_021C5A0C[0] = 0;

    MapObjectManager_PauseAllMovement(mapObjectManager);
    if (LocalMapObj_CheckAnimationFinished(playerAvatar) == 0) {
        UNK_021C5A0C[0] |= 1;
        MapObject_UnpauseMovement(playerAvatar);
    }
    if (MapObject_CheckSingleMovement(*lastInteracted) != 0) {
        UNK_021C5A0C[0] |= 4;
        MapObject_UnpauseMovement(*lastInteracted);
    }
    if (unk1 != NULL) {
        SaveVarsFlags *state = Save_VarsFlags_Get(fieldSystem->saveData);
        if (Save_VarsFlags_CheckHaveFollower(state) == TRUE) {
            if (MapObject_CheckSingleMovement(unk1) != 0) {
                UNK_021C5A0C[0] |= 2;
                MapObject_UnpauseMovement(unk1);
            }
        }
    }
    if (unk2 != NULL) {
        if (MapObject_CheckSingleMovement(unk2) != 0) {
            UNK_021C5A0C[0] |= 8;
            MapObject_UnpauseMovement(unk2);
        }
    }
    SetupNativeScript(ctx, sub_0203B218);
    return TRUE;
}

BOOL ScrCmd_ReleaseAllEvents(ScriptContext *ctx) { // 0061
    MapObjectManager_UnpauseAllMovement(ctx->fieldSystem->mapObjMan);
    return TRUE;
}

BOOL ScrCmd_LockEvent(ScriptContext *ctx) { // 0062
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptReadHalfword(ctx);
    MapObject_PauseMovement(MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId));
    return FALSE;
}

BOOL ScrCmd_ReleaseEvent(ScriptContext *ctx) { // 0063
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptReadHalfword(ctx);
    MapObject_UnpauseMovement(MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId));
    return FALSE;
}

BOOL ScrCmd_AddEvent(ScriptContext *ctx) { // 0064
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptGetVar(ctx);
    u32 eventCount = sub_02034B64(fieldSystem);
    const ObjectEvent *objectEvents = MapHeaderData_GetObjectEvents(fieldSystem);
    LocalMapObject *object = MapObject_CreateFromObjectEventWithId(fieldSystem->mapObjMan, eventId, eventCount, fieldSystem->location->mapId, objectEvents);

    GF_ASSERT(object);
    return FALSE;
}

BOOL ScrCmd_RemoveEvent(ScriptContext *ctx) { // 0065
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptGetVar(ctx);
    MapObject_Delete(MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId));
    return FALSE;
}

BOOL ScrCmd_LockCamera(ScriptContext *ctx) { // 0066
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    LocalMapObject **targetPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_CAMERA_TARGET);
    *targetPtr = MapObject_Create(ctx->fieldSystem->mapObjMan, x, y, 0, 0x2000, 0, ctx->fieldSystem->location->mapId);
    MapObject_RecalculateObjectHeight(*targetPtr);
    MapObject_SetVisible(*targetPtr, TRUE);
    MapObject_ClearFlag18(*targetPtr, FALSE);
    VecFx32 *position = MapObject_GetPositionVector(*targetPtr);
    LandDataManager_TrackTarget(position, ctx->fieldSystem->landDataMan);
    Camera_SetFixedTarget(position, ctx->fieldSystem->camera);
    return FALSE;
}

BOOL ScrCmd_ReleaseCamera(ScriptContext *ctx) { // 0067
    LocalMapObject **targetPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_CAMERA_TARGET);
    MapObject_Remove(*targetPtr);
    VecFx32 *position = MapObject_GetPositionVector(MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, 0xff));
    LandDataManager_TrackTarget(position, ctx->fieldSystem->landDataMan);
    Camera_SetFixedTarget(position, ctx->fieldSystem->camera);
    return FALSE;
}

BOOL ScrCmd_FacePlayer(ScriptContext *ctx) { // 0068
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u32 unk0 = Direction_GetOpposite(PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar));
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);

    if (*lastInteracted == NULL) {
        return FALSE;
    }

    ov05_021F1EC0(*lastInteracted, unk0);
    return FALSE;
}

BOOL ScrCmd_GetPlayerPosition(ScriptContext *ctx) { // 0069
    FieldSystem *fieldSystem = ctx->fieldSystem;

    u16 *x = ScriptGetVarPointer(ctx);
    u16 *z = ScriptGetVarPointer(ctx);

    *x = PlayerAvatar_GetXCoord(fieldSystem->playerAvatar);
    *z = PlayerAvatar_GetZCoord(fieldSystem->playerAvatar);

    return FALSE;
}

BOOL ScrCmd_GetEventPosition(ScriptContext *ctx) { // 006A
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptGetVar(ctx);
    LocalMapObject *event = MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId);

    u16 *x = ScriptGetVarPointer(ctx);
    u16 *z = ScriptGetVarPointer(ctx);

    *x = (u16)MapObject_GetXCoord(event);
    *z = (u16)MapObject_GetZCoord(event);
    return FALSE;
}

BOOL ScrCmd_GetPlayerDirection(ScriptContext *ctx) { // 01BD
    u16 *directionVar = ScriptGetVarPointer(ctx);

    *directionVar = (u16)PlayerAvatar_GetFacingDirection(ctx->fieldSystem->playerAvatar);
    return FALSE;
}

BOOL ScrCmd_Unk006B(ScriptContext *ctx) { // 006B - todo: CheckPersonPosition?
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    u16 z = ScriptGetVar(ctx);

    VecFx32 vector;
    vector.x = FX32_CONST(x);
    vector.y = FX32_CONST(y);
    vector.z = FX32_CONST(z);

    MapObject_SetSpritePosOffset(PlayerAvatar_GetMapObject(ctx->fieldSystem->playerAvatar), &vector);
    Camera_OffsetLookAtPosAndTarget(&vector, ctx->fieldSystem->camera);
    return FALSE;
}

BOOL ScrCmd_KeepEvent(ScriptContext *ctx) { // 006C
    u16 eventId = ScriptGetVar(ctx);
    LocalMapObject *event = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    MapObject_SetKeep(event, (BOOL)ScriptReadByte(ctx));
    return FALSE;
}

BOOL ScrCmd_SetEventMovement(ScriptContext *ctx) { // 006D
    u16 eventId = ScriptGetVar(ctx);
    LocalMapObject *event = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    u16 movement = ScriptReadHalfword(ctx);
    sub_02058E90(event, movement);
    return FALSE;
}

BOOL ScrCmd_GetEventMovement(ScriptContext *ctx) { // 02AD
    u16 *variable = ScriptGetVarPointer(ctx);
    *variable = 0;
    u16 eventId = ScriptGetVar(ctx);

    LocalMapObject *event = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    if (event != NULL) {
        *variable = MapObject_GetMovement(event);
    }
    return FALSE;
}

BOOL ScrCmd_EventStopFollowing(ScriptContext *ctx) { // 006E
    LocalMapObject *event = MapObjectManager_GetFirstActiveObjectWithMovement(ctx->fieldSystem->mapObjMan, 0x30);
    sub_02058EB0(event, 0xFE);
    return FALSE;
}

BOOL ScrCmd_Unk02AB(ScriptContext *ctx) { // 02AB
    u16 *variable = ScriptGetVarPointer(ctx);
    SealCase *sealCase = Save_SealCase_Get(ctx->fieldSystem->saveData);
    *variable = SealCase_CountUniqueSeals(sealCase);
    return FALSE;
}

BOOL ScrCmd_GetSealCountFromId(ScriptContext *ctx) { // 0093
    u16 sealId = ScriptGetVar(ctx);
    u16 *variable = ScriptGetVarPointer(ctx);
    SealCase *sealCase = Save_SealCase_Get(ctx->fieldSystem->saveData);
    *variable = SealCase_CountSealOccurrenceAnywhere(sealCase, sealId);
    return FALSE;
}

BOOL ScrCmd_GiveSeals(ScriptContext *ctx) { // 0094
    u16 sealId = ScriptGetVar(ctx);
    u16 amount = ScriptGetVar(ctx);

    SealCase *sealCase = Save_SealCase_Get(ctx->fieldSystem->saveData);
    GiveOrTakeSeal(sealCase, sealId, (s16)amount);
    return FALSE;
}

BOOL ScrCmd_GetPokemonForm(ScriptContext *ctx) { // 0095
    u16 partyPosition = ScriptGetVar(ctx);
    u16 *variable = ScriptGetVarPointer(ctx);

    Party *party = SaveArray_Party_Get(ctx->fieldSystem->saveData);
    *variable = GetMonUnownLetter(Party_GetMonByIndex(party, partyPosition));

    return FALSE;
}

BOOL ScrCmd_ChoosePokemonMenu(ScriptContext *ctx) { // 0191
    PartyMenuAppData **partyMenu = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *partyMenu = FieldSystem_OpenPartyMenu_SelectPokemon(0x20, ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_OpenTradeScreen(ScriptContext *ctx) { // 02A5
    PartyMenuAppData **partyMenu = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *partyMenu = FieldSystem_OpenPartyMenu_SelectForTrade(0x20, ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_UnionChoosePokemonMenu(ScriptContext *ctx) { // 0192
    PartyMenuAppData **partyMenu = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *partyMenu = FieldSystem_OpenPartyMenu_SelectForUnionRoomBattle(ctx->fieldSystem->task, 0x20);
    return TRUE;
}

BOOL ScrCmd_GetSelectedPartySlot(ScriptContext *ctx) { // 0193
    u16 *variable = ScriptGetVarPointer(ctx);
    PartyMenuAppData **partyMenu = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);

    GF_ASSERT(*partyMenu);
    *variable = PartyMenu_GetSelectedSlot(*partyMenu);

    if (*variable == 7) {
        *variable = 0xFF;
    }
    Heap_Free(*partyMenu);
    *partyMenu = NULL;
    return FALSE;
}

BOOL ScrCmd_Unk0194(ScriptContext *ctx) { // 0194
    void **runningAppData = (void **)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptGetVar(ctx);

    *runningAppData = FieldSystem_OpenPartyMenu_SelectForContest(0x20, ctx->fieldSystem, unk2, unk1, unk3, unk0);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_Unk0195(ScriptContext *ctx) { // 0195
    u16 *unk0 = ScriptGetVarPointer(ctx);
    u16 *unk1 = ScriptGetVarPointer(ctx);
    PartyMenuAppData **partyMenuData = (PartyMenuAppData **)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    GF_ASSERT(*partyMenuData);

    *unk0 = PartyMenu_GetSelectedSlot(*partyMenuData);

    if (*unk0 == 7) {
        *unk0 = 0xFF;
    }

    *unk1 = PartyMenu_GetMenuSelectionResult(*partyMenuData);
    *unk1 = (*unk1 == TRUE);

    Heap_Free(*partyMenuData);
    *partyMenuData = NULL;
    return FALSE;
}

BOOL ScrCmd_Unk0196(ScriptContext *ctx) { // 0196
    void **runningAppData = (void **)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u16 unk0 = ScriptGetVar(ctx);

    *runningAppData = FieldSystem_GetPartyMenuMonSummary(0x20, ctx->fieldSystem, unk0);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_Unk0197(ScriptContext *ctx) { // 0197
    u16 *unk0 = ScriptGetVarPointer(ctx);
    void **runningAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);

    GF_ASSERT(*runningAppData);

    *unk0 = PokemonSummary_GetPartySlot(*runningAppData);
    Heap_Free(*runningAppData);
    *runningAppData = NULL;

    return FALSE;
}

BOOL ScrCmd_Unk009B(ScriptContext *ctx) { // 009B
    LocalMapObject **lastInteracted = (LocalMapObject **)FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 unk0 = ScriptGetVar(ctx);
    u16 *unk1 = ScriptGetVarPointer(ctx);

    *unk1 = VsSeeker_GetRematchTrainerID(ctx->fieldSystem, *lastInteracted, unk0);
    return FALSE;
}

BOOL ScrCmd_DummySetWeather(ScriptContext *ctx) { // 009C
#pragma unused(ctx)
    return FALSE;
}

BOOL ScrCmd_DummyInitWeather(ScriptContext *ctx) { // 009D
#pragma unused(ctx)
    return FALSE;
}

BOOL ScrCmd_DummyUpdateWeather(ScriptContext *ctx) { // 009E
#pragma unused(ctx)
    return TRUE;
}

BOOL ScrCmd_DummyGetMapPosition(ScriptContext *ctx) { // 009F
#pragma unused(ctx)
    return FALSE;
}

 BOOL sub_0203BB90(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    void **runningAppData = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_RUNNING_APP_DATA);

    if (FieldSystem_ApplicationIsRunning(fieldSystem)) {
        return FALSE;
    }
    Heap_Free(*runningAppData);
    *runningAppData = NULL;
    return TRUE;
}

static BOOL sub_0203BBBC(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    PCBoxAppData **pcBoxDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    PCBoxAppData *pcBoxData = *pcBoxDataPtr;
    if (FieldSystem_ApplicationIsRunning(fieldSystem)) {
        return FALSE;
    }
    if (pcBoxData->unk08 == TRUE) {
        JournalEntry_SaveData(fieldSystem->journalEntry, JournalEntry_CreateEventUsedPCBox(11), 1);
    }
    Heap_Free(*pcBoxDataPtr);
    *pcBoxDataPtr = NULL;
    return TRUE;
}

BOOL sub_0203BC04(ScriptContext *ctx) {
    return !FieldSystem_ApplicationIsRunning(ctx->fieldSystem);
}

BOOL ScrCmd_RestoreOverworld(ScriptContext *ctx) { // 00A1
    CallTask_RestoreOverworld(ctx->fieldSystem->task);
    return TRUE;
}

BOOL ScrCmd_TerminateOverworldProcess(ScriptContext *ctx) { // 01F8
    FieldTransition_FinishMap(ctx->fieldSystem->task);
    return TRUE;
}

static BOOL Script_CheckPortraitSlotFull(FieldSystem *fieldSystem, BOOL isContest, u32 portraitSlot) {
    SaveFashionData *fashionData = Save_FashionData_Get(fieldSystem->saveData);
    if (!isContest) {
        if (!CheckPortraitSlotFull(fashionData, portraitSlot)) {
            return FALSE;
        }
    } else {
        if (!CheckContestPortraitSlotFull(fashionData, portraitSlot)) {
            return FALSE;
        }
    }
    return TRUE;
}

static FashionAppData *sub_0203BC6C(enum HeapID heapID, FieldSystem *fieldSystem, BOOL isContest, u32 portraitSlot) {
    SaveFashionData *fashionData = Save_FashionData_Get(fieldSystem->saveData);
    if (!Script_CheckPortraitSlotFull(fieldSystem, isContest, portraitSlot)) {
        return NULL;
    }
    FashionAppData *appData = Heap_Alloc(heapID, sizeof(FashionAppData));
    memset(appData, 0, sizeof(FashionAppData));
    appData->fashionData = fashionData;
    appData->isContest = isContest;
    appData->portraitSlot = portraitSlot;
    return appData;
}

BOOL ScrCmd_Unk00A2(ScriptContext *ctx) { // 00A2
    ov05_021F02C4(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk00A3(ScriptContext *ctx) { // 00A3
    sub_0206F3B8(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_GetDressupPortraitSlot(ScriptContext *ctx) { // 00A4
    FashionAppData **runningAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u16 *portraitSlotPtr = ScriptGetVarPointer(ctx);
    *portraitSlotPtr = (*runningAppData)->portraitSlot;
    Heap_Free(*runningAppData);
    return FALSE;
}

BOOL ScrCmd_Unk0207(ScriptContext *ctx) { // 0207
    u16 *ptr = ScriptGetVarPointer(ctx);
    *ptr = CommSys_CurNetId();
    return TRUE;
}

BOOL ScrCmd_ShowPokemonPic(ScriptContext *ctx) { // 0208
    PokepicManager **pokepicManager = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 species = ScriptGetVar(ctx);
    u16 gender = ScriptGetVar(ctx);
    LoadUserFrameGfx1(ctx->fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, 0x3D9, 11, 0, HEAP_ID_4);
    *pokepicManager = DrawPokemonPicFromSpecies(ctx->fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, 10, 5, 11, 0x3D9, species, gender, HEAP_ID_4);
    Script_SetMonSeenFlagBySpecies(ctx->fieldSystem, species);
    return FALSE;
}

BOOL ScrCmd_ShowPartyPokemonPic(ScriptContext *ctx) { // 028C
    PokepicManager **pokepicManager = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 partyId = ScriptGetVar(ctx);
    Pokemon *mon = Party_GetMonByIndex(SaveArray_Party_Get(ctx->fieldSystem->saveData), partyId);
    LoadUserFrameGfx1(ctx->fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, 0x3D9, 11, 0, HEAP_ID_4);
    *pokepicManager = DrawPokemonPicFromMon(ctx->fieldSystem->bgConfig, GF_BG_LYR_MAIN_3, 10, 5, 11, 0x3D9, mon, HEAP_ID_4);
    u32 species = GetMonData(mon, MON_DATA_SPECIES, NULL);
    Script_SetMonSeenFlagBySpecies(ctx->fieldSystem, (u16)species);
    return FALSE;
}

BOOL ScrCmd_Unk0209(ScriptContext *ctx) { // 0209
    PokepicManager **pokepicManager = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    (*pokepicManager)->unk00 = 1;
    return TRUE;
}

BOOL ScrCmd_Unk028D(ScriptContext *ctx) { // 028D
    PokepicManager **pokepicManager = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    (*pokepicManager)->unk00 = 2;
    return TRUE;
}

BOOL ScrCmd_Unk028E(ScriptContext *ctx) { // 028E
    ctx->data[0] = ScriptReadHalfword(ctx);
    SetupNativeScript(ctx, sub_0203BE9C);
    return TRUE;
}

static BOOL sub_0203BE9C(ScriptContext *ctx) {
    PokepicManager **pokepicManager = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]); // unused
    return (*pokepicManager)->unk00 != 3;
}

BOOL ScrCmd_Unk020A(ScriptContext *ctx) { // 020A
    u16 unk0 = ScriptReadHalfword(ctx);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 *ptr = GetVarPointer(ctx->fieldSystem, unk0);
    VsSeeker_Start(ctx->taskManager, *messageFormat, ptr);
    return TRUE;
}

BOOL ScrCmd_Unk020B(ScriptContext *ctx) { // 020B
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    if (*lastInteracted != NULL) {
        VsSeeker_SetMoveCodeForFacingDirection(ctx->fieldSystem, *lastInteracted);
    }
    return FALSE;
}

BOOL ScrCmd_Unk00A5(ScriptContext *ctx) { // 00A5
    sub_0208A338(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_DressupPokemon(ScriptContext *ctx) { // 00A6
    u16 partyPos = ScriptGetVar(ctx);
    u16 *unk0 = ScriptGetVarPointer(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    sub_020380CC(ctx->fieldSystem->task, unk0, ctx->fieldSystem->saveData, partyPos, unk1);
    return TRUE;
}

BOOL ScrCmd_ShowDressedPokemon(ScriptContext *ctx) { // 00A7
    FashionAppData **fashionAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u16 portraitSlot = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *fashionAppData = sub_0203BC6C(HEAP_ID_FIELD, ctx->fieldSystem, FALSE, portraitSlot);
    if (*fashionAppData == NULL) {
        *var = 1;
        return TRUE;
    }
    *var = 0;
    sub_02038130(ctx->fieldSystem, *fashionAppData);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_ShowContestPokemon(ScriptContext *ctx) { // 00A8
    FashionAppData **fashionAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u16 portraitSlot = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *fashionAppData = sub_0203BC6C(HEAP_ID_FIELD, ctx->fieldSystem, TRUE, portraitSlot);
    if (*fashionAppData == NULL) {
        *var = 1;
        return TRUE;
    }
    *var = 0;
    sub_02038130(ctx->fieldSystem, *fashionAppData);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_CheckPortraitSlot(ScriptContext *ctx) { // 012E
    u16 portraitSlot = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    if (Script_CheckPortraitSlotFull(ctx->fieldSystem, FALSE, portraitSlot) == TRUE) {
        *var = TRUE;
        return TRUE;
    }
    *var = FALSE;
    return TRUE;
}

BOOL ScrCmd_CheckContestPortraitSlot(ScriptContext *ctx) { // 012F
    u16 portraitSlot = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    if (Script_CheckPortraitSlotFull(ctx->fieldSystem, TRUE, portraitSlot) == TRUE) {
        *var = TRUE;
        return TRUE;
    }
    *var = FALSE;
    return TRUE;
}

BOOL ScrCmd_Unk0130(ScriptContext *ctx) { // 0130
    u16 unk0 = ScriptGetVar(ctx);
    SaveFashionData *fashionData = Save_FashionData_Get(ctx->fieldSystem->saveData);
    DressUpPhoto_SetTitle(sub_02027008(fashionData, 0), unk0);
    return TRUE;
}

BOOL ScrCmd_ShowGeonetScreen(ScriptContext *ctx) { // 0205
    ShowGeonetScreen(ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_ShowSealCapsuleEditor(ScriptContext *ctx) { // 00A9
    ShowSealCapsuleEditor(ctx->taskManager, ctx->fieldSystem->saveData);
    return TRUE;
}

BOOL ScrCmd_ShowTownMapScreen(ScriptContext *ctx) { // 00AA
    TownMapContext **townMap = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *townMap = Heap_Alloc(HEAP_ID_FIELD, sizeof(TownMapContext));
    TownMapContext_Init(ctx->fieldSystem, *townMap, 2);
    TownMap_Show(ctx->fieldSystem, *townMap);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_Unk01D7(ScriptContext *ctx) { // 01D7 - TODO: ShowPoffinCaseScreen?
    PoffinBerrySelectionContext **poffinCaseAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    u8 unk0 = ScriptReadHalfword(ctx);
    *poffinCaseAppData = sub_02088960(ctx->fieldSystem, unk0, HEAP_ID_FIELD);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_Unk01D8(ScriptContext *ctx) { // 01D8
    u16 *unk0 = ScriptGetVarPointer(ctx);
    Bag *bag = Save_Bag_Get(ctx->fieldSystem->saveData);
    if (!Bag_PocketNotEmpty(bag, POCKET_BERRIES)) {
        *unk0 = 1;
        return FALSE;
    } else if (PoffinCase_CountFilledSlots(Save_PoffinData_Get(ctx->fieldSystem->saveData)) >= 0x64) {
        *unk0 = 2;
        return FALSE;
    }
    *unk0 = 0;
    return FALSE;
}

BOOL ScrCmd_Unk01D9(ScriptContext *ctx) { // 01D9
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    ScrCmdUnkStruct01D9 **unkStructPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *unkStructPtr = Heap_Alloc(HEAP_ID_FIELD, sizeof(ScrCmdUnkStruct01D9));
    ScrCmdUnkStruct01D9 *unkStruct = *unkStructPtr;
    MI_CpuFill8(unkStruct, 0, sizeof(ScrCmdUnkStruct01D9)); // consider inlining as is in heartgold
    unkStruct->unk04 = unk0;
    unkStruct->unk06 = unk1;
    unkStruct->save = ctx->fieldSystem->saveData;
    FieldSystem_OpenBattleTowerRecordsApp(ctx->fieldSystem, *unkStructPtr);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_ShowPCBoxScreen(ScriptContext *ctx) { // 00AB
    PCBoxAppData **pcBoxAppDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    PCBoxAppData *pcBoxAppData = Heap_Alloc(HEAP_ID_FIELD, sizeof(PCBoxAppData)); // also seems inlined
    pcBoxAppData->save = ctx->fieldSystem->saveData;
    pcBoxAppData->operation = (enum PCBoxOperation)ScriptReadByte(ctx);
    *pcBoxAppDataPtr = pcBoxAppData;
    LaunchStoragePCInterface(ctx->fieldSystem, *pcBoxAppDataPtr);
    SetupNativeScript(ctx, sub_0203BBBC);
    return TRUE;
}

BOOL ScrCmd_Unk00AC(ScriptContext *ctx) { // 00AC
    sub_020383F8(ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_Unk00AD(ScriptContext *ctx) { // 00AD
    TrainerCase_OpenUnionRoomCase(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk00AE(ScriptContext *ctx) { // 00AE
    sub_020383D8(ctx->fieldSystem->task);
    return TRUE;
}

BOOL ScrCmd_Unk00AF(ScriptContext *ctx) {                                               // 00AF
    void **appData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA); // todo: define an app type for this
    *appData = sub_0203842C(ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_ShowEndGameScreen(ScriptContext *ctx) { // 00B0
    CallTask_GameClear(ctx->fieldSystem->task);
    return TRUE;
}

BOOL ScrCmd_InitHallOfFame(ScriptContext *ctx) { // 00B1
    HallOfFame **hallOfFameData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *hallOfFameData = FieldTask_OpenPCHallOfFameScreen(ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_Unk00B2(ScriptContext *ctx) { // 00B2
    u16 unk0 = ScriptGetVar(ctx);
    u16 *unk1 = ScriptGetVarPointer(ctx);
    if (sub_0203384C(ctx->fieldSystem->saveData)) {
        *unk1 = 1;
        FieldSystem_LaunchGTSApp(ctx->fieldSystem, unk0);
        SetupNativeScript(ctx, sub_0203BC04);
    } else {
        *unk1 = 0;
    }
    return TRUE;
}

BOOL ScrCmd_Unk00B3(ScriptContext *ctx) { // 00B3
    u16 *var = ScriptGetVarPointer(ctx);
    sub_0206F3D8(ctx->taskManager, var);
    return TRUE;
}

BOOL ScrCmd_StarterSelectionScreen(ScriptContext *ctx) { // 00B4
    StarterSelectionData **starterSelectionPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    *starterSelectionPtr = Heap_Alloc(HEAP_ID_FIELD, sizeof(StarterSelectionData));
    StarterSelectionData *starterSelectionData = *starterSelectionPtr; // consider inlining
    starterSelectionData->options = Save_PlayerData_GetOptionsAddr(ctx->fieldSystem->saveData);
    sub_020386A4(ctx->fieldSystem, *starterSelectionPtr);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_EndStarterSelectionScreen(ScriptContext *ctx) { // 00B5
    StarterSelectionData **starterSelectionData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    SaveVarsFlags *flags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    SystemVars_SetPlayerStarter(flags, (*starterSelectionData)->state);
    Heap_Free(*starterSelectionData);
    return FALSE;
}

BOOL ScrCmd_ShowBagScreen(ScriptContext *ctx) { // 0178
    BagScreenAppData **bagData;                 // required for matching
    u8 mode = ScriptReadByte(ctx) != 0 ? 1 : 0;
    bagData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);

    GF_ASSERT(*bagData == NULL);
    *bagData = FieldSystem_CreateBagContext(ctx->fieldSystem, mode); // BagData_New?
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_GetBagScreenSelection(ScriptContext *ctx) { // 0179
    u16 *var = ScriptGetVarPointer(ctx);
    BagScreenAppData **bagData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);

    GF_ASSERT(*bagData != NULL);
    *var = BagContext_GetSelectedItem(*bagData); // BagData_GetSelection?
    Heap_Free(*bagData);
    *bagData = NULL;
    return FALSE;
}

BOOL ScrCmd_NamePlayerScreen(ScriptContext *ctx) { // 00BA
    u16 *var = ScriptGetVarPointer(ctx);
    CreateNamingScreen(ctx->taskManager, NAMINGSCREEN_PLAYER, 0, PLAYER_NAME_LENGTH, 0, NULL, var);
    return TRUE;
}

BOOL ScrCmd_NamePokemonScreen(ScriptContext *ctx) { // 00BB
    FieldSystem *fieldSystem = ctx->fieldSystem;

    u16 partyPos = ScriptGetVar(ctx);
    Party *party = SaveArray_Party_Get(fieldSystem->saveData);
    Pokemon *mon = Party_GetMonByIndex(party, partyPos);

    u16 monNick[20];
    GetMonData(mon, MON_DATA_NICKNAME, monNick);

    u16 *var = ScriptGetVarPointer(ctx);

    s32 species = GetMonData(mon, MON_DATA_SPECIES, NULL);

    CreateNamingScreen(ctx->taskManager, NAMINGSCREEN_POKEMON, species, POKEMON_NAME_LENGTH, partyPos, monNick, var);
    return TRUE;
}

BOOL ScrCmd_WriteWhiteRockInscription(ScriptContext *ctx) { // 0271
    u16 *var = ScriptGetVarPointer(ctx);
    CreateNamingScreen(ctx->taskManager, NAMINGSCREEN_SHAYMIN_ROCK, 0, POKEMON_NAME_LENGTH, 0, NULL, var);
    return TRUE;
}

BOOL ScrCmd_Unk0243(ScriptContext *ctx) { // 0243
    u16 unused = ScriptGetVar(ctx);
    u16 *unk1 = ScriptGetVarPointer(ctx);
    u16 *unk2 = ScriptGetVarPointer(ctx);
    *unk2 = 0xFFFF;
    sub_02037E18(ctx->fieldSystem->task, unk1, unk2, NULL);
    return TRUE;
}

BOOL ScrCmd_Unk0244(ScriptContext *ctx) { // 0244
    u16 unk0 = ScriptGetVar(ctx);
    u16 *unk1 = ScriptGetVarPointer(ctx);
    u16 *unk2 = ScriptGetVarPointer(ctx);
    u16 *unk3 = ScriptGetVarPointer(ctx);
    *unk2 = 0xFFFF;
    *unk3 = 0xFFFF;
    sub_02037E18(ctx->fieldSystem->task, unk1, unk2, unk3);
    return TRUE;
}

BOOL ScrCmd_Unk0245(ScriptContext *ctx) { // 0245
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    BufferECWord(*messageFormat, unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_FadeScreen(ScriptContext *ctx) { // 00BC8
    u16 duration = ScriptReadHalfword(ctx);
    u16 speed = ScriptReadHalfword(ctx);
    u16 type = ScriptReadHalfword(ctx);
    u16 colour = ScriptReadHalfword(ctx);
    BeginNormalPaletteFade(0, type, type, colour, duration, speed, HEAP_ID_4);
    ResetVisibleHardwareWindows(0);
    ResetVisibleHardwareWindows(1);
    return FALSE;
}

BOOL ScrCmd_WaitFadeScreen(ScriptContext *ctx) { // 00BD
    SetupNativeScript(ctx, sub_0203C71C);
    return TRUE;
}

static BOOL sub_0203C71C(ScriptContext *ctx) {
    return IsPaletteFadeFinished() == TRUE;
}

BOOL ScrCmd_Warp(ScriptContext *ctx) { // 00BE
    u16 mapId = ScriptReadHalfword(ctx);
    u16 door = ScriptReadHalfword(ctx); // unused?
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    u16 dir = ScriptReadHalfword(ctx);
    CallTask_ScriptWarp(ctx->taskManager, mapId, -1, x, y, dir);
    return TRUE;
}

BOOL ScrCmd_BattleRoomWarp(ScriptContext *ctx) { // 0203
    u16 mapId = ScriptReadHalfword(ctx);
    u16 door = ScriptReadHalfword(ctx); // unused?
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    u16 dir = ScriptReadHalfword(ctx);
    FieldTask_StartChangeMapColosseum(ctx->fieldSystem->task, mapId, -1, x, y, dir);
    return TRUE;
}

BOOL ScrCmd_ExitBattleRoom(ScriptContext *ctx) { // 0204
    sub_02049FFC(ctx->fieldSystem->task);
    return TRUE;
}

BOOL ScrCmd_GetPreviousMapID(ScriptContext *ctx) { // 0200
    Location *location = sub_02034DC8(Save_LocalFieldData_Get(ctx->fieldSystem->saveData));
    u16 *var = ScriptGetVarPointer(ctx);
    *var = location->mapId;
    return FALSE;
}

BOOL ScrCmd_GetCurrentMapID(ScriptContext *ctx) { // 0201
    u16 *var = ScriptGetVarPointer(ctx);
    *var = ctx->fieldSystem->location->mapId;
    return FALSE;
}

BOOL ScrCmd_RockClimb(ScriptContext *ctx) { // 00BF
    u16 partyPosition = ScriptGetVar(ctx);
    u32 playerDirection = PlayerAvatar_GetFacingDirection(ctx->fieldSystem->playerAvatar);
    CallFieldTask_RockClimb(ctx->taskManager, playerDirection, partyPosition);
    return TRUE;
}

BOOL ScrCmd_Surf(ScriptContext *ctx) { // 00C0
    RadarChain_Clear(ctx->fieldSystem->chain);
    u16 partyPosition = ScriptGetVar(ctx);
    u32 playerDirection = PlayerAvatar_GetFacingDirection(ctx->fieldSystem->playerAvatar);
    CallFieldTask_Surf(ctx->taskManager, playerDirection, partyPosition);
    return TRUE;
}

BOOL ScrCmd_Waterfall(ScriptContext *ctx) { // 00C1
    u16 partyPosition = ScriptGetVar(ctx);
    u32 playerDirection = PlayerAvatar_GetFacingDirection(ctx->fieldSystem->playerAvatar);
    CallFieldTask_Waterfall(ctx->taskManager, playerDirection, partyPosition);
    return TRUE;
}

BOOL ScrCmd_Fly(ScriptContext *ctx) { // 00C2
    u16 mapId = ScriptReadHalfword(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    FieldTask_StartMapChangeFly(ctx->fieldSystem, mapId, -1, x, y, DIR_SOUTH); // fly function
    return TRUE;
}

BOOL ScrCmd_Flash(ScriptContext *ctx) { // 00C3
    LocalFieldData *localFieldData = Save_LocalFieldData_Get(ctx->fieldSystem->saveData);
    LocalFieldData_SetWeatherType(localFieldData, WEATHER_SUNNY);                                 // clear weather
    ov05_021DC174(ctx->fieldSystem->unk_04->unk_0C, LocalFieldData_GetWeatherType(localFieldData)); // CallFieldTask_SetWeather? second param is get weather
    return TRUE;
}

BOOL ScrCmd_Defog(ScriptContext *ctx) { // 00C4
    LocalFieldData *localFieldData = Save_LocalFieldData_Get(ctx->fieldSystem->saveData);
    LocalFieldData_SetWeatherType(localFieldData, WEATHER_SUNNY);                                 // clear weather
    ov05_021DC174(ctx->fieldSystem->unk_04->unk_0C, LocalFieldData_GetWeatherType(localFieldData)); // CallFieldTask_SetWeather? second param is get weather
    return TRUE;
}

BOOL ScrCmd_Cut(ScriptContext *ctx) {                                                 // 00C5
    void **miscData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR); // todo identify
    u16 partyPosition = ScriptGetVar(ctx);
    Pokemon *mon = Party_GetMonByIndex(SaveArray_Party_Get(ctx->fieldSystem->saveData), partyPosition);
    u32 gender = PlayerAvatar_GetGender(ctx->fieldSystem->playerAvatar);
    *miscData = HMCutIn_StartTask(ctx->fieldSystem, 0, mon, gender);
    SetupNativeScript(ctx, sub_0203C9F8);
    return TRUE;
}

static BOOL sub_0203C9F8(ScriptContext *ctx) {
    void **miscData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR); // todo identify
    if (HMCutIn_IsFinished(*miscData) == TRUE) {
        HMCutIn_EndTask(*miscData);
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_ApplyContestDress(ScriptContext *ctx) { // 00C6
    ov05_021E7030(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_CheckBike(ScriptContext *ctx) { // 00C7
    u16 *var = ScriptGetVarPointer(ctx);
    if (PlayerAvatar_GetState(ctx->fieldSystem->playerAvatar) == PLAYER_STATE_CYCLING) {
        *var = TRUE;
    } else {
        *var = FALSE;
    }
    return FALSE;
}

BOOL ScrCmd_RideBike(ScriptContext *ctx) { // 00C8
    u8 action = ScriptReadByte(ctx);
    if (action == TRUE) {
        FieldSystem_SetSavedMusicId(ctx->fieldSystem, SEQ_BICYCLE);
        FieldSystem_PlayOrFadeToNewMusicId(ctx->fieldSystem, SEQ_BICYCLE, 1);
        Field_PlayerAvatar_OrrTransitionFlags(ctx->fieldSystem->playerAvatar, PLAYER_TRANSITION_CYCLING);
        Field_PlayerAvatar_ApplyTransitionFlags(ctx->fieldSystem->playerAvatar);
    } else {
        Field_PlayerAvatar_OrrTransitionFlags(ctx->fieldSystem->playerAvatar, PLAYER_TRANSITION_WALKING);
        Field_PlayerAvatar_ApplyTransitionFlags(ctx->fieldSystem->playerAvatar);
        FieldSystem_SetSavedMusicId(ctx->fieldSystem, 0);
        FieldSystem_PlayOrFadeToNewMusicId(ctx->fieldSystem, FieldSystem_GetOverriddenMusicId(ctx->fieldSystem, ctx->fieldSystem->location->mapId), 1);
    }
    return FALSE;
}

BOOL ScrCmd_DummyRideBike(ScriptContext *ctx) { // 02BF
    Field_PlayerAvatar_OrrTransitionFlags(ctx->fieldSystem->playerAvatar, PLAYER_TRANSITION_CYCLING);
    FieldSystem_SetSavedMusicId(ctx->fieldSystem, SEQ_BICYCLE);
    return FALSE;
}

BOOL ScrCmd_CyclingRoad(ScriptContext *ctx) { // 00C9
    u8 action = ScriptReadByte(ctx);
    PlayerAvatar_SetBikeStateLock(ctx->fieldSystem->playerAvatar, action);
    return FALSE;
}

BOOL ScrCmd_GetPlayerState(ScriptContext *ctx) { // 00CA
    u16 *var = ScriptGetVarPointer(ctx);
    *var = PlayerAvatar_GetState(ctx->fieldSystem->playerAvatar);
    return FALSE;
}

BOOL ScrCmd_SetPlayerState(ScriptContext *ctx) { // 00CB
    u16 state = ScriptReadHalfword(ctx);
    PlayerAvatar_SetTransitionFlagsBits(ctx->fieldSystem->playerAvatar, state);
    return TRUE;
}

BOOL ScrCmd_ApplyPlayerState(ScriptContext *ctx) { // 00CC
    Field_PlayerAvatar_ApplyTransitionFlags(ctx->fieldSystem->playerAvatar);
    return FALSE;
}

BOOL ScrCmd_GetSwarmInfo(ScriptContext *ctx) { // 00E3
    RoamerSaveData *roamerData = Save_Roamers_Get(ctx->fieldSystem->saveData);
    u16 *map = ScriptGetVarPointer(ctx);
    u16 *species = ScriptGetVarPointer(ctx);
    GetSwarmInfoFromRand(Roamers_GetRand(roamerData, 2), map, species);
    return FALSE;
}

BOOL ScrCmd_GetStarter(ScriptContext *ctx) { // 00DE
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Save_VarsFlags_GetStarter(Save_VarsFlags_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_TrainerMessage(ScriptContext *ctx) { // 00E6
    FieldSystem *fieldSystem = ctx->fieldSystem;

    u16 *scriptNumber = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_ACTIVE_SCRIPT_NUMBER);
    String **string = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_STRING_BUFFER_0);
    void *unk06 = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_UNKNOWN_06);
    u8 *printerNumber = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);

    u16 trainerId = ScriptGetVar(ctx);
    u16 msgNo = ScriptGetVar(ctx);
    GetTrainerMessageByIdPair(trainerId, msgNo, *string, HEAP_ID_FIELD);
    FillWindowPixelBuffer(FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW), 15);
    *printerNumber = FieldMessage_Print(FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_WINDOW), *string, Save_PlayerData_GetOptionsAddr(ctx->fieldSystem->saveData), TRUE);
    SetupNativeScript(ctx, sub_0203A2F0);
    return TRUE;
}

BOOL ScrCmd_Unk00F2(ScriptContext *ctx) { // 00F2
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptReadHalfword(ctx);
    CommClub_StartBattleClient(fieldSystem, unk0, unk1, unk2);
    ctx->data[0] = unk3;
    SetupNativeScript(ctx, sub_0203CCF8);
    return TRUE;
}

static BOOL sub_0203CCF8(ScriptContext *ctx) {
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]);
    u32 result = CommClub_CheckWindowOpenClient();
    if (result == 0) {
        return FALSE;
    } else {
        *var = result;
        return TRUE;
    }
}

BOOL ScrCmd_Unk00F3(ScriptContext *ctx) { // 00F3
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptReadHalfword(ctx);
    CommClub_StartBattleServer(fieldSystem, unk0, unk1, unk2);
    ctx->data[0] = unk3;
    SetupNativeScript(ctx, sub_0203CD90);
    return TRUE;
}

static BOOL sub_0203CD90(ScriptContext *ctx) {
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]);
    u32 result = CommClub_CheckWindowOpenServer();
    if (result == 0) {
        return FALSE;
    } else {
        *var = result;
        return TRUE;
    }
}

BOOL ScrCmd_Unk00F4(ScriptContext *ctx) { // 00F4
    u16 unused = ScriptReadHalfword(ctx);
    return TRUE;
}

BOOL ScrCmd_Unk00F5(ScriptContext *ctx) { // 00F5
    u16 unused = ScriptReadHalfword(ctx);
    return TRUE;
}

BOOL ScrCmd_Unk00F6(ScriptContext *ctx) { // 00F6
    ScrCmdUnkStruct00F4 **appDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    ScrCmdUnkStruct00F4 *appData = *appDataPtr;
    sub_02047174(ctx->fieldSystem->task, &appData->unk2C, 5);
    Heap_Free(appData);
    *appDataPtr = NULL;
    return TRUE;
}

BOOL ScrCmd_Unk00F7(ScriptContext *ctx) { // 00F7
    sub_02080C38(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_SetDynamicWarp(ScriptContext *ctx) { // 011B
    Location warp;
    warp.mapId = ScriptGetVar(ctx);
    warp.warpId = ScriptGetVar(ctx);
    warp.x = ScriptGetVar(ctx);
    warp.y = ScriptGetVar(ctx);
    warp.direction = ScriptGetVar(ctx);
    LocalFieldData_SetDynamicWarp(Save_LocalFieldData_Get(ctx->fieldSystem->saveData), &warp);
    return FALSE;
}

BOOL ScrCmd_GetDynamicWarpFloorNumber(ScriptContext *ctx) { // 011C
    u16 *var = ScriptGetVarPointer(ctx);
    Location *dynamicWarp = LocalFieldData_GetDynamicWarp(Save_LocalFieldData_Get(ctx->fieldSystem->saveData));
    *var = MapNumToFloorNo(dynamicWarp->mapId);
    return FALSE;
}

BOOL ScrCmd_ShowCurrentFloorNumber(ScriptContext *ctx) { // 011D
    FieldSystem *fieldSystem = ctx->fieldSystem;
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 x = ScriptReadByte(ctx);
    u8 y = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    PrintCurrentFloorInNewWindow(fieldSystem, x, y, var, *messageFormat);
    return FALSE;
}

BOOL ScrCmd_CountSinnohDexSeen(ScriptContext *ctx) { // 011E
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Pokedex_CountSinnohDexSeen(pokedex);
    return FALSE;
}

BOOL ScrCmd_CountSinnohDexOwned(ScriptContext *ctx) { // 011F
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Pokedex_CountSinnohDexOwned(pokedex);
    return FALSE;
}

BOOL ScrCmd_CountNationalDexSeen(ScriptContext *ctx) { // 0120
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Pokedex_CountNationalDexSeen(pokedex);
    return FALSE;
}

BOOL ScrCmd_CountNationalDexOwned(ScriptContext *ctx) { // 0121
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Pokedex_CountNationalDexOwned(pokedex);
    return FALSE;
}

BOOL ScrCmd_DummyDexCheck(ScriptContext *ctx) { // 0122
    return FALSE;
}

BOOL ScrCmd_GetDexEvaluationMessage(ScriptContext *ctx) { // 0123
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(ctx->fieldSystem->saveData);
    u8 mode = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    if (mode == 0) {
        *var = Pokedex_GetRatingMessageID_Local(Pokedex_CountSinnohDexSeen_OmitMythicals(pokedex), SystemFlag_HandleFirstArrivalToZone(Save_VarsFlags_Get(ctx->fieldSystem->saveData), 2, 10));
    } else {
        *var = Pokedex_GetRatingMessageID_National(Pokedex_CountNationalDexOwned_OmitMythicals(pokedex), PlayerProfile_GetTrainerGender(playerProfile));
    }
    return FALSE;
}

BOOL ScrCmd_WildBattle(ScriptContext *ctx) { // 0124
    u32 *winFlag = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_BATTLE_WIN_FLAG);
    u16 species = ScriptGetVar(ctx);
    u16 level = ScriptGetVar(ctx);
    SetupAndStartWildBattle(ctx->taskManager, species, level, winFlag, FALSE);
    return TRUE;
}

BOOL ScrCmd_LegendaryBattle(ScriptContext *ctx) { // 02BD
    u32 *winFlag = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_BATTLE_WIN_FLAG);
    u16 species = ScriptGetVar(ctx);
    u16 level = ScriptGetVar(ctx);
    SetupAndStartWildBattle(ctx->taskManager, species, level, winFlag, TRUE);
    return TRUE;
}

BOOL ScrCmd_FirstBattle(ScriptContext *ctx) { // 0125
    u16 species = ScriptGetVar(ctx);
    u16 level = ScriptGetVar(ctx);
    SetupAndStartFirstBattle(ctx->taskManager, species, level);
    return TRUE;
}

BOOL ScrCmd_CatchTutorial(ScriptContext *ctx) { // 0126
    SetupAndStartTutorialBattle(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_UpdateHoneyTree(ScriptContext *ctx) { // 0127
    UpdateHoneyTree(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_CheckHoneyTree(ScriptContext *ctx) { // 0128
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    *var = CheckHoneyTree(fieldSystem);
    return FALSE;
}

BOOL ScrCmd_HoneyTreeBattle(ScriptContext *ctx) { // 0129
    u32 *winFlag = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_BATTLE_WIN_FLAG);
    SetupAndStartHoneyTreeBattle(ctx->taskManager, winFlag);
    return TRUE;
}

BOOL ScrCmd_StopHoneyTreeAnimation(ScriptContext *ctx) { // 012A
    HoneyTree_StopShaking(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_ShowSignatureScreen(ScriptContext *ctx) { // 012B
    FieldSystem_LaunchSignatureApp(ctx->fieldSystem);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_CheckSaveStatus(ScriptContext *ctx) { // 012C
    SaveData *saveData = ctx->fieldSystem->saveData;
    u16 *var = ScriptGetVarPointer(ctx);

    if (Save_FileDoesNotBelongToPlayer(saveData)) {
        *var = 0;
    } else if (!Save_FileExists(saveData)) {
        *var = 1;
    } else if (Save_GetDirtyBit(saveData)) {
        *var = 2;
    } else {
        *var = 3;
    }
    return FALSE;
}

BOOL ScrCmd_SaveGame(ScriptContext *ctx) { // 012D
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Field_SaveGame(fieldSystem);
    return FALSE;
}

BOOL ScrCmd_GivePoketch(ScriptContext *ctx) { // 0131
    Field_GivePoketch(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_CheckPoketch(ScriptContext *ctx) { // 0132
    Poketch *poketch = Save_Poketch_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Save_Poketch_IsGiven(poketch);
    return FALSE;
}

BOOL ScrCmd_UnlockPoketchApp(ScriptContext *ctx) { // 0133
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 appNumber = ScriptGetVar(ctx);
    Poketch *poketch = Save_Poketch_Get(fieldSystem->saveData);
    Save_Poketch_UnlockApp(poketch, (PoketchApp)appNumber);
    return FALSE;
}

BOOL ScrCmd_CheckPoketchApp(ScriptContext *ctx) { // 0134
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 appNumber = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    Poketch *poketch = Save_Poketch_Get(fieldSystem->saveData);
    *var = Save_Poketch_AppIsUnlocked(poketch, (PoketchApp)appNumber);
    return FALSE;
}

BOOL ScrCmd_Unk0135(ScriptContext *ctx) { // 0135
    u16 unk0 = ScriptGetVar(ctx);
    ctx->data[0] = unk0;
    CommTiming_StartSync(unk0);
    SetupNativeScript(ctx, sub_0203D314);
    return TRUE;
}

static BOOL sub_0203D314(ScriptContext *ctx) {
    if (CommSys_ConnectedCount() < 2) {
        return TRUE;
    }
    return CommTiming_IsSyncState(ctx->data[0]);
}

BOOL ScrCmd_Unk0136(ScriptContext *ctx) { // 0136
    sub_0203168C();
    return FALSE;
}

BOOL ScrCmd_Unk0137(ScriptContext *ctx) { // 0137
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = UnionRoom_GetTrainerCasePlayerMessage(*messageFormat);
    return FALSE;
}

BOOL ScrCmd_Unk0138(ScriptContext *ctx) { // 0138
    u16 *var = ScriptGetVarPointer(ctx);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    *var = UnionRoom_GetTealaMessage(ctx->fieldSystem->unionRoomMan, *messageFormat);
    return FALSE;
}

BOOL ScrCmd_Unk0139(ScriptContext *ctx) { // 0139
    u16 unk0 = ScriptReadHalfword(ctx);

    if (unk0 == 5 || unk0 == 7 || unk0 == 9 || unk0 == 6) {
        sub_02031C54();
    } else if (unk0 == 11) {
        sub_02031C64();
    }
    if (CommSys_CurNetId() == 0) {
        UnionRoom_SetStatus(unk0);
    }
    return FALSE;
}

BOOL ScrCmd_Unk013C(ScriptContext *ctx) { // 013C
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 unk0 = ScriptReadHalfword(ctx);
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    SaveEasyChat *easyChat = Save_EasyChat_Get(FieldSystem_GetSaveData(ctx->fieldSystem));

    u16 objId;
    if (unk0 == 0) {
        objId = MapObject_GetID(*lastInteracted);
    } else {
        objId = 0;
    }
    UnionRoom_DoGreeting(*messageFormat, unk0, objId, playerProfile, easyChat);
    return FALSE;
}

BOOL ScrCmd_Unk013D(ScriptContext *ctx) { // 013D
    CommFieldCmd_Init(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk013E(ScriptContext *ctx) { // 013E
    sub_02052F74(ctx->fieldSystem->unk_80);
    CommManager_UnionRestartSearch();
    SetupNativeScript(ctx, sub_0203D47C);
    return TRUE;
}

static BOOL sub_0203D47C(ScriptContext *ctx) {
    return CommSys_ConnectedCount() < 2;
}

BOOL ScrCmd_Unk013F(ScriptContext *ctx) { // 013F
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 unk0 = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    *var = sub_02052A10(ctx->fieldSystem->unionRoomMan, MapObject_GetID(*lastInteracted), unk0, *messageFormat);
    return FALSE;
}

BOOL ScrCmd_Unk02BA(ScriptContext *ctx) { // 02BA
    u16 *var = ScriptGetVarPointer(ctx);
    *var = UnionRoom_GetPartySelectionCancelState(ctx->fieldSystem->unionRoomMan);
    if (*var) {
        void **runningAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
        Heap_Free(*runningAppData);
    }
    return FALSE;
}

BOOL ScrCmd_Unk0140(ScriptContext *ctx) { // 0140
    FieldSystem *fieldSystem = ctx->fieldSystem;
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = UnionRoom_GetInteractionType(fieldSystem->unionRoomMan, MapObject_GetID(*lastInteracted));
    return FALSE;
}

BOOL ScrCmd_Unk0146(ScriptContext *ctx) { // 0146
    FieldSystem *fieldSystem = ctx->fieldSystem;
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = sub_02052544(fieldSystem->unionRoomMan, MapObject_GetID(*lastInteracted), unk0);
    return FALSE;
}

BOOL ScrCmd_Unk0141(ScriptContext *ctx) { // 0141
    ctx->data[0] = ScriptReadHalfword(ctx);
    SetupNativeScript(ctx, sub_0203D5CC);
    return TRUE;
}

static BOOL sub_0203D5CC(ScriptContext *ctx) {
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u32 unk0 = UnionRoom_GetConnectState(fieldSystem->unionRoomMan);
    u16 *var = GetVarPointer(fieldSystem, ctx->data[0]);
    if (unk0 == 0) {
        return FALSE;
    } else {
        *var = unk0;
        return TRUE;
    }
}

BOOL ScrCmd_Unk0142(ScriptContext *ctx) { // 0142
    sub_020534DC(ctx->fieldSystem->mapObjMan, ctx->fieldSystem->unk_80);
    return FALSE;
}

BOOL ScrCmd_Unk013A(ScriptContext *ctx) { // 013A
    UnionRoom_SetStatus(4);
    sub_02031C2C();
    return FALSE;
}

BOOL ScrCmd_Unk013B(ScriptContext *ctx) { // 013B
    sub_02031C64();
    CommManager_UnionRestartSearch();
    UnionRoom_SetStatus(0);
    return FALSE;
}

BOOL ScrCmd_Unk0143(ScriptContext *ctx) { // 0143
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    UnionRoom_SendActivity(fieldSystem->unionRoomMan, unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_Unk0144(ScriptContext *ctx) { // 0144
    ctx->data[0] = ScriptReadHalfword(ctx);
    SetupNativeScript(ctx, sub_0203D688);
    return TRUE;
}

static BOOL sub_0203D688(ScriptContext *ctx) {
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]);
    u32 unk0 = UnionRoom_GetActivityAnswer(ctx->fieldSystem->unionRoomMan);
    if (unk0 >= 1) {
        *var = unk0;
        UnionRoom_ResetActivity(ctx->fieldSystem->unionRoomMan);
        return TRUE;
    }
    *var = 0;
    return FALSE;
}

BOOL ScrCmd_Unk0145(ScriptContext *ctx) { // 0145
    ctx->data[0] = ScriptReadHalfword(ctx);
    SetupNativeScript(ctx, sub_0203D6E0);
    return TRUE;
}

static BOOL sub_0203D6E0(ScriptContext *ctx) {
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]);
    u32 unk0 = UnionRoom_GetActivityProposal(ctx->fieldSystem->unionRoomMan);
    if (gSystem.newKeys & PAD_BUTTON_B) {
        unk0 = UnionRoom_SendChatEnded(ctx->fieldSystem->unionRoomMan, 8);
    }
    if (unk0 != 0) {
        *var = unk0;
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_Unk0153(ScriptContext *ctx) { // 0153
    sub_02049EA4(ctx->fieldSystem->task);
    return TRUE;
}

BOOL ScrCmd_Unk0154(ScriptContext *ctx) { // 0154
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    Appearance_LoadVariants(PlayerProfile_GetTrainerID(playerProfile), PlayerProfile_GetTrainerGender(playerProfile), *messageFormat);
    return FALSE;
}

BOOL ScrCmd_Unk0155(ScriptContext *ctx) { // 0155
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Appearance_CalculateFromTrainerInfo(PlayerProfile_GetTrainerID(playerProfile), PlayerProfile_GetTrainerGender(playerProfile), unk0);
    *var = Appearance_GetData(PlayerProfile_GetTrainerGender(playerProfile), *var, 2);
    return FALSE;
}

BOOL ScrCmd_Unk029C(ScriptContext *ctx) { // 029C
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Appearance_CalculateFromTrainerInfo(PlayerProfile_GetTrainerID(playerProfile), PlayerProfile_GetTrainerGender(playerProfile), unk0);
    return FALSE;
}

BOOL ScrCmd_SetPlayerAvatar(ScriptContext *ctx) { // 0156
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    u16 avatar = ScriptGetVar(ctx);
    PlayerProfile_SetAvatar(playerProfile, avatar);
    return FALSE;
}

BOOL ScrCmd_DummyBlackout(ScriptContext *ctx) { // 014B
    CallTask_Blackout(ctx->taskManager);
    return TRUE;
}

BOOL ScrCmd_SetSpawn(ScriptContext *ctx) { // 014C
    u16 spawnPoint = ScriptGetVar(ctx);
    LocalFieldData *localFieldData = Save_LocalFieldData_Get(ctx->fieldSystem->saveData);
    LocalFieldData_SetBlackoutSpawn(localFieldData, spawnPoint);
    return FALSE;
}

BOOL ScrCmd_GetPlayerGender(ScriptContext *ctx) { // 014D
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    u16 *var = ScriptGetVarPointer(ctx);
    *var = PlayerProfile_GetTrainerGender(playerProfile);
    return FALSE;
}

BOOL ScrCmd_HealParty(ScriptContext *ctx) { // 014E
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(ctx->taskManager);
    HealParty(SaveArray_Party_Get(fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_Unk014F(ScriptContext *ctx) { // 014F
    return FALSE;
}

BOOL ScrCmd_Unk0150(ScriptContext *ctx) { // 0150
    FieldCommManager_EndBattleNoSync();
    SetupNativeScript(ctx, sub_0203D904);
    return TRUE;
}

static BOOL sub_0203D904(ScriptContext *ctx) {
    if (sub_02031810() != 1 && CommServerClient_IsInitialized() != 1) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_Unk02BB(ScriptContext *ctx) { // 02BB
    FieldCommManager_EndBattleSync();
    SetupNativeScript(ctx, sub_0203D904);
    return TRUE;
}

BOOL ScrCmd_Unk0151(ScriptContext *ctx) { // 0151
    FieldCommManager_EnterBattleRoom(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk0152(ScriptContext *ctx) { // 0152
    u16 unk0 = ScriptReadHalfword(ctx);
    CommPlayer_SetDir(unk0);
    return FALSE;
}

BOOL ScrCmd_CheckPocketNotEmpty(ScriptContext *ctx) { // 017A
    u16 pocket = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    Bag *bag = Save_Bag_Get(ctx->fieldSystem->saveData);
    *var = Bag_PocketNotEmpty(bag, pocket);
    return FALSE;
}

BOOL ScrCmd_SetEventDefaultPosition(ScriptContext *ctx) { // 0186
    u16 eventId = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    SetEventDefaultXYPos(ctx->fieldSystem, eventId, x, y);
    return FALSE;
}

BOOL ScrCmd_SetEventPosition(ScriptContext *ctx) { // 0187
    u16 eventId = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 z = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    u16 direction = ScriptGetVar(ctx);
    LocalMapObject *object = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    MapObject_SetPositionFromXYZAndDirection(object, x, z, y, direction);
    MapObject_RecalculateObjectHeight(object);
    return FALSE;
}

BOOL ScrCmd_SetEventDefaultMovement(ScriptContext *ctx) { // 0188
    u16 eventId = ScriptGetVar(ctx);
    u16 movementId = ScriptGetVar(ctx);
    SetEventDefaultMovement(ctx->fieldSystem, eventId, movementId);
    return FALSE;
}

BOOL ScrCmd_SetEventDefaultDirection(ScriptContext *ctx) { // 0189
    u16 eventId = ScriptGetVar(ctx);
    u16 direction = ScriptGetVar(ctx);
    SetEventDefaultDirection(ctx->fieldSystem, eventId, direction);
    return FALSE;
}

BOOL ScrCmd_SetWarpPosition(ScriptContext *ctx) { // 018A
    u16 warpId = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    SetWarpXYPos(ctx->fieldSystem, warpId, x, y);
    return FALSE;
}

BOOL ScrCmd_SetBgEventPosition(ScriptContext *ctx) { // 018B
    u16 bgEventId = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    SetBgEventXYPos(ctx->fieldSystem, bgEventId, x, y);
    return FALSE;
}

BOOL ScrCmd_SetEventDirection(ScriptContext *ctx) { // 018C
    u16 eventId = ScriptGetVar(ctx);
    u16 direction = ScriptGetVar(ctx);
    LocalMapObject *localMapObject = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    GF_ASSERT(localMapObject);
    ov05_021F1EC0(localMapObject, direction);
    return FALSE;
}

BOOL ScrCmd_Unk018F(ScriptContext *ctx) { // 018F
    u16 **unk0 = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_UNKNOWN_12);
    u16 unk1 = ScriptGetVar(ctx);
    if (*unk0 != NULL) {
        **unk0 = unk1;
    }
    return FALSE;
}

BOOL ScrCmd_PrepareDoorAnimation(ScriptContext *ctx) { // 0168
    u16 matrixX = ScriptReadHalfword(ctx);
    u16 matrixY = ScriptReadHalfword(ctx);
    u16 mapX = ScriptGetVar(ctx);
    u16 mapY = ScriptGetVar(ctx);
    u8 doorId = ScriptReadByte(ctx);
    DoorAnimation_FindDoorAndLoad(ctx->fieldSystem, mapX + 32 * matrixX, mapY + 32 * matrixY, doorId); // Field_PrepareDoorAnimation?
    return FALSE;
}

BOOL ScrCmd_WaitDoorAnimation(ScriptContext *ctx) { // 0169
    u8 doorId = ScriptReadByte(ctx);
    FieldSystem_WaitForAnimation(ctx->fieldSystem, doorId); // Field_WaitDoorAnimation?
    return TRUE;
}

BOOL ScrCmd_FreeDoorAnimation(ScriptContext *ctx) { // 016A
    u8 doorId = ScriptReadByte(ctx);
    FieldSystem_UnloadAnimation(ctx->fieldSystem, doorId); // Field_FreeDoorAnimation?
    return FALSE;
}

BOOL ScrCmd_OpenDoorAnimation(ScriptContext *ctx) { // 016B
    u8 doorId = ScriptReadByte(ctx);
    DoorAnimation_PlayOpenAnimation(ctx->fieldSystem, doorId); // Field_OpenDoorAnimation?
    return FALSE;
}

BOOL ScrCmd_CloseDoorAnimation(ScriptContext *ctx) { // 016C
    u8 doorId = ScriptReadByte(ctx);
    DoorAnimation_PlayCloseAnimation(ctx->fieldSystem, doorId); // Field_CloseDoorAnimation?
    return FALSE;
}

BOOL ScrCmd_InitPastoriaGym(ScriptContext *ctx) { // 016F
    InitPastoriaGym(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_CheckPastoriaGymButton(ScriptContext *ctx) { // 0170
    CheckPastoriaGymButton(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_InitHearthomeGym(ScriptContext *ctx) { // 0171
    InitHearthomeGym(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_MoveHearthomeGymElevator(ScriptContext *ctx) { // 0172
    MoveHearthomeGymElevator(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_InitCanalaveGym(ScriptContext *ctx) { // 0173
    InitCanalaveGym(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_InitVeilstoneGym(ScriptContext *ctx) { // 0174
    InitVeilstoneGym(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_InitSunyshoreGym(ScriptContext *ctx) { // 0175
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 room = ScriptReadByte(ctx);
    InitSunyshoreGym(fieldSystem, room);
    return FALSE;
}

BOOL ScrCmd_RotateSunyshoreGymGear(ScriptContext *ctx) { // 0176
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 rotation = ScriptReadByte(ctx);
    RotateSunyshoreGymGear(fieldSystem, rotation);
    return TRUE;
}

BOOL ScrCmd_HatchEgg(ScriptContext *ctx) { // 01AC
    HatchEggInParty(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk019E(ScriptContext *ctx) {                                                // 019E
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR); // todo: identify what this is
    LocalMapObject **lastInteracted = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_LAST_INTERACTED);
    u16 unk0 = ScriptGetVar(ctx);
    ctx->data[0] = ScriptReadHalfword(ctx);
    *miscDataPtr = UndergroundVendors_ReturnNull(unk0, ctx->fieldSystem, MapObject_GetID(*lastInteracted));
    SetupNativeScript(ctx, sub_0203DDC0);
    return TRUE;
}

static BOOL sub_0203DDC0(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR); // todo: identify what this is
    u16 *var = GetVarPointer(ctx->fieldSystem, ctx->data[0]);
    *var = UndergroundVendors_ReturnFFFE(*miscDataPtr);
    if (*var != 0xFFFE) {
        return TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_Unk019F(ScriptContext *ctx) { // 019F
    u8 *textPrinterNumber = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);
    u16 unk0 = ScriptGetVar(ctx);
    *textPrinterNumber = UndergroundVendors_PrintNPCMessage(unk0);
    SetupNativeScript(ctx, sub_0203DE38);
    return TRUE;
}

static BOOL sub_0203DE38(ScriptContext *ctx) {
    u8 *textPrinterNumber = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_TEXT_PRINTER_NUMBER);
    return FieldMessage_FinishedPrinting(*textPrinterNumber);
}

BOOL ScrCmd_Unk01A0(ScriptContext *ctx) { // 01A0
    UndergroundVendors_EraseMessageBoxWindow();
    return FALSE;
}

BOOL ScrCmd_Unk01A1(ScriptContext *ctx) { // 01A1
    u8 unk0 = ScriptReadByte(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    UndergroundVendors_SetTreasureNameForPrinter(unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_Unk01A2(ScriptContext *ctx) { // 01A2
    u8 unk0 = ScriptReadByte(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    UndergroundVendors_SetTrapNameForPrinter(unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_Unk003F(ScriptContext *ctx) { // 003F
    SetEternaGymFlowerClockState(ctx->taskManager, 1, 1, 0, 0, 0);
    return TRUE;
}

BOOL ScrCmd_HideEvent(ScriptContext *ctx) { // 01B1
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptGetVar(ctx);
    LocalMapObject *localMapObject = MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId);
    GF_ASSERT(localMapObject);
    MapObject_SetVisible(localMapObject, FALSE);
    return FALSE;
}

BOOL ScrCmd_ShowEvent(ScriptContext *ctx) { // 01B2
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 eventId = ScriptGetVar(ctx);
    LocalMapObject *localMapObject = MapObjectManager_GetFirstActiveObjectByID(fieldSystem->mapObjMan, eventId);
    GF_ASSERT(localMapObject);
    MapObject_SetVisible(localMapObject, TRUE);
    return FALSE;
}

BOOL ScrCmd_ShowMailbox(ScriptContext *ctx) { // 01B3
    sub_02066818(ctx->taskManager);           // CallTask_ShowMailbox?
    return TRUE;
}

BOOL ScrCmd_CountMail(ScriptContext *ctx) { // 01B4
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    Mail *mailbox = Save_Mailbox_Get(fieldSystem->saveData);
    *var = Mailbox_CountMessages(mailbox, 0);
    return FALSE;
}

BOOL ScrCmd_Unk01B5(ScriptContext *ctx) { // 01B5
    u16 unk0 = ScriptGetVar(ctx);
    RankingsMachine_InitFieldTask(ctx->taskManager, unk0);
    return TRUE;
}

BOOL ScrCmd_GetTimeOfDay(ScriptContext *ctx) { // 01B6
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Script_GetTimeOfDay(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Random(ScriptContext *ctx) { // 01B7
    u16 *var = ScriptGetVarPointer(ctx);
    u16 range = ScriptGetVar(ctx);
    *var = LCRandom() % range;
    return TRUE;
}

BOOL ScrCmd_DummyRandom(ScriptContext *ctx) { // 01B8
    u16 *var = ScriptGetVarPointer(ctx);
    u16 range = ScriptGetVar(ctx);
    *var = LCRandom() % range;
    return TRUE;
}

BOOL ScrCmd_CheckPokemonSizeRecord(ScriptContext *ctx) { // 01C1
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    u16 partyPosition = ScriptGetVar(ctx);
    *var = Field_CheckPokemonSizeRecord(fieldSystem, partyPosition);
    return FALSE;
}

BOOL ScrCmd_SetPokemonSizeRecord(ScriptContext *ctx) { // 01C2
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 partyPosition = ScriptGetVar(ctx);
    Field_SetPokemonSizeRecord(fieldSystem, partyPosition);
    return FALSE;
}

BOOL ScrCmd_BufferPartyPokemonSize(ScriptContext *ctx) { // 01C3
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 intStrBuffer = ScriptGetVar(ctx);
    u16 decimalStrBuffer = ScriptGetVar(ctx);
    u16 partyPosition = ScriptGetVar(ctx);
    Field_BufferPartyPokemonSize(fieldSystem, intStrBuffer, decimalStrBuffer, partyPosition);
    return FALSE;
}

BOOL ScrCmd_BufferPokemonRecordSize(ScriptContext *ctx) { // 01C4
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 intStrBuffer = ScriptGetVar(ctx);
    u16 decimalStrBuffer = ScriptGetVar(ctx);
    u16 species = ScriptGetVar(ctx);
    Field_BufferPokemonRecordSize(fieldSystem, intStrBuffer, decimalStrBuffer, species);
    return FALSE;
}

BOOL ScrCmd_InitPokemonRecordSize(ScriptContext *ctx) { // 01C5
    SaveVarsFlags *state = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    SystemVars_SetSizeContestRecord(state, 33280); // todo: what constant is this
    return FALSE;
}

BOOL ScrCmd_Unk01CC(ScriptContext *ctx) { // 01CC
    FieldSystem *fieldSystem = ctx->fieldSystem;
    SaveVarsFlags *state = Save_VarsFlags_Get(fieldSystem->saveData);
    sub_0205F2D4(state, 1); // set flag
    struct Journal *journal = SaveData_GetJournal(fieldSystem->saveData);
    struct JournalEntry *unk1 = Journal_GetSavedPage(journal, 1);
    fieldSystem->journalEntry = unk1;
    sub_02048C58(fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk01CD(ScriptContext *ctx) { // 01CD
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptGetVar(ctx);
    u16 unk4 = ScriptGetVar(ctx);
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR); // todo: identify this
    u32 unk5;                                                                            // this will literally always be 1... GF why?
    switch (unk0 - 16) {
    case 0:
        unk5 = 1;
        *miscDataPtr = JournalEntry_CreateEventGameCorner(4);
        break;
    case 1:
        unk5 = 1;
        *miscDataPtr = JournalEntry_CreateEventSafariGame(4);
        break;
    case 2:
        unk5 = 1;
        *miscDataPtr = JournalEntry_CreateEventObtainedItem(unk1, 4);
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        unk5 = 1;
        *miscDataPtr = JournalEntry_CreateEventUsedMove(unk0 - 19, unk1, 4);
        break;
    default:
        return TRUE;
    }
    JournalEntry_SaveData(ctx->fieldSystem->journalEntry, *miscDataPtr, unk5);
    return TRUE;
}

BOOL ScrCmd_Unk01CE(ScriptContext *ctx) { // 01CE
    return FALSE;
}

BOOL ScrCmd_Unk01D2(ScriptContext *ctx) { // 01D2
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    sub_020271A4(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_Unk01D3(ScriptContext *ctx) { // 01D3
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = FashionCase_CanFitAccessoryCount(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_Unk01D4(ScriptContext *ctx) { // 01D4
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = unk1 <= FashionCase_GetAccessoryCount(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0);
    return FALSE;
}

BOOL ScrCmd_Unk01D5(ScriptContext *ctx) { // 01D5
    u16 unk0 = ScriptGetVar(ctx);
    FashionCase_AddBackdrop(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0);
    return FALSE;
}

BOOL ScrCmd_Unk01D6(ScriptContext *ctx) { // 01D6
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = FashionCase_HasBackdrop(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0);
    return FALSE;
}

BOOL ScrCmd_CheckSinnohDexComplete(ScriptContext *ctx) { // 01E8
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = FALSE;
    if (Pokedex_SinnohDexIsComplete(pokedex) == TRUE) {
        *var = TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_CheckNationalDexComplete(ScriptContext *ctx) { // 01E9
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = FALSE;
    if (Pokedex_NationalDexIsComplete(pokedex) == TRUE) {
        *var = TRUE;
    }
    return FALSE;
}

BOOL ScrCmd_RegisterSinnohPokedex(ScriptContext *ctx) { // 01EA
    PokedexAppData **pokedexAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *pokedexAppData = FieldSystem_ShowDiploma(ctx->fieldSystem, HEAP_ID_32, FALSE);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_RegisterNationalPokedex(ScriptContext *ctx) { // 01EB
    PokedexAppData **pokedexAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    *pokedexAppData = FieldSystem_ShowDiploma(ctx->fieldSystem, HEAP_ID_32, TRUE);
    SetupNativeScript(ctx, sub_0203BB90);
    return TRUE;
}

BOOL ScrCmd_Unk01EC(ScriptContext *ctx) { // 01EC
    TrophyGarden_AddNewMon(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_Unk01ED(ScriptContext *ctx) { // 01ED
    u16 *var = ScriptGetVarPointer(ctx);
    *var = TrophyGarden_GetSlot1Species(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_Unk01EF(ScriptContext *ctx) { // 01EF
    ScriptGetVarPointer(ctx);
    return FALSE;
}

BOOL ScrCmd_IncrementGameStat(ScriptContext *ctx) { // 01E5
    u16 stat = ScriptReadHalfword(ctx);
    GameStats *gameStats = Save_GameStats_Get(ctx->fieldSystem->saveData);
    GameStats_Inc(gameStats, stat);
    return FALSE;
}

BOOL ScrCmd_GetGameStat(ScriptContext *ctx) { // 01E6
    u16 stat = ScriptReadHalfword(ctx);
    u16 statHighVarNo = ScriptReadHalfword(ctx);
    u16 statLowVarNo = ScriptReadHalfword(ctx);
    u16 *statHighVar = GetVarPointer(ctx->fieldSystem, statHighVarNo);
    u16 *statLowVar = GetVarPointer(ctx->fieldSystem, statLowVarNo);
    u32 statVal = GameStats_GetCapped(Save_GameStats_Get(ctx->fieldSystem->saveData), stat);
    *statHighVar = (u16)((statVal & 0xFFFF0000) >> 16);
    *statLowVar = (u16)statVal;
    return FALSE;
}

BOOL ScrCmd_SetGameStat(ScriptContext *ctx) { // 01E7
    u16 stat = ScriptReadHalfword(ctx);
    u16 valueHigh = ScriptReadHalfword(ctx);
    u16 valueLow = ScriptReadHalfword(ctx);
    u8 action = ScriptReadByte(ctx);

    u32 value = ((valueHigh << 16) | valueLow);
    switch (action) {
    case 0: // add
        GameStats_Add(Save_GameStats_Get(ctx->fieldSystem->saveData), stat, value);
        break;
    case 1: // direct set
        GameStats_SetCapped(Save_GameStats_Get(ctx->fieldSystem->saveData), stat, value);
        break;
    case 2: // set if higher
        GameStats_UpdateBounded(Save_GameStats_Get(ctx->fieldSystem->saveData), stat, value);
        break;
    }
    return FALSE;
}

BOOL ScrCmd_EnableDisableSafariZone(ScriptContext *ctx) { // 0202
    LocalFieldData *localFieldData = Save_LocalFieldData_Get(ctx->fieldSystem->saveData);
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    SafariZone *safariZone = Save_SafariZone_Get(ctx->fieldSystem->saveData);
    u8 action = ScriptReadByte(ctx);
    u16 *safariBalls = LocalFieldData_GetSafariBallsCounter(localFieldData);
    u16 *safariSteps = LocalFieldData_GetSafariStepsCounter(localFieldData);
    switch (action) {
    case 0: // enable
        Save_VarsFlags_SetSafariSysFlag(varsFlags);
        TVBroadcast_ResetSafariGameData(safariZone);
        *safariBalls = 30;
        *safariSteps = 0;
        break;
    case 1: // disable
        Save_VarsFlags_ClearSafariSysFlag(varsFlags);
        TVSegment_Save_SafariGameSpecialNewsBulletin(ctx->fieldSystem);
        JournalEntry_SaveData(ctx->fieldSystem->journalEntry, JournalEntry_CreateEventSafariGame(4), 1);
        *safariBalls = 0;
        *safariSteps = 0;
        break;
    }
    return FALSE;
}

BOOL ScrCmd_UseGreatMarshBinoculars(ScriptContext *ctx) { // 0206
    CallTask_UseGreatMarshBinoculars(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_SpearPillarSequence(ScriptContext *ctx) { // 020D
    u8 operation = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SpearPillarSequence(ctx->fieldSystem, operation);
    return TRUE;
}

BOOL ScrCmd_KeepSafariTrain(ScriptContext *ctx) { // 020E
    KeepSafariTrain(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_MoveSafariTrain(ScriptContext *ctx) { // 020F
    u16 *var = ScriptGetVarPointer(ctx);
    u16 type = ScriptReadHalfword(ctx);
    Sound_SetSceneAndPlayBGM(65, SEQ_PV001, 0);
    GreatMarshTram_MoveToLocation(ctx->fieldSystem, *var, type);
    return TRUE;
}

BOOL ScrCmd_CheckSafariTrainPosition(ScriptContext *ctx) { // 0210
    u16 position = ScriptReadHalfword(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = GreatMarshTram_CheckLocation(ctx->fieldSystem, position);
    return FALSE;
}

BOOL ScrCmd_IgnoreHeights(ScriptContext *ctx) { // 0211
    u8 flag = ScriptReadByte(ctx);
    PlayerAvatar_ToggleAutomaticHeightUpdating(ctx->fieldSystem->playerAvatar, flag);
    return TRUE;
}

BOOL ScrCmd_GetSpiritombTalkCounter(ScriptContext *ctx) { // 0214
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Save_VarsFlags_GetSpiritombTalkCounter(varsFlags);
    return FALSE;
}

BOOL ScrCmd_Unk0218(ScriptContext *ctx) { // 0218
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *speciesVar = ScriptGetVarPointer(ctx);
    s32 sinnohSeen = Pokedex_CountSinnohDexSeen(pokedex);
    u16 randomSeenCount = LCRandom() % sinnohSeen;
    *speciesVar = SPECIES_PIKACHU;
    u16 i = SPECIES_BULBASAUR;
    u16 speciesIndex = 0;
    while (i <= NATIONAL_DEX_COUNT) { // can't do for loop - needed for matching
        if (Pokedex_CheckMonSeenFlag(pokedex, i) == TRUE && SpeciesToSinnohDexNo(i) != 0) {
            if (speciesIndex == randomSeenCount) {
                *speciesVar = i;
                break;
            }
            speciesIndex++;
        }
        i++;
    }
    return FALSE;
}

BOOL ScrCmd_Unk0219(ScriptContext *ctx) { // 0219
    u16 unk0 = ScriptGetVar(ctx);
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    SystemVars_SetNewsPressDeadline(varsFlags, unk0);
    return FALSE;
}

BOOL ScrCmd_Unk021A(ScriptContext *ctx) { // 021A
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetNewsPressDeadline(Save_VarsFlags_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_Unk021B(ScriptContext *ctx) { // 021B
    sub_0202AA00(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_CreateRoamer(ScriptContext *ctx) { // 021C
    u8 roamer = ScriptReadByte(ctx);
    Save_CreateRoamerByID(ctx->fieldSystem->saveData, roamer);
    return FALSE;
}

BOOL ScrCmd_NPCTradeInit(ScriptContext *ctx) { // 0226
    NPCTradeAppData **tradeAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u8 tradeId = ScriptReadByte(ctx);
    *tradeAppData = NPCTradeApp_Init(HEAP_ID_FIELD, tradeId);
    return FALSE;
}

BOOL ScrCmd_NPCTradeGetOfferedSpecies(ScriptContext *ctx) { // 0227
    NPCTradeAppData **tradeData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = NPCTradeApp_GetOfferedSpecies(*tradeData);
    return FALSE;
}

BOOL ScrCmd_NPCTradeGetRequestedSpecies(ScriptContext *ctx) { // 0228
    NPCTradeAppData **tradeData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = NPCTradeApp_GetRequestedSpecies(*tradeData);
    return FALSE;
}

BOOL ScrCmd_NPCTradeExecute(ScriptContext *ctx) { // 0229
    NPCTradeAppData **tradeData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 partyPosition = ScriptGetVar(ctx);
    CallTask_NPCTrade(ctx->taskManager, *tradeData, partyPosition, HEAP_ID_FIELD);
    return TRUE;
}

BOOL ScrCmd_NPCTradeEnd(ScriptContext *ctx) { // 022A
    NPCTradeAppData **tradeData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    NPCTradeApp_Delete(*tradeData);
    return FALSE;
}

BOOL ScrCmd_UnlockForeignEntries(ScriptContext *ctx) { // 022B
    Pokedex_SetForeignEntriesFlag(Save_Pokedex_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_UnlockGenderEntries(ScriptContext *ctx) { // 022C
    Pokedex_SetGenderEntriesFlag(Save_Pokedex_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_NationalDex(ScriptContext *ctx) { // 022D
    u8 action = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = 0;
    if (action == 1) {
        Pokedex_SetNatDexFlag(Save_Pokedex_Get(ctx->fieldSystem->saveData));
        PlayerProfile_SetNatDexFlag(Save_PlayerData_GetProfile(ctx->fieldSystem->saveData));
    } else if (action == 2) {
        *var = Pokedex_GetNatDexFlag(Save_Pokedex_Get(ctx->fieldSystem->saveData));
    } else {
        GF_ASSERT(FALSE);
    }
    return FALSE;
}

BOOL ScrCmd_GetTotalPokemonEVs(ScriptContext *ctx) { // 0233
    u16 *var = ScriptGetVarPointer(ctx);
    u16 partyPosition = ScriptGetVar(ctx);
    Pokemon *mon = Party_GetMonByIndex(SaveArray_Party_Get(ctx->fieldSystem->saveData), partyPosition);

    u32 hpEv = GetMonData(mon, MON_DATA_HP_EV, NULL);
    u32 atkEv = GetMonData(mon, MON_DATA_ATK_EV, NULL);
    u32 defEv = GetMonData(mon, MON_DATA_DEF_EV, NULL);
    u32 speedEv = GetMonData(mon, MON_DATA_SPEED_EV, NULL);
    u32 spAtkEv = GetMonData(mon, MON_DATA_SPATK_EV, NULL);
    u32 spDefEv = GetMonData(mon, MON_DATA_SPDEF_EV, NULL);

    *var = hpEv + atkEv + defEv + speedEv + spAtkEv + spDefEv;
    return FALSE;
}

BOOL ScrCmd_GetDayOfWeek(ScriptContext *ctx) { // 0234
    u16 *var = ScriptGetVarPointer(ctx);
    RTCDate date;
    GF_RTC_CopyDate(&date);
    *var = date.week;
    return FALSE;
}

BOOL ScrCmd_Unk0239(ScriptContext *ctx) { // 0239
    u16 *var = ScriptGetVarPointer(ctx);
    OpenBattleRegulationMenu(ctx->taskManager, var);
    return TRUE;
}

BOOL ScrCmd_GetPokemonFootprint(ScriptContext *ctx) { // 023A
    u16 *var = ScriptGetVarPointer(ctx);
    u16 *var2 = ScriptGetVarPointer(ctx);
    u16 partyPosition = ScriptGetVar(ctx);
    Pokemon *mon = Party_GetMonByIndex(SaveArray_Party_Get(ctx->fieldSystem->saveData), partyPosition);
    u16 species = GetMonData(mon, MON_DATA_SPECIES, NULL);
    *var = FootprintType_SpeciesHasPrint(species);
    *var2 = FootprintType_GetTypeFromSpecies(species);
    return FALSE;
}

BOOL ScrCmd_PokecenterHealAnimation(ScriptContext *ctx) { // 023B
    u16 balls = ScriptGetVar(ctx);
    CallTask_PokecenterAnimation(ctx->fieldSystem, balls);
    return TRUE;
}

BOOL ScrCmd_ElevatorAnimation(ScriptContext *ctx) { // 023C
    u16 direction = ScriptGetVar(ctx);
    u16 length = ScriptGetVar(ctx);
    FieldSystem_PlayElevatorAnimation(ctx->fieldSystem, direction, length);
    return TRUE;
}

BOOL ScrCmd_ShipAnimation(ScriptContext *ctx) { // 023D
    u8 shipDirection = ScriptReadByte(ctx);
    u8 playerOrientation = ScriptReadByte(ctx);
    u16 destId = ScriptReadHalfword(ctx);
    u16 destX = ScriptReadHalfword(ctx);
    u16 destZ = ScriptReadHalfword(ctx);

    FieldSystem_PlayBoatCutscene(ctx->fieldSystem, shipDirection, playerOrientation, destId, destX, destZ);
    return TRUE;
}

BOOL ScrCmd_GetGameVersion(ScriptContext *ctx) { // 0246
    u16 *var = ScriptGetVarPointer(ctx);
    *var = GAME_VERSION;
    return FALSE;
}

BOOL ScrCmd_GiveWallpaper(ScriptContext *ctx) { // 0249 - used for easy chat unlock, todo: find better name
    FieldSystem *fieldSystem = ctx->fieldSystem;
    PlayerProfile *playerProfile = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(fieldSystem));
    u16 *var = ScriptGetVarPointer(ctx);
    PCStorage *pcStorage = SaveArray_PCStorage_Get(fieldSystem->saveData);
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 unk2 = ScriptGetVar(ctx);
    u16 unk3 = ScriptGetVar(ctx);

    s32 wallpaperId = ov06_0224D14C(playerProfile, unk0, unk1, unk2, unk3);
    if (wallpaperId == -1 || wallpaperId > 7) {
        *var = 0xFF;
        return FALSE;
    } else {
        if (PCStorage_IsBonusWallpaperUnlocked(pcStorage, wallpaperId)) {
            *var = 0;
        } else {
            PCStorage_UnlockBonusWallpaper(pcStorage, wallpaperId);
            *var = wallpaperId + 1;
        }
    }
    return FALSE;
}

BOOL ScrCmd_Unk024A(ScriptContext *ctx) { // 024A
    SaveData *saveData = ctx->fieldSystem->saveData;
    u16 *var = ScriptGetVarPointer(ctx);

    *var = UndergroundRecord_GetCapturedFlagCount(SaveData_GetUndergroundRecord(saveData));
    return FALSE;
}

BOOL ScrCmd_Unk024B(ScriptContext *ctx) { // 024B - todo: PreparePCAnimation?
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 unk0 = ScriptReadByte(ctx);
    ov06_0224C678(fieldSystem, unk0);
    return FALSE;
}

BOOL ScrCmd_Unk024C(ScriptContext *ctx) { // 024C - todo: OpenPCAnimation?
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 unk0 = ScriptReadByte(ctx);
    ov06_0224C6E8(fieldSystem, unk0);
    return FALSE;
}

BOOL ScrCmd_Unk024D(ScriptContext *ctx) { // 024D - todo: ClosePCAnimation?
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u8 unk0 = ScriptReadByte(ctx);
    ov06_0224C6F4(fieldSystem, unk0);
    return FALSE;
}

static void Script_SetMonSeenFlagBySpecies(FieldSystem *fieldSystem, u16 species) {
    Pokedex *pokedex = Save_Pokedex_Get(fieldSystem->saveData);
    Pokemon *mon = AllocMonZeroed(HEAP_ID_32);
    ZeroMonData(mon);
    CreateMon(mon, species, 50, 32, FALSE, 0, OT_ID_PLAYER_ID, 0);
    Pokedex_SetMonSeenFlag(pokedex, mon);
    Heap_Free(mon);
}

BOOL ScrCmd_CountPCFreeSpace(ScriptContext *ctx) { // 0252
    u16 *var = ScriptGetVarPointer(ctx);
    u16 count = PCStorage_CountMonsAndEggsInAllBoxes(SaveArray_PCStorage_Get(ctx->fieldSystem->saveData));
    *var = MONS_PER_BOX * NUM_BOXES - count;
    return FALSE;
}

BOOL ScrCmd_Unk0258(ScriptContext *ctx) { // 0258 - to do with player state types
    u32 *playerState = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_UNKNOWN_22);
    *playerState = PLAYER_STATE_WALKING;
    *playerState = ov05_021E7184(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk0259(ScriptContext *ctx) { // 0259
    u32 *playerState = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_UNKNOWN_22);
    ov05_021E71E8(*playerState);
    return TRUE;
}

BOOL ScrCmd_Unk025A(ScriptContext *ctx) { // 025A
    u16 unk0 = ScriptGetVar(ctx);
    FieldSystem_PlayHealingAnimation_HallOfFame(ctx->fieldSystem, unk0);
    return TRUE;
}

BOOL ScrCmd_Unk025B(ScriptContext *ctx) { // 025B
    sub_0206486C(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk025C(ScriptContext *ctx) { // 025C
    PlatformLift_Trigger(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk025D(ScriptContext *ctx) { // 025D
    u16 *var = ScriptGetVarPointer(ctx);
    if (PlatformLift_WasNotUsedWhenEnteredMap(ctx->fieldSystem)) {
        *var = TRUE;
    } else {
        *var = FALSE;
    }
    return FALSE;
}

BOOL ScrCmd_Unk025E(ScriptContext *ctx) { // 025E
    LakeGuardianContainmentUnit_InitAnimations(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk025F(ScriptContext *ctx) { // 025F
    LakeGuardianContainmentUnit_Deactivate(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_AddSpecialGameStat(ScriptContext *ctx) { // 0260
    u16 statNumber = ScriptReadHalfword(ctx);
    GameStats_AddSpecial(Save_GameStats_Get(ctx->fieldSystem->saveData), statNumber);
    return FALSE;
}

BOOL ScrCmd_CheckPokemonInParty(ScriptContext *ctx) { // 0262
    u16 species = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Party_HasMon(SaveArray_Party_Get(ctx->fieldSystem->saveData), species);
    return TRUE;
}

BOOL ScrCmd_SetDeoxysForm(ScriptContext *ctx) { // 0263
    u16 form = ScriptGetVar(ctx);
    Party *playerParty = SaveArray_Party_Get(ctx->fieldSystem->saveData);
    s32 partyCount = Party_GetCount(playerParty);
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);

    for (s32 i = 0; i < partyCount; i++) {
        Pokemon *mon = Party_GetMonByIndex(playerParty, i);
        if (GetMonData(mon, MON_DATA_SPECIES, NULL) == SPECIES_DEOXYS) {
            SetMonData(mon, MON_DATA_FORM, &form);
            CalcMonLevelAndStats(mon);
            Pokedex_SetMonCaughtFlag(pokedex, mon);
        }
    }
    return TRUE;
}

#ifdef NONMATCHING
BOOL ScrCmd_CheckBurmyForms(ScriptContext *ctx) { // 0264
    u16 *var = ScriptGetVarPointer(ctx);
    Party *playerParty = SaveArray_Party_Get(ctx->fieldSystem->saveData);
    s32 partyCount = Party_GetCount(playerParty);

    u32 unk0[PARTY_SIZE];
    memcpy(unk0, UNK_020F34FC, sizeof(unk0));

    u32 unk1 = 0;
    for (s32 i = 0; i < partyCount; i++) {
        s32 j;
        BOOL hasMultiple;
        Pokemon *mon = Party_GetMonByIndex(playerParty, i);
        u32 species = GetMonData(mon, MON_DATA_SPECIES, NULL);
        u32 form = GetMonData(mon, MON_DATA_FORM, NULL);
        if (species == SPECIES_BURMY) {
            hasMultiple = FALSE;
            unk0[i] = form;
            for (j = 0; j < i; j++) {
                if (unk0[j] == form) {
                    hasMultiple = TRUE;
                }
            }
            if (!hasMultiple) {
                unk1++;
            }
        }
    }
    *var = unk1;
    return TRUE;
}
#else
// clang-format off
asm BOOL ScrCmd_CheckBurmyForms(ScriptContext *ctx) {
    push {r3-r7, lr}
    sub sp, #0x30
    add r4, r0, #0x0
    bl ScriptReadHalfword
    add r1, r0, #0x0
    add r0, r4, #0x0
    add r0, #0x80
    ldr r0, [r0, #0x0]
    bl GetVarPointer
    add r4, #0x80
    str r0, [sp, #0x0]
    ldr r0, [r4, #0x0]
    ldr r0, [r0, #0xc]
    bl SaveArray_Party_Get
    str r0, [sp, #0xc]
    bl Party_GetCount
    add r2, sp, #0x18
    mov r4, #0x0
    ldr r3, =UNK_020F34FC
    str r0, [sp, #0x8]
    add r7, r2, #0x0
    ldmia r3!, {r0-r1}
    stmia r2!, {r0-r1}
    ldmia r3!, {r0-r1}
    stmia r2!, {r0-r1}
    ldmia r3!, {r0-r1}
    stmia r2!, {r0-r1}
    ldr r0, [sp, #0x8]
    str r4, [sp, #0x4]
    cmp r0, #0x0
    ble _0203EFFC
    mov r5, #0x1
    str r7, [sp, #0x14]
_0203EFA2:
    ldr r0, [sp, #0xc]
    add r1, r4, #0x0
    bl Party_GetMonByIndex
    add r6, r0, #0x0
    mov r1, #0x5
    mov r2, #0x0
    bl GetMonData
    str r0, [sp, #0x10]
    add r0, r6, #0x0
    mov r1, #0x70
    mov r2, #0x0
    bl GetMonData
    add r3, r0, #0x0
    mov r0, #0x67
    ldr r1, [sp, #0x10]
    lsl r0, r0, #0x2
    cmp r1, r0
    bne _0203EFF2
    mov r2, #0x0
    add r1, r2, #0x0
    str r3, [r7, #0x0]
    cmp r4, #0x0
    ble _0203EFE8
    ldr r6, [sp, #0x14]
_0203EFD8:
    ldr r0, [r6, #0x0]
    cmp r3, r0
    bne _0203EFE0
    add r2, r5, #0x0
_0203EFE0:
    add r1, r1, #0x1
    add r6, r6, #0x4
    cmp r1, r4
    blt _0203EFD8
_0203EFE8:
    cmp r2, #0x0
    bne _0203EFF2
    ldr r0, [sp, #0x4]
    add r0, r0, #0x1
    str r0, [sp, #0x4]
_0203EFF2:
    ldr r0, [sp, #0x8]
    add r4, r4, #0x1
    add r7, r7, #0x4
    cmp r4, r0
    blt _0203EFA2
_0203EFFC:
    ldr r1, [sp, #0x4]
    ldr r0, [sp, #0x0]
    strh r1, [r0, #0x0]
    mov r0, #0x1
    add sp, #0x30
    pop {r3-r7, pc}
}
// clang-format on
#endif

BOOL ScrCmd_Unk0265(ScriptContext *ctx) { // 0265
    sub_0205F1C4(Save_VarsFlags_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_Unk0266(ScriptContext *ctx) { // 0266
    sub_0205F1D4(Save_VarsFlags_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_SlotMachine(ScriptContext *ctx) { // 0267
    u16 unk0 = ScriptGetVar(ctx);
    sub_020389CC(ctx->fieldSystem->task, unk0);
    return TRUE;
}

BOOL ScrCmd_GetHour(ScriptContext *ctx) { // 0268
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Script_GetHour(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_ShakeEvent(ScriptContext *ctx) { // 0269
    u16 eventId = ScriptGetVar(ctx);
    u16 count = ScriptGetVar(ctx);
    u16 frames = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    LocalMapObject *mapObject = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    GF_ASSERT(mapObject != NULL);
    MapObject_Shake(ctx->taskManager, mapObject, count, frames, x, y);
    return TRUE;
}

BOOL ScrCmd_BlinkEvent(ScriptContext *ctx) { // 026A
    u16 eventId = ScriptGetVar(ctx);
    u16 count = ScriptGetVar(ctx);
    u16 frames = ScriptGetVar(ctx);
    LocalMapObject *mapObject = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, eventId);
    GF_ASSERT(mapObject != NULL);
    MapObject_Flicker(ctx->taskManager, mapObject, count, frames);
    return TRUE;
}

BOOL ScrCmd_CheckRegis(ScriptContext *ctx) { // 026B
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Save_PlayerHasAllRegisInParty(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_Unk026C(ScriptContext *ctx) { // 026C
    u16 *var = ScriptGetVarPointer(ctx);
    FashionCase *fashionCase = Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData));
    s32 i;
    u32 k;
    s32 n = 0;
    u16 unk0[16];
    for (i = 0; i < 16; i++) {
        if (FashionCase_CanFitAccessoryCount(fashionCase, i + 34, 1) == TRUE) {
            unk0[i] = 1;
            n++;
        }
    }
    if (n == 0) {
        *var = -1;
        return FALSE;
    }
    k = LCRandom() % n;
    for (i = 0; i < 16; i++) {
        if (unk0[i] == 1) {
            if (k == 0) {
                break;
            }
            k--;
        }
    }
    GF_ASSERT(i < 16);
    *var = i + 34;
    return FALSE;
}

BOOL ScrCmd_CheckGBACartridge(ScriptContext *ctx) { // 026E
    u16 *var = ScriptGetVarPointer(ctx);
    *var = gSystem.gbaCartId;
    return TRUE;
}

BOOL ScrCmd_ResetSpiritombTalkCounter(ScriptContext *ctx) { // 026F
    Save_VarsFlags_SetSpiritombTalkCounter(Save_VarsFlags_Get(ctx->fieldSystem->saveData), 0);
    return FALSE;
}

BOOL ScrCmd_Unk0270(ScriptContext *ctx) { // 0270 - todo: SetMatrixAlternativeMap
    u16 alternativeId = ScriptGetVar(ctx);
    u8 status = ScriptReadByte(ctx);
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);

    if (status) {
        SystemVars_SetHiddenLocationMagic(varsFlags, alternativeId);
    } else {
        sub_0205F50C(varsFlags, alternativeId);
    }
    return FALSE;
}

BOOL ScrCmd_BufferContestBackgroundName(ScriptContext *ctx) { // 0273
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u8 bufferId = ScriptReadByte(ctx);
    u16 backgroundId = ScriptGetVar(ctx);
    BufferContestBackgroundName(*messageFormat, bufferId, backgroundId);
    return TRUE;
}

BOOL ScrCmd_Unk0275(ScriptContext *ctx) { // 0275
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    if (SystemVars_GetConsecutiveBonusRoundWins(varsFlags) >= 10) {
        *var = 1;
    } else {
        *var = 0;
    }
    return FALSE;
}

BOOL ScrCmd_Unk0277(ScriptContext *ctx) { // 0277
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetDailyRandomLevel(Save_VarsFlags_Get(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_Unk0279(ScriptContext *ctx) { // 0279
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    FashionCase_RemoveAccessory(Save_FashionData_GetFashionCase(Save_FashionData_Get(ctx->fieldSystem->saveData)), unk0, unk1);
    return FALSE;
}

BOOL ScrCmd_UseSunyshoreBinoculars(ScriptContext *ctx) { // 027A
    CallTask_UseSunyshoreBinoculars(ctx->fieldSystem);
    return TRUE;
}

BOOL ScrCmd_Unk027B(ScriptContext *ctx) { // 027B
    SystemVars_InitDailyRandomLevel(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_BufferRandomTrendySaying(ScriptContext *ctx) { // 027D
    u16 *var = ScriptGetVarPointer(ctx);
    u16 fieldId = ScriptGetVar(ctx);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u32 trendy = Save_EasyChat_SetRandomTrendySaying(Save_EasyChat_Get(ctx->fieldSystem->saveData));
    if (trendy == 32) {
        *var = -1;
        return FALSE;
    }
    *var = trendy;
    BufferECWord(*messageFormat, fieldId, TrendyWordIdxToECWord(trendy));
    return FALSE;
}

BOOL ScrCmd_Unk027F(ScriptContext *ctx) { // 027F
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Save_EasyChat_TrendySayingsUnlockedAllCheck(Save_EasyChat_Get(ctx->fieldSystem->saveData)) == TRUE;
    return FALSE;
}

BOOL ScrCmd_Unk027E(ScriptContext *ctx) { // 027E
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetDepartmentStoreBuyCount(varsFlags) >= 5;
    return FALSE;
}

BOOL ScrCmd_CheckBirthday(ScriptContext *ctx) { // 0282
    u16 *var = ScriptGetVarPointer(ctx);
    FieldSystem *fieldSystem = ctx->fieldSystem;
    SaveSysInfo *sysInfo = Save_SysInfo_Get(ctx->fieldSystem->saveData);
    if (Save_SysInfo_GetBirthMonth(sysInfo) == Script_GetMonth(fieldSystem) && Save_SysInfo_GetBirthDay(sysInfo) == Script_GetDay(fieldSystem)) {
        *var = TRUE;
    } else {
        *var = FALSE;
    }
    return FALSE;
}

BOOL ScrCmd_CountSeenUnown(ScriptContext *ctx) { // 0284
    Pokedex *pokedex = Save_Pokedex_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = Pokedex_CountSeenUnown(pokedex);
    return FALSE;
}

BOOL ScrCmd_Unk0285(ScriptContext *ctx) { // 0285
    u16 unk0 = ScriptGetVar(ctx);
    u16 unk1 = ScriptGetVar(ctx);
    u16 x = ctx->fieldSystem->location->x;
    u16 y = ctx->fieldSystem->location->y;

    u16 unk2 = 0;
    if (unk0 >= 3) {
        unk2 = 270;
    } else if (unk1 >= 30) {
        unk2 = 268;
    } else if (LCRandom() % 100 < 25) {
        unk2 = 269;
    } else {
        unk2 = LCRandom() % 6;
        unk2 = UNK_020F3538[unk2 + (unk0 * 6)];
    }

    u8 unk3;
    if (x == 11) {
        if (y == 1) {
            unk3 = 0;
        } else if (y == 20) {
            unk3 = 2;
        } else {
            unk3 = 5;
        }
    } else {
        if (x == 20) {
            unk3 = 1;
        } else {
            unk3 = 3;
        }
    }

    for (u8 i = 0; i < 4; i++) {
        if (i == unk3) {
            continue;
        }

        MapHeaderData_SetWarpEventDestHeaderID(ctx->fieldSystem, i, unk2);
    }
    return FALSE;
}

BOOL ScrCmd_Unk0286(ScriptContext *ctx) { // 0286
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = sub_0205F720(varsFlags);
    return FALSE;
}

BOOL ScrCmd_Unk0287(ScriptContext *ctx) { // 0287
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetUndergroundFossilsUnearthed(varsFlags);
    return FALSE;
}

BOOL ScrCmd_Unk0288(ScriptContext *ctx) { // 0288
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetUndergroundTrapsSet(varsFlags);
    return FALSE;
}

BOOL ScrCmd_Unk0289(ScriptContext *ctx) { // 0289
    u16 *var = ScriptGetVarPointer(ctx);
    u8 bytes[5];

    for (s32 i = 0; i < 5; i++) {
        bytes[i] = ScriptReadByte(ctx);
    }
    u8 unk0 = ScriptReadByte(ctx);
    Poffin *poffin = Poffin_New(HEAP_ID_4);
    u32 unk1 = Poffin_MakePoffin(poffin, bytes, unk0, 0);
    SavePoffinData *poffinSave = Save_PoffinData_Get(ctx->fieldSystem->saveData);
    u16 unk2 = PoffinCase_AddPoffin(poffinSave, poffin);
    Heap_Free(poffin);

    if (unk2 == 0xFFFF) {
        *var = -1;
    } else {
        *var = unk1;
    }
    return FALSE;
}

BOOL ScrCmd_Unk028A(ScriptContext *ctx) { // 028A
    u16 *var = ScriptGetVarPointer(ctx);
    if (PoffinCase_GetEmptySlot(Save_PoffinData_Get(ctx->fieldSystem->saveData)) == 0xFFFF) {
        *var = 0;
    } else {
        *var = 1;
    }
    return FALSE;
}

BOOL ScrCmd_CheckEventValidity(ScriptContext *ctx) { // 028B
    u8 eventId = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    GF_ASSERT(eventId <= 3);
    *var = SystemVars_CheckDistributionEvent(varsFlags, eventId);
    return FALSE;
}

BOOL ScrCmd_Unk028F(ScriptContext *ctx) { // 028F
    u16 *var = ScriptGetVarPointer(ctx);
    s32 loadResult;
    HallOfFame *hallOfFame = LoadHallOfFame(ctx->fieldSystem->saveData, HEAP_ID_32, &loadResult);
    if (loadResult == 0) {
        *var = 0;
        Heap_Free(hallOfFame);
        return TRUE;
    } else if (loadResult == 1) {
        *var = Save_HOF_TranslateRecordIdx(hallOfFame, 0);
        Heap_Free(hallOfFame);
        return TRUE;
    } else if (loadResult == 2) {
        *var = 0;
        Heap_Free(hallOfFame);
        return TRUE;
    }
    *var = 0;
    return TRUE;
}

BOOL ScrCmd_Unk0290(ScriptContext *ctx) { // 0290
    u16 unk0 = ScriptGetVar(ctx);
    void **runningAppData = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA); // todo: find out what this is
    *runningAppData = FieldSystem_OpenPartyMenu_SelectForDaycare(HEAP_ID_32, ctx->fieldSystem, unk0);
    SetupNativeScript(ctx, sub_0203BC04);
    return TRUE;
}

BOOL ScrCmd_Unk0291(ScriptContext *ctx) { // 0291
    u16 *var1 = ScriptGetVarPointer(ctx);
    u16 *var2 = ScriptGetVarPointer(ctx);
    PartyMenuAppData **partyMenu = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_RUNNING_APP_DATA);
    GF_ASSERT(*partyMenu != NULL);
    *var1 = PartyMenu_GetSelectedSlot(*partyMenu);
    if (*var1 == 7) {
        *var1 = 255;
    }
    *var2 = PartyMenu_GetMenuSelectionResult(*partyMenu);
    *var2 = (*var2 == TRUE);
    Heap_Free(*partyMenu);
    *partyMenu = NULL;
    return FALSE;
}

BOOL ScrCmd_Unk0292(ScriptContext *ctx) { // 0292
    u8 limit = ScriptReadByte(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    if (limit > 100) {
        limit = 100;
    }
    u16 rnd = LCRandom() % 101;
    *var = (rnd <= limit);
    return FALSE;
}

BOOL ScrCmd_Unk029E(ScriptContext *ctx) { // 029E
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    FieldSystem *fieldSystem = ctx->fieldSystem;
    switch (unk0) {
    case 0:
        ov06_0224F12C(fieldSystem, var, 0, HEAP_ID_32);
        break;
    case 1:
        ov06_0224F12C(fieldSystem, var, 1, HEAP_ID_32);
        break;
    case 2:
        ov06_0224F12C(fieldSystem, var, 2, HEAP_ID_32);
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }
    return TRUE;
}

BOOL ScrCmd_Unk0293(ScriptContext *ctx) { // 0293
    SaveVarsFlags *varsFlags = Save_VarsFlags_Get(ctx->fieldSystem->saveData);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = SystemVars_GetUndergroundTalkCounter(varsFlags);
    return FALSE;
}

BOOL ScrCmd_ShakeCamera(ScriptContext *ctx) { // 029F
    u16 type = ScriptGetVar(ctx);
    if (type == 0) {
        ov06_02239944(ctx->fieldSystem->task);
    } else {
        ov06_02239AAC(ctx->fieldSystem->task);
    }
    return TRUE;
}

BOOL ScrCmd_Unk02A3(ScriptContext *ctx) { // 02A3
    u16 *var = ScriptGetVarPointer(ctx);
    *var = sub_0203384C(ctx->fieldSystem->saveData);
    return FALSE;
}

BOOL ScrCmd_Unk02A4(ScriptContext *ctx) { // 02A4
    u16 *var = ScriptGetVarPointer(ctx);
    *var = WiFiList_GetValidFriendsCount(SaveData_GetWiFiList(ctx->fieldSystem->saveData));
    return FALSE;
}

BOOL ScrCmd_Unk02A2(ScriptContext *ctx) { // 02A2
    u16 unk0 = ScriptGetVar(ctx);
    struct Underground *res = SaveData_GetUnderground(ctx->fieldSystem->saveData);
    u16 unk1 = unk0 + 0xFF79; // this is weird
    if (unk1 <= 1) {
        Underground_SetUnusedCollectedOrbFlag(res);
    }
    return FALSE;
}

BOOL ScrCmd_Unk02A7(ScriptContext *ctx) { // 02A7
    u16 unk0 = ScriptGetVar(ctx);
    u16 *var = ScriptGetVarPointer(ctx);
    *var = 0;
    if (unk0 >= 0x12A && unk0 <= 0x139) {
        *var = 1;
    }
    return FALSE;
}

BOOL ScrCmd_CompareMysteryGiftEasyChatInput(ScriptContext *ctx) { // 02AA
    u16 *var = ScriptGetVarPointer(ctx);
    u16 word0 = ScriptGetVar(ctx);
    u16 word1 = ScriptGetVar(ctx);
    u16 word2 = ScriptGetVar(ctx);
    u16 word3 = ScriptGetVar(ctx);
    MessageFormat *messageFormat = MessageFormat_New(HEAP_ID_32);
    MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_DIRECT, NARC_MSGDATA_MSG, NARC_msg_narc_0327_bin, HEAP_ID_32);
    BufferECWord(messageFormat, 0, word0);
    BufferECWord(messageFormat, 1, word1);
    BufferECWord(messageFormat, 2, word2);
    BufferECWord(messageFormat, 3, word3);
    String *userInput = ReadMsgData_ExpandPlaceholders(messageFormat, msgData, narc_0327_00001, HEAP_ID_32);
    String *targetString = NewString_ReadMsgData(msgData, narc_0327_00000);
    *var = String_Compare(userInput, targetString) == FALSE;
    String_Delete(userInput);
    String_Delete(targetString);
    DestroyMsgData(msgData);
    MessageFormat_Delete(messageFormat);
    return FALSE;
}

BOOL ScrCmd_ActivateMysteryGift(ScriptContext *ctx) { // 02AC
    Save_SysInfo_SetMysteryGiftActive(Save_SysInfo_Get(ctx->fieldSystem->saveData), TRUE);
    return FALSE;
}

BOOL ScrCmd_Unk02AF(ScriptContext *ctx) { // 02AF
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    MessageFormat **messageFormat = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    *var = UnionRoom_GetTrainerCasePlayerMessage(*messageFormat);
    return FALSE;
}

BOOL ScrCmd_Unk02B0(ScriptContext *ctx) { // 02B0
    NetworkIcon_Init();
    return FALSE;
}

BOOL ScrCmd_Unk02B1(ScriptContext *ctx) { // 02B1
    NetworkIcon_Destroy();
    return FALSE;
}

BOOL ScrCmd_Unk02B2(ScriptContext *ctx) { // 02B2
    FieldSystem_SyncMapObjectsToSave(ctx->fieldSystem);
    return FALSE;
}

BOOL ScrCmd_Unk02B5(ScriptContext *ctx) { // 02B5
    u16 mapId = ScriptGetVar(ctx);
    u16 x = ScriptGetVar(ctx);
    u16 y = ScriptGetVar(ctx);
    Location *specialSpawn = LocalFieldData_GetSpecialSpawnWarpPtr(Save_LocalFieldData_Get(ctx->fieldSystem->saveData));
    specialSpawn->mapId = mapId;
    specialSpawn->x = x;
    specialSpawn->y = y;
    specialSpawn->warpId = -1;
    specialSpawn->direction = DIR_SOUTH;
    return FALSE;
}

BOOL ScrCmd_Unk02B6(ScriptContext *ctx) { // 02B6
    u16 objectId = ScriptGetVar(ctx);
    BOOL clear = (BOOL)ScriptReadByte(ctx);
    LocalMapObject *object = MapObjectManager_GetFirstActiveObjectByID(ctx->fieldSystem->mapObjMan, objectId);
    GF_ASSERT(object != NULL);
    MapObject_ClearFlag18(object, clear);
    return FALSE;
}

BOOL ScrCmd_GetTrainerCardLevel(ScriptContext *ctx) { // 02BE
    FieldSystem *fieldSystem = ctx->fieldSystem;
    u16 *var = ScriptGetVarPointer(ctx);
    *var = GetTrainerCardLevel(fieldSystem);
    return FALSE;
}

BOOL ScrCmd_ShowSaveStats(ScriptContext *ctx) { // 02C1
    FieldSystem *fieldSystem = ctx->fieldSystem;
    SaveStatsPrinter **saveStatsPrinter = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SAVE_STATS_PRINTER);
    if (!Save_FileDoesNotBelongToPlayer(fieldSystem->saveData)) {
        *saveStatsPrinter = Field_SaveStatsPrinter_New(fieldSystem, HEAP_ID_4, 3);
        Field_SaveStatsPrinter_Print(*saveStatsPrinter);
    }
    return FALSE;
}

BOOL ScrCmd_HideSaveStats(ScriptContext *ctx) { // 02C2
    FieldSystem *fieldSystem = ctx->fieldSystem;
    SaveStatsPrinter **saveStatsPrinter = FieldSysGetAttrAddr(fieldSystem, SCRIPTENV_SAVE_STATS_PRINTER);
    if (!Save_FileDoesNotBelongToPlayer(fieldSystem->saveData)) {
        Field_SaveStatsPrinter_RemoveFromScreen(*saveStatsPrinter);
        Field_SaveStatsPrinter_Delete(*saveStatsPrinter);
    }
    return FALSE;
}

BOOL ScrCmd_ScopeMode(ScriptContext *ctx) { // 02C3
    u8 value = ScriptReadByte(ctx);
    FieldSystem_SetTemporaryMapChange(ctx->fieldSystem, value);
    return FALSE;
}
