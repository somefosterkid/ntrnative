#include "scrcmd.h"

#include <nitro.h>
#include <nitro/code16.h>
#include <string.h>

#include "constants/accessories.h"
#include "constants/battle.h"
#include "constants/battle_frontier.h"
#include "constants/daycare.h"
#include "constants/field/dynamic_map_features.h"
#include "constants/field/window.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/overworld_weather.h"
#include "constants/scrcmd.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/comm_club_ret_codes.h"
#include "generated/first_arrival_to_zones.h"
#include "generated/journal_location_events.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/object_events_gfx.h"
#include "generated/pokemon_contest_ranks.h"
#include "generated/save_types.h"
#include "generated/signpost_commands.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"
#include "struct_decls/struct_0205C22C_decl.h"
#include "struct_decls/tv_broadcast.h"
#include "struct_defs/battle_tower.h"
#include "struct_defs/choose_starter_data.h"
#include "struct_defs/daycare.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/seal_case.h"
#include "struct_defs/special_encounter.h"
#include "struct_defs/struct_02029C88.h"
#include "struct_defs/struct_02041DC8.h"

#include "applications/capsule_menu/main.h"
#include "applications/naming_screen.h"
#include "applications/party_menu/defs.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "applications/scratch_off_cards/main.h"
#include "applications/town_map/main.h"
#include "cutscenes/boat_cutscene.h"
#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/enable_poketch_task.h"
#include "overlay005/field_menu.h"
#include "overlay005/footprint_type.h"
#include "overlay005/honey_tree.h"
#include "overlay005/land_data.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021D431C.h"
#include "overlay005/ov5_021D5EB8.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021EA874.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021F6454.h"
#include "overlay005/save_info_window.h"
#include "overlay005/scrcmd_move_tutor.h"
#include "overlay005/script_message.h"
#include "overlay005/signpost.h"
#include "overlay005/size_contest.h"
#include "overlay005/vs_seeker.h"
#include "overlay006/elevator_animation.h"
#include "overlay006/great_marsh_tram.h"
#include "overlay006/healing_machine_animation.h"
#include "overlay006/hm_cut_in.h"
#include "overlay006/lake_guardian_containment_units.h"
#include "overlay006/npc_trade.h"
#include "overlay006/ov6_0223E140.h"
#include "overlay006/ov6_02243004.h"
#include "overlay006/ov6_02248948.h"
#include "overlay006/pc_animation.h"
#include "overlay006/swarm.h"
#include "overlay006/trophy_garden_daily_encounters.h"
#include "overlay006/wallpaper_passwords.h"
#include "overlay007/battle_regulation_menu.h"
#include "overlay007/communication_club.h"
#include "overlay007/shop_menu.h"
#include "overlay008/gym_features.h"
#include "overlay009/ov9_02249960.h"
#include "overlay098/struct_ov98_02247168.h"
#include "overlay104/struct_ov104_02230BE4.h"
#include "savedata/save_table.h"
#include "underground/vendors.h"

#include "appearance.h"
#include "bag.h"
#include "ball_seal_info.h"
#include "battle_frontier.h"
#include "battle_tower_trainers.h"
#include "bg_window.h"
#include "binoculars_vista_lighthouse.h"
#include "camera.h"
#include "clear_game.h"
#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "daycare_save.h"
#include "easy_chat_words.h"
#include "encounter.h"
#include "field_bgm.h"
#include "field_comm_manager.h"
#include "field_map_change.h"
#include "field_map_change_flags.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_script_context.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_records.h"
#include "great_marsh_lookout.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "inlines.h"
#include "item_use_pokemon.h"
#include "items.h"
#include "journal.h"
#include "location.h"
#include "mail.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "network_icon.h"
#include "npc_trade_task.h"
#include "party.h"
#include "pc_boxes.h"
#include "persisted_map_features_init.h"
#include "platform_lift.h"
#include "player_avatar.h"
#include "poffin.h"
#include "poffin_berry_selection_context.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokeradar.h"
#include "poketch.h"
#include "rankings_machine.h"
#include "render_window.h"
#include "roaming_pokemon.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "scrcmd_amity_square.h"
#include "scrcmd_battle_arcade.h"
#include "scrcmd_battle_castle.h"
#include "scrcmd_battle_factory.h"
#include "scrcmd_battle_hall.h"
#include "scrcmd_battle_tower.h"
#include "scrcmd_berry.h"
#include "scrcmd_catching_show.h"
#include "scrcmd_coins.h"
#include "scrcmd_contests.h"
#include "scrcmd_daycare.h"
#include "scrcmd_dummy_23F_242.h"
#include "scrcmd_fossil.h"
#include "scrcmd_game_corner_prize.h"
#include "scrcmd_group_connection.h"
#include "scrcmd_item.h"
#include "scrcmd_jubilife_lottery.h"
#include "scrcmd_money.h"
#include "scrcmd_mystery_gift.h"
#include "scrcmd_party.h"
#include "scrcmd_party_mon_moves.h"
#include "scrcmd_shop.h"
#include "scrcmd_sound.h"
#include "scrcmd_strings.h"
#include "scrcmd_system_flags.h"
#include "scrcmd_trainer.h"
#include "scrcmd_tv_broadcast.h"
#include "scrcmd_underground_inventory.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "special_encounter.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_data.h"
#include "system_flags.h"
#include "system_vars.h"
#include "text.h"
#include "trainer_case.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "union_room.h"
#include "unk_020298BC.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_02038FFC.h"
#include "unk_0203D1B8.h"
#include "unk_020528D0.h"
#include "unk_020559DC.h"
#include "unk_0205749C.h"
#include "unk_0205C22C.h"
#include "unk_0205DFC4.h"
#include "unk_020655F4.h"
#include "unk_02069BE0.h"
#include "unk_020722AC.h"
#include "unk_0207DA28.h"
#include "unk_020985E4.h"
#include "unk_02099500.h"
#include "unk_0209ACF4.h"
#include "unk_0209B344.h"
#include "unk_0209C194.h"
#include "vars_flags.h"
#include "wifi_list.h"

#include "res/text/bank/mystery_gift_phrase.h"
#include "res/text/bank/tough_words.h"

typedef struct {
    SysTask *unk_00;
    SysTask *unk_04;
    MapObjectAnimCmd *unk_08;
    FieldSystem *fieldSystem;
} UnkStruct_02040F28;

static BOOL ScrCmd_Noop(ScriptContext *ctx);
static BOOL ScrCmd_Dummy(ScriptContext *ctx);
static BOOL ScrCmd_End(ScriptContext *ctx);
static BOOL ScrCmd_WaitTime(ScriptContext *ctx);
static BOOL ScriptContext_DecrementTimer(ScriptContext *ctx);
static BOOL ScrCmd_Unused_004(ScriptContext *ctx);
static BOOL ScrCmd_Unused_005(ScriptContext *ctx);
static BOOL ScrCmd_Unused_006(ScriptContext *ctx);
static BOOL ScrCmd_Unused_007(ScriptContext *ctx);
static BOOL ScrCmd_Unused_008(ScriptContext *ctx);
static BOOL ScrCmd_Unused_009(ScriptContext *ctx);
static BOOL ScrCmd_Unused_00A(ScriptContext *ctx);
static u32 Compare(u16 value0, u16 value1);
static BOOL ScrCmd_Unused_00B(ScriptContext *ctx);
static BOOL ScrCmd_Unused_00C(ScriptContext *ctx);
static BOOL ScrCmd_Unused_00D(ScriptContext *ctx);
static BOOL ScrCmd_Unused_00E(ScriptContext *ctx);
static BOOL ScrCmd_Unused_00F(ScriptContext *ctx);
static BOOL ScrCmd_Unused_010(ScriptContext *ctx);
static BOOL ScrCmd_CompareVarToValue(ScriptContext *ctx);
static BOOL ScrCmd_CompareVarToVar(ScriptContext *ctx);
static BOOL ScrCmd_Unused_013(ScriptContext *ctx);
static BOOL ScrCmd_CallCommonScript(ScriptContext *ctx);
static BOOL ScriptContext_WaitSubContext(ScriptContext *ctx);
static BOOL ScrCmd_ReturnCommonScript(ScriptContext *ctx);
static BOOL ScrCmd_GoTo(ScriptContext *ctx);
static MapObject *GetLocalMapObjByIndex(FieldSystem *fieldSystem, int localID);
static BOOL ScrCmd_Unused_017(ScriptContext *ctx);
static BOOL ScrCmd_Unused_018(ScriptContext *ctx);
static BOOL ScrCmd_Unused_019(ScriptContext *ctx);
static BOOL ScrCmd_Call(ScriptContext *ctx);
static BOOL ScrCmd_Return(ScriptContext *ctx);
static BOOL ScrCmd_GoToIf(ScriptContext *ctx);
static BOOL ScrCmd_CallIf(ScriptContext *ctx);
static BOOL ScrCmd_SetFlag(ScriptContext *ctx);
static BOOL ScrCmd_ClearFlag(ScriptContext *ctx);
static BOOL ScrCmd_CheckFlag(ScriptContext *ctx);
static BOOL ScrCmd_CheckFlagFromVar(ScriptContext *ctx);
static BOOL ScrCmd_SetFlagFromVar(ScriptContext *ctx);
static BOOL ScrCmd_SetTrainerFlag(ScriptContext *ctx);
static BOOL ScrCmd_ClearTrainerFlag(ScriptContext *ctx);
static BOOL ScrCmd_CheckTrainerFlag(ScriptContext *ctx);
static BOOL ScrCmd_AddVar(ScriptContext *ctx);
static BOOL ScrCmd_SubVar(ScriptContext *ctx);
static BOOL ScrCmd_SetVarFromValue(ScriptContext *ctx);
static BOOL ScrCmd_SetVarFromVar(ScriptContext *ctx);
static BOOL ScrCmd_Unused_02A(ScriptContext *ctx);
static BOOL ScrCmd_MessageInstant(ScriptContext *ctx);
static BOOL ScrCmd_MessageFromBankInstant(ScriptContext *ctx);
static BOOL ScrCmd_MessageFromBank(ScriptContext *ctx);
static BOOL ScrCmd_SentenceInstant(ScriptContext *ctx);
static BOOL ScrCmd_Sentence(ScriptContext *ctx);
static BOOL ScrCmd_PrintBattleTowerIntroMessage(ScriptContext *ctx);
static BOOL ScrCmd_MessageSeenBanlistSpecies(ScriptContext *ctx);
static BOOL ScrCmd_MessageUnown(ScriptContext *ctx);
static BOOL ScrCmd_Message(ScriptContext *ctx);
static BOOL ScrCmd_MessageVar(ScriptContext *ctx);
static BOOL ScrCmd_MessageAutoScroll(ScriptContext *ctx);
static BOOL ScrCmd_MessageNoSkip(ScriptContext *ctx);
static BOOL ScrCmd_MessageSynchronized(ScriptContext *ctx);
static BOOL ScriptContext_WaitForFinishedPrinting(ScriptContext *ctx);
static BOOL ScrCmd_WaitABPress(ScriptContext *ctx);
BOOL ScriptContext_CheckABPress(ScriptContext *ctx);
BOOL ScrCmd_WaitButton(ScriptContext *ctx);
static BOOL ScriptContext_CheckABXPadPress(ScriptContext *ctx);
static BOOL ScrCmd_WaitABPadPress(ScriptContext *ctx);
static BOOL ScriptContext_CheckABPadPress(ScriptContext *ctx);
static BOOL ScrCmd_OpenMessage(ScriptContext *ctx);
static BOOL ScrCmd_CloseMessage(ScriptContext *ctx);
static BOOL ScrCmd_CloseMessageWithoutErasing(ScriptContext *ctx);
static BOOL ScrCmd_DrawSignpostInstantMessage(ScriptContext *ctx);
static BOOL ScrCmd_DrawSignpostTextBox(ScriptContext *ctx);
static BOOL ScrCmd_SetSignpostCommand(ScriptContext *ctx);
static BOOL ScrCmd_WaitForSignpostDone(ScriptContext *ctx);
static BOOL WaitForSignpostDone(ScriptContext *ctx);
static BOOL ScrCmd_DrawSignpostScrollingMessage(ScriptContext *ctx);
static BOOL WaitScrollingSignpostInput(ScriptContext *ctx);
static BOOL ScrCmd_GetSignpostInput(ScriptContext *ctx);
static BOOL HandleSignpostInput(ScriptContext *ctx);
static BOOL ScrCmd_ShowStartMenu(ScriptContext *ctx);
static BOOL ScriptContext_ScrollBG3(ScriptContext *ctx);
static BOOL ScrCmd_ScrollBG3(ScriptContext *ctx);
static BOOL ScrCmd_ShowYesNoMenu(ScriptContext *ctx);
static BOOL ScriptContext_WaitForYesNoResult(ScriptContext *ctx);
static BOOL ScrCmd_InitGlobalTextMenu(ScriptContext *ctx);
static BOOL ScrCmd_InitLocalTextMenu(ScriptContext *ctx);
static BOOL ScrCmd_AddMenuEntryImm(ScriptContext *ctx);
static BOOL ScrCmd_AddMenuEntry(ScriptContext *ctx);
static BOOL ScrCmd_ShowMenu(ScriptContext *ctx);
static BOOL ResumeOnMenuSelection(ScriptContext *ctx);
static BOOL ScrCmd_InitGlobalTextListMenu(ScriptContext *ctx);
static BOOL ScrCmd_InitLocalTextListMenu(ScriptContext *ctx);
static BOOL ScrCmd_AddListMenuEntry(ScriptContext *ctx);
static BOOL ScrCmd_ShowListMenu(ScriptContext *ctx);
static BOOL ScrCmd_ShowListMenuSetWidth(ScriptContext *ctx);
static BOOL ScrCmd_ShowListMenuRememberCursor(ScriptContext *ctx);
static BOOL ScrCmd_ShowMenuMultiColumn(ScriptContext *ctx);
static BOOL ScrCmd_ApplyMovement(ScriptContext *ctx);
static BOOL ScrCmd_WaitMovement(ScriptContext *ctx);
static BOOL ScrCmd_LockAll(ScriptContext *ctx);
static BOOL sub_020410CC(ScriptContext *ctx);
static BOOL ScrCmd_ReleaseAll(ScriptContext *ctx);
static BOOL ScrCmd_LockObject(ScriptContext *ctx);
static BOOL ScrCmd_ReleaseObject(ScriptContext *ctx);
static BOOL ScrCmd_AddObject(ScriptContext *ctx);
static BOOL ScrCmd_RemoveObject(ScriptContext *ctx);
static BOOL ScrCmd_AddFreeCamera(ScriptContext *ctx);
static BOOL ScrCmd_RestoreCamera(ScriptContext *ctx);
static BOOL ScrCmd_AddCameraOverrideObject(ScriptContext *ctx);
static BOOL ScrCmd_RemoveCameraOverrideObject(ScriptContext *ctx);
static BOOL ScrCmd_FacePlayer(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayerMapPos(ScriptContext *ctx);
static BOOL ScrCmd_Unused_06A(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayerDir(ScriptContext *ctx);
static BOOL ScrCmd_MoveCamera(ScriptContext *ctx);
static BOOL ScrCmd_SetObjectFlagIsPersistent(ScriptContext *ctx);
static BOOL ScrCmd_SetMovementType(ScriptContext *ctx);
static BOOL ScrCmd_GetMovementType(ScriptContext *ctx);
static BOOL ScrCmd_Unused_06E(ScriptContext *ctx);
static BOOL ScrCmd_CountSealOccurence(ScriptContext *ctx);
static BOOL ScrCmd_GiveOrTakeSeal(ScriptContext *ctx);
static BOOL ScrCmd_GetPartyMonForm(ScriptContext *ctx);
static BOOL ScrCmd_GetRematchTrainerID(ScriptContext *ctx);
static BOOL ScrCmd_GetOverworldWeather(ScriptContext *ctx);
static BOOL ScrCmd_Unused_09C(ScriptContext *ctx);
static BOOL ScrCmd_Unused_09D(ScriptContext *ctx);
static BOOL ScrCmd_Unused_09E(ScriptContext *ctx);
static BOOL ScrCmd_Unused_09F(ScriptContext *ctx);
static BOOL ScrCmd_ReturnToField(ScriptContext *ctx);
static BOOL ScrCmd_WaitForTransition(ScriptContext *ctx);
static BOOL ScrCmd_0A2(ScriptContext *ctx);
static BOOL ScrCmd_0A3(ScriptContext *ctx);
static BOOL ScrCmd_Unused_0A4(ScriptContext *ctx);
static BOOL ScrCmd_GetCurNetID(ScriptContext *ctx);
static BOOL ScrCmd_DrawPokemonPreview(ScriptContext *ctx);
static void FieldSystem_WriteSpeciesSeen(FieldSystem *fieldSystem, u16 param1);
static BOOL ScrCmd_RemovePokemonPreview(ScriptContext *ctx);
static BOOL ScrCmd_StartVsSeeker(ScriptContext *ctx);
static BOOL ScrCmd_SetMoveCodeForFacingDirection(ScriptContext *ctx);
static BOOL ScrCmd_0A5(ScriptContext *ctx);
static BOOL ScrCmd_30E(ScriptContext *ctx);
static BOOL ScrCmd_0A6(ScriptContext *ctx);
static BOOL ScrCmd_ShowDressUpPhoto(ScriptContext *ctx);
static BOOL ScrCmd_0A8(ScriptContext *ctx);
static BOOL ScrCmd_DressUpPhotoHasData(ScriptContext *ctx);
static BOOL ScrCmd_ContestPhotoHasData(ScriptContext *ctx);
static BOOL ScrCmd_SetDressUpPhotoTitle(ScriptContext *ctx);
static BOOL ScrCmd_OpenSealCapsuleEditor(ScriptContext *ctx);
static BOOL ScrCmd_OpenRegionMap(ScriptContext *ctx);
static BOOL ScrCmd_OpenPoffinCooking(ScriptContext *ctx);
static BOOL ScrCmd_CheckCanCookPoffin(ScriptContext *ctx);
static BOOL ScrCmd_OpenBattleTowerRecordsApp(ScriptContext *ctx);
static BOOL ScrCmd_OpenPokemonStorage(ScriptContext *ctx);
static BOOL ScrCmd_0AC(ScriptContext *ctx);
static BOOL ScrCmd_OpenUnionRoomTrainerCase(ScriptContext *ctx);
static BOOL ScrCmd_0AE(ScriptContext *ctx);
static BOOL ScrCmd_0AF(ScriptContext *ctx);
static BOOL ScrCmd_ClearGame(ScriptContext *ctx);
static BOOL ScrCmd_OpenPCHallOfFameScreen(ScriptContext *ctx);
static BOOL ScrCmd_CheckIsHallOfFameCorrupted(ScriptContext *ctx);
static BOOL ScrCmd_TryStartGTSApp(ScriptContext *ctx);
static BOOL ScrCmd_0B3(ScriptContext *ctx);
static BOOL ScrCmd_StartChooseStarterScene(ScriptContext *ctx);
static BOOL ScrCmd_SaveChosenStarter(ScriptContext *ctx);
static BOOL ScrCmd_Unused_0BA(ScriptContext *ctx);
static BOOL ScrCmd_OpenPokemonNamingScreen(ScriptContext *ctx);
static BOOL ScrCmd_OpenShayminTabletNamingScreen(ScriptContext *ctx);
static BOOL ScrCmd_FadeScreen(ScriptContext *ctx);
static BOOL ScrCmd_WaitFadeScreen(ScriptContext *ctx);
static BOOL ScriptContext_ScreenWipeDone(ScriptContext *ctx);
static BOOL ScrCmd_Warp(ScriptContext *ctx);
static BOOL ScrCmd_UseRockClimb(ScriptContext *ctx);
static BOOL ScrCmd_UseSurf(ScriptContext *ctx);
static BOOL ScrCmd_UseWaterfall(ScriptContext *ctx);
static BOOL ScrCmd_UseFly(ScriptContext *ctx);
static BOOL ScrCmd_0C3(ScriptContext *ctx);
static BOOL ScrCmd_0C4(ScriptContext *ctx);
static BOOL ScrCmd_PlayHMCutIn(ScriptContext *ctx);
static BOOL ScriptContext_WaitForHMCutInFinished(ScriptContext *ctx);
static BOOL ScrCmd_ChangeIntoContestAttire(ScriptContext *ctx);
static BOOL ScrCmd_CheckPlayerOnBike(ScriptContext *ctx);
static BOOL ScrCmd_SetPlayerBike(ScriptContext *ctx);
static BOOL ScrCmd_ForceBicycling(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayerState(ScriptContext *ctx);
static BOOL ScrCmd_SetPlayerState(ScriptContext *ctx);
static BOOL ScrCmd_ChangePlayerState(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayerStarterSpecies(ScriptContext *ctx);
static BOOL ScrCmd_GetSwarmMapAndSpecies(ScriptContext *ctx);
static BOOL ScrCmd_PrintTrainerDialogue(ScriptContext *ctx);
static BOOL ScrCmd_StartBattleClient(ScriptContext *ctx);
static BOOL sub_02042F74(ScriptContext *ctx);
static BOOL ScrCmd_StartBattleServer(ScriptContext *ctx);
static BOOL sub_0204300C(ScriptContext *ctx);
static BOOL ScrCmd_Unused_0F4(ScriptContext *ctx);
static BOOL ScrCmd_Unused_0F5(ScriptContext *ctx);
static BOOL ScrCmd_StartLinkBattle(ScriptContext *ctx);
static BOOL ScrCmd_Unused_0F7(ScriptContext *ctx);
static BOOL ScrCmd_SetSpecialLocation(ScriptContext *ctx);
static BOOL ScrCmd_GetFloorsAbove(ScriptContext *ctx);
static BOOL ScrCmd_ShowCurrentFloor(ScriptContext *ctx);
static BOOL ScrCmd_GetLocalDexSeenCount(ScriptContext *ctx);
static BOOL ScrCmd_GetLocalDexCaughtCount_Unused(ScriptContext *ctx);
static BOOL ScrCmd_GetNationalDexSeenCount(ScriptContext *ctx);
static BOOL ScrCmd_GetNationalDexCaughtCount(ScriptContext *ctx);
static BOOL ScrCmd_Unused_122(ScriptContext *ctx);
static BOOL ScrCmd_LoadPokedexRating(ScriptContext *ctx);
static BOOL ScrCmd_StartWildBattle(ScriptContext *ctx);
static BOOL ScrCmd_StartLegendaryBattle(ScriptContext *ctx);
static BOOL ScrCmd_StartFatefulEncounter(ScriptContext *ctx);
static BOOL ScrCmd_StartFirstBattle(ScriptContext *ctx);
static BOOL ScrCmd_StartCatchingTutorial(ScriptContext *ctx);
static BOOL ScrCmd_SlatherHoneyTree(ScriptContext *ctx);
static BOOL ScrCmd_GetHoneyTreeStatus(ScriptContext *ctx);
static BOOL ScrCmd_StartHoneyTreeBattle(ScriptContext *ctx);
static BOOL ScrCmd_StopHoneyTreeShaking(ScriptContext *ctx);
static BOOL ScrCmd_StartSignatureApp(ScriptContext *ctx);
static BOOL ScrCmd_CheckSaveType(ScriptContext *ctx);
static BOOL ScrCmd_TrySaveGame(ScriptContext *ctx);
static BOOL ScrCmd_EnablePoketch(ScriptContext *ctx);
static BOOL ScrCmd_CheckPoketchEnabled(ScriptContext *ctx);
static BOOL ScrCmd_RegisterPoketchApp(ScriptContext *ctx);
static BOOL ScrCmd_CheckPoketchAppRegistered(ScriptContext *ctx);
static BOOL ScrCmd_135(ScriptContext *ctx);
static BOOL sub_02043678(ScriptContext *ctx);
static BOOL ScrCmd_ClearReceivedTempDataAllPlayers(ScriptContext *ctx);
static BOOL ScrCmd_Unused_137(ScriptContext *ctx);
static BOOL ScrCmd_GetUnionRoomTealaMessage(ScriptContext *ctx);
static BOOL ScrCmd_139(ScriptContext *ctx);
static BOOL ScrCmd_13B(ScriptContext *ctx);
static BOOL ScrCmd_13A(ScriptContext *ctx);
static BOOL ScrCmd_DoUnionRoomGreeting(ScriptContext *ctx);
static BOOL ScrCmd_InitCommFieldCmd(ScriptContext *ctx);
static BOOL ScrCmd_13E(ScriptContext *ctx);
static BOOL sub_020437E8(ScriptContext *ctx);
static BOOL ScrCmd_GetUnionRoomMessage(ScriptContext *ctx);
static BOOL ScrCmd_140(ScriptContext *ctx);
static BOOL ScrCmd_146(ScriptContext *ctx);
static BOOL ScrCmd_141(ScriptContext *ctx);
static BOOL sub_02043938(ScriptContext *ctx);
static BOOL ScrCmd_142(ScriptContext *ctx);
static BOOL ScrCmd_143(ScriptContext *ctx);
static BOOL ScrCmd_144(ScriptContext *ctx);
static BOOL sub_020439F4(ScriptContext *ctx);
static BOOL ScrCmd_145(ScriptContext *ctx);
static BOOL sub_02043A4C(ScriptContext *ctx);
static BOOL ScrCmd_153(ScriptContext *ctx);
static BOOL ScrCmd_LoadTrainerAppearances(ScriptContext *ctx);
static BOOL ScrCmd_GetTrainerInfoTrainerClass(ScriptContext *ctx);
static BOOL ScrCmd_CalculateTrainerInfoAppearance(ScriptContext *ctx);
static BOOL ScrCmd_SetTrainerInfoAppearance(ScriptContext *ctx);
static BOOL ScrCmd_2BA(ScriptContext *ctx);
static BOOL ScrCmd_BlackOutFromBattle2(ScriptContext *ctx);
static BOOL ScrCmd_SetBlackOutWarpId(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayerGender(ScriptContext *ctx);
static BOOL ScrCmd_HealParty(ScriptContext *ctx);
static BOOL ScrCmd_Dummy14F(ScriptContext *ctx);
static BOOL ScrCmd_EndCommunication(ScriptContext *ctx);
static BOOL ScriptContext_WaitForCommManIsDeleted(ScriptContext *ctx);
static BOOL ScrCmd_FieldCommEnterBattleRoom(ScriptContext *ctx);
static BOOL ScrCmd_SetCommPlayerDir(ScriptContext *ctx);
static BOOL ScrCmd_SetObjectEventPos(ScriptContext *ctx);
static BOOL ScrCmd_SetPosition(ScriptContext *ctx);
static BOOL ScrCmd_SetObjectEventMovementType(ScriptContext *ctx);
static BOOL ScrCmd_SetObjectEventDir(ScriptContext *ctx);
static BOOL ScrCmd_SetWarpEventPos(ScriptContext *ctx);
static BOOL ScrCmd_SetBgEventPos(ScriptContext *ctx);
static BOOL ScrCmd_18C(ScriptContext *ctx);
static BOOL ScrCmd_StoreSaveResult(ScriptContext *ctx);
static BOOL ScrCmd_LoadDoorAnimation(ScriptContext *ctx);
static BOOL ScrCmd_WaitForAnimation(ScriptContext *ctx);
static BOOL ScrCmd_UnloadAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayDoorOpenAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayDoorCloseAnimation(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForPastoriaGym(ScriptContext *ctx);
static BOOL ScrCmd_PressPastoriaGymButton(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForHearthomeGym(ScriptContext *ctx);
static BOOL ScrCmd_MoveHearthomeGymDPLift(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForCanalaveGym(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForVeilstoneGym(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForSunyshoreGym(ScriptContext *ctx);
static BOOL ScrCmd_PressSunyshoreGymButton(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForEternaGym(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForVilla(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForDistortionWorld(ScriptContext *ctx);
static BOOL ScrCmd_GetPlayer3DPos(ScriptContext *ctx);
static BOOL ScrCmd_OpenBag(ScriptContext *ctx);
static BOOL ScrCmd_GetSelectedItem(ScriptContext *ctx);
static BOOL ScrCmd_CheckPocketHasItems(ScriptContext *ctx);
static BOOL ScrCmd_ShowSavingIcon(ScriptContext *ctx);
static BOOL ScrCmd_HideSavingIcon(ScriptContext *ctx);
BOOL ScrCmd_WaitABPressTime(ScriptContext *ctx);
BOOL ScriptContext_DecrementABPressTimer(ScriptContext *ctx);
static BOOL ScrCmd_SelectMoveTutorPokemon(ScriptContext *ctx);
static BOOL ScrCmd_GetSelectedPartySlot(ScriptContext *ctx);
static BOOL ScrCmd_GetBattleHallSelectedSlots(ScriptContext *ctx);
static BOOL ScrCmd_GetBattleCastleSelectedSlots(ScriptContext *ctx);
static BOOL ScrCmd_GetBattleArcadeSelectedSlots(ScriptContext *ctx);
static BOOL ScrCmd_OpenPartyMenuForTrade(ScriptContext *ctx);
static BOOL ScrCmd_SetMonSummary(ScriptContext *ctx);
static BOOL ScrCmd_GetMonPartySlot(ScriptContext *ctx);
static BOOL ScrCmd_OpenSummaryScreenTeachMove(ScriptContext *ctx);
static BOOL ScrCmd_GetSummarySelectedMoveSlot(ScriptContext *ctx);
static BOOL ScrCmd_Dummy19E(ScriptContext *ctx);
static BOOL ScriptContext_UndergroundVendorsDummy(ScriptContext *ctx);
static BOOL ScrCmd_UndergroundNPCMessage(ScriptContext *ctx);
static BOOL ScriptContext_WaitForFinishedPrinting2(ScriptContext *ctx);
static BOOL ScrCmd_CloseUndergroundNPCMessage(ScriptContext *ctx);
static BOOL ScrCmd_BufferTreasureNameForUndergroundVendor_Unused(ScriptContext *ctx);
static BOOL ScrCmd_BufferTrapNameForUndergroundVendor_Unused(ScriptContext *ctx);
static BOOL ScrCmd_Unused_03F(ScriptContext *ctx);
static BOOL ScrCmd_HatchEgg(ScriptContext *ctx);
static BOOL ScrCmd_ShowObject(ScriptContext *ctx);
static BOOL ScrCmd_HideObject(ScriptContext *ctx);
static BOOL ScrCmd_1B3(ScriptContext *ctx);
static BOOL ScrCmd_CountMailInMailbox(ScriptContext *ctx);
static BOOL ScrCmd_StartRankingsMachine(ScriptContext *ctx);
static BOOL ScrCmd_GetTimeOfDay(ScriptContext *ctx);
static BOOL ScrCmd_GetRandom(ScriptContext *ctx);
static BOOL ScrCmd_GetRandom2(ScriptContext *ctx);
static BOOL ScrCmd_CalcSizeContestResult(ScriptContext *ctx);
static BOOL ScrCmd_UpdateSizeContestRecord(ScriptContext *ctx);
static BOOL ScrCmd_BufferPartyPokemonSize(ScriptContext *ctx);
static BOOL ScrCmd_BufferSizeContestRecord(ScriptContext *ctx);
static BOOL ScrCmd_InitSizeContestRecord(ScriptContext *ctx);
static BOOL ScrCmd_GiveJournal(ScriptContext *ctx);
static BOOL ScrCmd_CreateJournalEvent(ScriptContext *ctx);
static BOOL ScrCmd_Unused_1CE(ScriptContext *ctx);
static BOOL ScrCmd_AddAccessory(ScriptContext *ctx);
static BOOL ScrCmd_CanFitAccessory(ScriptContext *ctx);
static BOOL ScrCmd_Unused_1D4(ScriptContext *ctx);
static BOOL ScrCmd_AddContestBackdrop(ScriptContext *ctx);
static BOOL ScrCmd_CheckBackdrop(ScriptContext *ctx);
static BOOL ScrCmd_OpenPartyMenuForUnionRoomBattle(ScriptContext *ctx);
static BOOL ScrCmd_OpenPartyMenuForContest(ScriptContext *ctx);
static BOOL ScrCmd_GetContestPartyMenuResult(ScriptContext *ctx);
static BOOL ScrCmd_CheckLocalDexCompleted(ScriptContext *ctx);
static BOOL ScrCmd_CheckNationalDexCompleted(ScriptContext *ctx);
static BOOL ScrCmd_ShowDiplomaSinnoh(ScriptContext *ctx);
static BOOL ScrCmd_ShowDiplomaNationalDex(ScriptContext *ctx);
static BOOL ScrCmd_AddTrophyGardenMon(ScriptContext *ctx);
static BOOL ScrCmd_GetTrophyGardenSlot1Species(ScriptContext *ctx);
static BOOL ScrCmd_Unused_1EF(ScriptContext *ctx);
static BOOL ScrCmd_IncrementGameRecord(ScriptContext *ctx);
static BOOL ScrCmd_Unused_1E6(ScriptContext *ctx);
static BOOL ScrCmd_Unused_1E7(ScriptContext *ctx);
static BOOL ScrCmd_AddToGameRecord(ScriptContext *ctx);
static BOOL ScrCmd_AddToGameRecordBigValue(ScriptContext *ctx);
static BOOL ScrCmd_Dummy1F9(ScriptContext *ctx);
static BOOL ScrCmd_GetPreviousMapID(ScriptContext *ctx);
static BOOL ScrCmd_GetCurrentMapID(ScriptContext *ctx);
static BOOL ScrCmd_StartEndSafariGame(ScriptContext *ctx);
static BOOL ScrCmd_WarpToColosseum(ScriptContext *ctx);
static BOOL ScrCmd_204(ScriptContext *ctx);
static BOOL ScrCmd_205(ScriptContext *ctx);
static BOOL ScrCmd_StartLibraryTV(ScriptContext *ctx);
static BOOL ScrCmd_StartGreatMarshLookout(ScriptContext *ctx);
static BOOL ScrCmd_MessageFromTrainerType(ScriptContext *ctx);
static BOOL ScrCmd_20D(ScriptContext *ctx);
static BOOL ScrCmd_InitGreatMarshTram(ScriptContext *ctx);
static BOOL ScrCmd_MoveGreatMarshTram(ScriptContext *ctx);
static BOOL ScrCmd_CheckGreatMarshTramLocation(ScriptContext *ctx);
static BOOL ScrCmd_SetPlayerHeightCalculationEnabled(ScriptContext *ctx);
static BOOL ScrCmd_GetSpiritombCounter(ScriptContext *ctx);
static BOOL ScrCmd_ClearSpiritombCounter(ScriptContext *ctx);
static BOOL ScrCmd_GetRandomSeenSpecies(ScriptContext *ctx);
static BOOL ScrCmd_SetNewsPressDeadline(ScriptContext *ctx);
static BOOL ScrCmd_GetNewsPressDeadline(ScriptContext *ctx);
static BOOL ScrCmd_EnableSwarms(ScriptContext *ctx);
static BOOL ScrCmd_ActivateRoamingPokemon(ScriptContext *ctx);
static BOOL ScrCmd_InitNPCTrade(ScriptContext *ctx);
static BOOL ScrCmd_GetNPCTradeSpecies(ScriptContext *ctx);
static BOOL ScrCmd_GetNPCTradeRequestedSpecies(ScriptContext *ctx);
static BOOL ScrCmd_StartNPCTrade(ScriptContext *ctx);
static BOOL ScrCmd_FinishNPCTrade(ScriptContext *ctx);
static BOOL ScrCmd_TurnOnPokedexLanguageDetection(ScriptContext *ctx);
static BOOL ScrCmd_TurnOnPokedexFormDetection(ScriptContext *ctx);
static BOOL ScrCmd_GetSetNationalDexEnabled(ScriptContext *ctx);
static BOOL ScrCmd_GetPartyMonEVTotal(ScriptContext *ctx);
static BOOL ScrCmd_GetDayOfWeek(ScriptContext *ctx);
static BOOL ScrCmd_OpenBattleRegulationMenu(ScriptContext *ctx);
static BOOL ScrCmd_GetPartyMonFootprintType(ScriptContext *ctx);
static BOOL ScrCmd_PlayPokecenterHealingAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayElevatorAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayBoatCutscene(ScriptContext *ctx);
static BOOL ScrCmd_ChooseCustomMessageWord(ScriptContext *ctx);
static BOOL ScrCmd_ChooseTwoCustomMessageWords(ScriptContext *ctx);
static BOOL ScrCmd_BufferCustomMessageWord(ScriptContext *ctx);
static BOOL ScrCmd_GetGameVersion(ScriptContext *ctx);
static BOOL ScrCmd_GetWallpaperFromCustomMessageWords(ScriptContext *ctx);
static BOOL ScrCmd_GetCapturedFlagCount(ScriptContext *ctx);
static BOOL ScrCmd_LoadPCAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayPCBootUpAnimation(ScriptContext *ctx);
static BOOL ScrCmd_PlayPCShutDownAnimation(ScriptContext *ctx);
static BOOL ScrCmd_GetPCBoxesFreeSlotCount(ScriptContext *ctx);
static BOOL ScrCmd_258(ScriptContext *ctx);
static BOOL ScrCmd_259(ScriptContext *ctx);
static BOOL ScrCmd_PlayHallOfFameHealingAnimation(ScriptContext *ctx);
static BOOL ScrCmd_InitPersistedMapFeaturesForPlatformLift(ScriptContext *ctx);
static BOOL ScrCmd_TriggerPlatformLift(ScriptContext *ctx);
static BOOL ScrCmd_CheckPlatformLiftNotUsedWhenEnteredMap(ScriptContext *ctx);
static BOOL ScrCmd_InitLakeGuardianContainmentUnits(ScriptContext *ctx);
static BOOL ScrCmd_DeactivateLakeGuardianContainmentUnits(ScriptContext *ctx);
static BOOL ScrCmd_IncrementTrainerScore2(ScriptContext *ctx);
static BOOL ScrCmd_CheckPartyHasSpecies2(ScriptContext *ctx);
static BOOL ScrCmd_ChangeDeoxysForm(ScriptContext *ctx);
static BOOL ScrCmd_CheckPartyCombeeGenderCount(ScriptContext *ctx);
static BOOL ScrCmd_HidePoketch(ScriptContext *ctx);
static BOOL ScrCmd_ShowPoketch(ScriptContext *ctx);
static BOOL ScrCmd_267(ScriptContext *ctx);
static BOOL ScrCmd_GetHour(ScriptContext *ctx);
static BOOL ScrCmd_ShakeObject(ScriptContext *ctx);
static BOOL ScrCmd_FlickerObject(ScriptContext *ctx);
static BOOL ScrCmd_CheckHasAllLegendaryTitansInParty(ScriptContext *ctx);
static BOOL ScrCmd_TryGetRandomMassageGirlAccessory(ScriptContext *ctx);
static BOOL ScrCmd_GetGBACartridgeVersion(ScriptContext *ctx);
static BOOL ScrCmd_SetHiddenLocation(ScriptContext *ctx);
static BOOL ScrCmd_BufferContestBackdropName(ScriptContext *ctx);
static BOOL ScrCmd_CheckBonusRoundStreak(ScriptContext *ctx);
static BOOL ScrCmd_GetDailyRandomLevel(ScriptContext *ctx);
static BOOL ScrCmd_RemoveAccessory(ScriptContext *ctx);
static BOOL ScrCmd_UseVistaLighthouseBinoculars(ScriptContext *ctx);
static BOOL ScrCmd_InitDailyRandomLevel(ScriptContext *ctx);
static BOOL ScrCmd_TryBufferAndUnlockRandomToughWord(ScriptContext *ctx);
static BOOL ScrCmd_CheckIsDepartmentStoreRegular(ScriptContext *ctx);
static BOOL ScrCmd_CheckAllToughWordsUnlocked(ScriptContext *ctx);
static BOOL ScrCmd_CheckIsTodayPlayerBirthday(ScriptContext *ctx);
static BOOL ScrCmd_GetUnownFormsSeenCount(ScriptContext *ctx);
static BOOL ScrCmd_InitTurnbackCave(ScriptContext *ctx);
static BOOL ScrCmd_GetUndergroundItemsGivenAway(ScriptContext *ctx);
static BOOL ScrCmd_GetUndergroundFossilsUnearthed(ScriptContext *ctx);
static BOOL ScrCmd_GetUndergroundTrapsSet(ScriptContext *ctx);
static BOOL ScrCmd_GivePoffin(ScriptContext *ctx);
static BOOL ScrCmd_CheckHasEmptyPoffinCaseSlot(ScriptContext *ctx);
static BOOL ScrCmd_GetEmptyPoffinCaseSlotCount(ScriptContext *ctx);
static BOOL ScrCmd_CheckDistributionEvent(ScriptContext *ctx);
static BOOL ScrCmd_DrawPokemonPreviewFromPartySlot(ScriptContext *ctx);
static BOOL ScrCmd_SetPokemonPreviewAnim(ScriptContext *ctx);
static BOOL ScrCmd_WaitPokemonPreviewAnim(ScriptContext *ctx);
static BOOL ScriptContext_WaitForPreviewAnimFinished(ScriptContext *ctx);
static BOOL ScrCmd_GetLeagueVictories(ScriptContext *ctx);
static BOOL ScrCmd_CheckShouldShowGhost(ScriptContext *ctx);
static BOOL ScrCmd_OpenPartyMenuForDaycare(ScriptContext *ctx);
static BOOL ScrCmd_GetDayCarePartyMenuResult(ScriptContext *ctx);
static BOOL ScrCmd_StartDestroyObstacleAnimation(ScriptContext *ctx);
static BOOL ScrCmd_GetUndergroundTalkCounter(ScriptContext *ctx);
static BOOL ScrCmd_29F(ScriptContext *ctx);
static BOOL ScrCmd_Unused_2A1(ScriptContext *ctx);
static BOOL ScrCmd_TrySetUnusedCollectedOrbFlag(ScriptContext *ctx);
static BOOL ScrCmd_CheckHasWiFiListValidLogin(ScriptContext *ctx);
static BOOL ScrCmd_GetWiFListValidFriendsCount(ScriptContext *ctx);
static BOOL ScrCmd_CheckItemIsPlate(ScriptContext *ctx);
static BOOL ScrCmd_CheckIsMysteryGiftPhrase(ScriptContext *ctx);
static BOOL ScrCmd_CountUniqueSealsInSealCase(ScriptContext *ctx);
static BOOL ScrCmd_UnlockMysteryGift(ScriptContext *ctx);
static BOOL ScrCmd_GetTrainerCasePlayerMessage(ScriptContext *ctx);
static BOOL ScrCmd_2B0(ScriptContext *ctx);
static BOOL ScrCmd_DestroyNetworkIcon(ScriptContext *ctx);
static BOOL ScrCmd_2B2(ScriptContext *ctx);
static BOOL ScrCmd_LockLastTalked(ScriptContext *ctx);
static BOOL ScrCmd_2B5(ScriptContext *ctx);
static BOOL ScrCmd_2B6(ScriptContext *ctx);
static BOOL ResumeOnSelectionOrDisconnect(ScriptContext *ctx);
static BOOL ScrCmd_ShowUnionRoomMenu(ScriptContext *ctx);
static BOOL ScrCmd_2BB(ScriptContext *ctx);
static BOOL ScrCmd_GetTrainerCardLevel(ScriptContext *ctx);
static BOOL ScrCmd_SetCyclingBGM(ScriptContext *ctx);
static BOOL ScrCmd_OpenSaveInfo(ScriptContext *ctx);
static BOOL ScrCmd_CloseSaveInfo(ScriptContext *ctx);
static BOOL ScrCmd_Unused_2C3(ScriptContext *ctx);
static BOOL ScrCmd_SetMenuXOriginSide(ScriptContext *ctx);
static BOOL ScrCmd_SetMenuYOriginSide(ScriptContext *ctx);
static BOOL ScrCmd_LaunchBattleFrontierScene(ScriptContext *ctx);
static BOOL ScrCmd_2C6(ScriptContext *ctx);
static BOOL ScrCmd_IsCommGameCodePlatinum(ScriptContext *ctx);
static BOOL ScrCmd_AdvanceEternaGymClock(ScriptContext *ctx);
static BOOL ScrCmd_2CD(ScriptContext *ctx);
static BOOL ScrCmd_Unused_2CE(ScriptContext *ctx);
static BOOL ScrCmd_SaveExtraData(ScriptContext *ctx);
static BOOL ScrCmd_CheckIsMiscSaveInit(ScriptContext *ctx);
static BOOL ScrCmd_PokeMartFrontier(ScriptContext *ctx);
static BOOL ScrCmd_OpenFrontierRecordsApp(ScriptContext *ctx);
BOOL ScrCmd_OpenScratchOffCardsApp(ScriptContext *ctx);
BOOL ScrCmd_FreeScratchOffCardsArgs(ScriptContext *ctx);
BOOL ScrCmd_GetScratchOffCardsWonItem(ScriptContext *ctx);
BOOL ScrCmd_GetRandomBattlegroundTrainers(ScriptContext *ctx);
static u8 GetRandomBattlegroundGymLeaderID(u16 trainer1ID, u16 trainer2ID, u16 trainer3ID, u16 trainer4ID);
static u8 GetRandomBattlegroundStatTrainerID(u16 trainer1ID, u16 trainer2ID, u16 trainer3ID, u16 trainer4ID);
static BOOL ScrCmd_2F6(ScriptContext *ctx);
static BOOL ScrCmd_2F7(ScriptContext *ctx);
static BOOL ScrCmd_2FB(ScriptContext *ctx);
static BOOL ScrCmd_CheckABPress(ScriptContext *ctx);
static BOOL ScrCmd_GetRotomFormsInSave(ScriptContext *ctx);
static BOOL ScrCmd_IncrementTrainerScore(ScriptContext *ctx);
static BOOL ScrCmd_AddDistortionWorldMapObject(ScriptContext *ctx);
static BOOL ScrCmd_DeleteDistortionWorldMapObject(ScriptContext *ctx);
static BOOL ScrCmd_ResetDistortionWorldPersistedCameraAngles(ScriptContext *ctx);
static BOOL ScrCmd_CheckHeapMemory(ScriptContext *ctx);
static BOOL ScrCmd_StartGiratinaOriginBattle(ScriptContext *ctx);
static BOOL ScrCmd_SetSpeciesSeen(ScriptContext *ctx);
static BOOL ScrCmd_DoDWWarp(ScriptContext *ctx);
static BOOL ScrCmd_StartDistortionWorldGiratinaShadowEvent(ScriptContext *ctx);
static BOOL ScrCmd_FinishDistortionWorldGiratinaShadowEvent(ScriptContext *ctx);
static BOOL ScrCmd_CheckNoWiFiPlazaCooldown(ScriptContext *ctx);
static BOOL ScrCmd_SetPartyGiratinaForm(ScriptContext *ctx);
static BOOL ScrCmd_CheckPartyHasFatefulEncounterRegigigas(ScriptContext *ctx);
static BOOL ScriptContext_WaitForMovement(ScriptContext *ctx);
static void sub_02040F28(FieldSystem *fieldSystem, SysTask *param1, MapObjectAnimCmd *param2);
static void sub_02040F5C(SysTask *param0, void *param1);
static u32 SaveData_GetRotomFormsInSave(SaveData *saveData);

extern const u8 sConditionTable[6][3];

extern const WindowTemplate sYesNoWindowTemplate;

extern const ScrCmdFunc gFieldScriptCommands[1];

extern const u32 gNumFieldScriptCommands;

BOOL ScrCmd_Noop(ScriptContext *ctx);

BOOL ScrCmd_Dummy(ScriptContext *ctx);

BOOL ScrCmd_End(ScriptContext *ctx);

BOOL ScrCmd_WaitTime(ScriptContext *ctx);

BOOL ScriptContext_DecrementTimer(ScriptContext *ctx);

BOOL ScrCmd_Dummy1F9(ScriptContext *ctx);

BOOL ScrCmd_Unused_004(ScriptContext *ctx);

BOOL ScrCmd_Unused_005(ScriptContext *ctx);

BOOL ScrCmd_Unused_006(ScriptContext *ctx);

BOOL ScrCmd_Unused_007(ScriptContext *ctx);

BOOL ScrCmd_Unused_008(ScriptContext *ctx);

BOOL ScrCmd_Unused_009(ScriptContext *ctx);

BOOL ScrCmd_Unused_00A(ScriptContext *ctx);

u32 Compare(u16 value0, u16 value1);

BOOL ScrCmd_Unused_00B(ScriptContext *ctx);

BOOL ScrCmd_Unused_00C(ScriptContext *ctx);

BOOL ScrCmd_Unused_00D(ScriptContext *ctx);

BOOL ScrCmd_Unused_00E(ScriptContext *ctx);

BOOL ScrCmd_Unused_00F(ScriptContext *ctx);

BOOL ScrCmd_Unused_010(ScriptContext *ctx);

BOOL ScrCmd_CompareVarToValue(ScriptContext *ctx);

BOOL ScrCmd_CompareVarToVar(ScriptContext *ctx);

BOOL ScrCmd_Unused_013(ScriptContext *ctx);

BOOL ScrCmd_CallCommonScript(ScriptContext *ctx);

BOOL ScriptContext_WaitSubContext(ScriptContext *ctx);

BOOL ScrCmd_ReturnCommonScript(ScriptContext *ctx);

BOOL ScrCmd_GoTo(ScriptContext *ctx);

BOOL ScrCmd_Unused_017(ScriptContext *ctx);

BOOL ScrCmd_Unused_018(ScriptContext *ctx);

BOOL ScrCmd_Unused_019(ScriptContext *ctx);

BOOL ScrCmd_Call(ScriptContext *ctx);

BOOL ScrCmd_Return(ScriptContext *ctx);

BOOL ScrCmd_GoToIf(ScriptContext *ctx);

BOOL ScrCmd_CallIf(ScriptContext *ctx);

BOOL ScrCmd_SetFlag(ScriptContext *ctx);

BOOL ScrCmd_ClearFlag(ScriptContext *ctx);

BOOL ScrCmd_CheckFlag(ScriptContext *ctx);

BOOL ScrCmd_CheckFlagFromVar(ScriptContext *ctx);

BOOL ScrCmd_SetFlagFromVar(ScriptContext *ctx);

BOOL ScrCmd_SetTrainerFlag(ScriptContext *ctx);

BOOL ScrCmd_ClearTrainerFlag(ScriptContext *ctx);

BOOL ScrCmd_CheckTrainerFlag(ScriptContext *ctx);

BOOL ScrCmd_AddVar(ScriptContext *ctx);

BOOL ScrCmd_SubVar(ScriptContext *ctx);

BOOL ScrCmd_SetVarFromValue(ScriptContext *ctx);

BOOL ScrCmd_SetVarFromVar(ScriptContext *ctx);

BOOL ScrCmd_Unused_02A(ScriptContext *ctx);

BOOL ScrCmd_MessageInstant(ScriptContext *ctx);

BOOL ScrCmd_MessageFromBankInstant(ScriptContext *ctx);

BOOL ScrCmd_MessageFromBank(ScriptContext *ctx);

BOOL ScrCmd_SentenceInstant(ScriptContext *ctx);

BOOL ScrCmd_Sentence(ScriptContext *ctx);

BOOL ScrCmd_PrintBattleTowerIntroMessage(ScriptContext *ctx);

BOOL ScrCmd_MessageSeenBanlistSpecies(ScriptContext *ctx);

BOOL ScrCmd_MessageUnown(ScriptContext *ctx);

BOOL ScrCmd_Message(ScriptContext *ctx);

BOOL ScriptContext_WaitForFinishedPrinting(ScriptContext *ctx);

BOOL ScrCmd_MessageVar(ScriptContext *ctx);

BOOL ScrCmd_MessageAutoScroll(ScriptContext *ctx);

BOOL ScrCmd_MessageNoSkip(ScriptContext *ctx);

BOOL ScrCmd_MessageFromTrainerType(ScriptContext *ctx);

BOOL ScrCmd_MessageSynchronized(ScriptContext *ctx);

BOOL ScrCmd_WaitABPress(ScriptContext *ctx);

BOOL ScriptContext_CheckABPress(ScriptContext *ctx)
{
    // this doesn't match using == TRUE or leaving off a comparison entirely
    return (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_B)) != FALSE;
}

BOOL ScrCmd_WaitABPressTime(ScriptContext *ctx);

BOOL ScriptContext_DecrementABPressTimer(ScriptContext *ctx);

BOOL ScrCmd_WaitButton(ScriptContext *ctx);

BOOL ScriptContext_CheckABXPadPress(ScriptContext *ctx);

BOOL ScrCmd_WaitABPadPress(ScriptContext *ctx);

BOOL ScriptContext_CheckABPadPress(ScriptContext *ctx);

BOOL ScrCmd_OpenMessage(ScriptContext *ctx);

BOOL ScrCmd_CloseMessage(ScriptContext *ctx);

BOOL ScrCmd_CloseMessageWithoutErasing(ScriptContext *ctx);

// this command is unused
BOOL ScrCmd_ScrollBG3(ScriptContext *ctx);

BOOL ScriptContext_ScrollBG3(ScriptContext *ctx);

BOOL ScrCmd_DrawSignpostInstantMessage(ScriptContext *ctx);

BOOL ScrCmd_DrawSignpostTextBox(ScriptContext *ctx);

BOOL ScrCmd_SetSignpostCommand(ScriptContext *ctx);

BOOL ScrCmd_WaitForSignpostDone(ScriptContext *ctx);

BOOL WaitForSignpostDone(ScriptContext *ctx);

BOOL ScrCmd_DrawSignpostScrollingMessage(ScriptContext *ctx);

BOOL WaitScrollingSignpostInput(ScriptContext *ctx);

BOOL ScrCmd_GetSignpostInput(ScriptContext *ctx);

BOOL HandleSignpostInput(ScriptContext *ctx);

BOOL ScrCmd_ShowStartMenu(ScriptContext *ctx);

BOOL ScrCmd_ShowYesNoMenu(ScriptContext *ctx);

BOOL ScriptContext_WaitForYesNoResult(ScriptContext *ctx);

BOOL ScrCmd_ShowSavingIcon(ScriptContext *ctx);

BOOL ScrCmd_HideSavingIcon(ScriptContext *ctx);

BOOL ScrCmd_InitGlobalTextMenu(ScriptContext *ctx);

BOOL ScrCmd_InitLocalTextMenu(ScriptContext *ctx);

BOOL ScrCmd_AddMenuEntryImm(ScriptContext *ctx);

BOOL ScrCmd_AddMenuEntry(ScriptContext *ctx);

BOOL ScrCmd_ShowMenu(ScriptContext *ctx);

BOOL ResumeOnMenuSelection(ScriptContext *ctx);

BOOL ScrCmd_ShowUnionRoomMenu(ScriptContext *ctx);

BOOL ResumeOnSelectionOrDisconnect(ScriptContext *ctx);

BOOL ScrCmd_InitGlobalTextListMenu(ScriptContext *ctx);

BOOL ScrCmd_InitLocalTextListMenu(ScriptContext *ctx);

BOOL ScrCmd_AddListMenuEntry(ScriptContext *ctx);

BOOL ScrCmd_ShowListMenu(ScriptContext *ctx);

BOOL ScrCmd_ShowListMenuSetWidth(ScriptContext *ctx);

BOOL ScrCmd_ShowListMenuRememberCursor(ScriptContext *ctx);

BOOL ScrCmd_ShowMenuMultiColumn(ScriptContext *ctx);

BOOL ScrCmd_SetMenuXOriginSide(ScriptContext *ctx);

BOOL ScrCmd_SetMenuYOriginSide(ScriptContext *ctx);

BOOL ScrCmd_ApplyMovement(ScriptContext *ctx);

BOOL ScrCmd_Unused_2A1(ScriptContext *ctx);

MapObject *GetLocalMapObjByIndex(FieldSystem *fieldSystem, int localID);

BOOL ScrCmd_WaitMovement(ScriptContext *ctx);

BOOL ScriptContext_WaitForMovement(ScriptContext *ctx);

void sub_02040F28(FieldSystem *fieldSystem, SysTask *param1, MapObjectAnimCmd *param2);

void sub_02040F5C(SysTask *task, void *param1);

BOOL ScrCmd_LockAll(ScriptContext *ctx);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern u8 Unk_021C07E0 __asm__("dp_plat_scrcmd_Unk_021C07E0");
#else
extern u8 Unk_021C07E0;
#endif

static inline void inline_020410F4(void)
{
    Unk_021C07E0 = 0;
}

static inline BOOL inline_020410F4_1(int mask)
{
    return (Unk_021C07E0 & mask) != 0;
}

static inline void inline_020410F4_2(int mask)
{
    Unk_021C07E0 |= mask;
}

static inline void inline_020410F4_3(int mask)
{
    Unk_021C07E0 &= (0xff ^ mask);
}

BOOL sub_02041004(ScriptContext *ctx);

BOOL sub_020410CC(ScriptContext *ctx);

BOOL ScrCmd_LockLastTalked(ScriptContext *ctx);

BOOL ScrCmd_ReleaseAll(ScriptContext *ctx);

BOOL ScrCmd_LockObject(ScriptContext *ctx);

BOOL ScrCmd_ReleaseObject(ScriptContext *ctx);

BOOL ScrCmd_AddObject(ScriptContext *ctx);

BOOL ScrCmd_RemoveObject(ScriptContext *ctx);

BOOL ScrCmd_AddFreeCamera(ScriptContext *ctx);

BOOL ScrCmd_RestoreCamera(ScriptContext *ctx);

BOOL ScrCmd_AddCameraOverrideObject(ScriptContext *ctx);

BOOL ScrCmd_RemoveCameraOverrideObject(ScriptContext *ctx);

BOOL ScrCmd_FacePlayer(ScriptContext *ctx);

BOOL ScrCmd_GetPlayerMapPos(ScriptContext *ctx);

BOOL ScrCmd_Unused_06A(ScriptContext *ctx);

BOOL ScrCmd_GetPlayerDir(ScriptContext *ctx);

BOOL ScrCmd_MoveCamera(ScriptContext *ctx);

BOOL ScrCmd_SetObjectFlagIsPersistent(ScriptContext *ctx);

BOOL ScrCmd_SetMovementType(ScriptContext *ctx);

BOOL ScrCmd_GetMovementType(ScriptContext *ctx);

BOOL ScrCmd_Unused_06E(ScriptContext *ctx);

BOOL ScrCmd_CountUniqueSealsInSealCase(ScriptContext *ctx);

BOOL ScrCmd_CountSealOccurence(ScriptContext *ctx);

BOOL ScrCmd_GiveOrTakeSeal(ScriptContext *ctx);

BOOL ScrCmd_GetPartyMonForm(ScriptContext *ctx);

BOOL ScrCmd_SelectMoveTutorPokemon(ScriptContext *ctx);

BOOL ScrCmd_OpenPartyMenuForTrade(ScriptContext *ctx);

BOOL ScrCmd_OpenPartyMenuForUnionRoomBattle(ScriptContext *ctx);

BOOL ScrCmd_GetSelectedPartySlot(ScriptContext *ctx);

BOOL ScrCmd_GetBattleHallSelectedSlots(ScriptContext *ctx);

BOOL ScrCmd_GetBattleCastleSelectedSlots(ScriptContext *ctx);

BOOL ScrCmd_GetBattleArcadeSelectedSlots(ScriptContext *ctx);

BOOL ScrCmd_OpenPartyMenuForContest(ScriptContext *ctx);

BOOL ScrCmd_GetContestPartyMenuResult(ScriptContext *ctx);

BOOL ScrCmd_SetMonSummary(ScriptContext *ctx);

BOOL ScrCmd_GetMonPartySlot(ScriptContext *ctx);

BOOL ScrCmd_OpenSummaryScreenTeachMove(ScriptContext *ctx);

BOOL ScrCmd_GetSummarySelectedMoveSlot(ScriptContext *ctx);

BOOL ScrCmd_GetRematchTrainerID(ScriptContext *ctx);

BOOL ScrCmd_GetOverworldWeather(ScriptContext *ctx);

BOOL ScrCmd_Unused_09C(ScriptContext *ctx);

BOOL ScrCmd_Unused_09D(ScriptContext *ctx);

BOOL ScrCmd_Unused_09E(ScriptContext *ctx);

BOOL ScrCmd_Unused_09F(ScriptContext *ctx);

BOOL sub_02041CC8(ScriptContext *ctx);

BOOL ScriptContext_WaitForPokemonStorageClose(ScriptContext *ctx);

BOOL sub_02041D3C(ScriptContext *ctx);

BOOL ScriptContext_WaitForApplicationExit(ScriptContext *ctx);

BOOL ScrCmd_ReturnToField(ScriptContext *ctx);

BOOL ScrCmd_WaitForTransition(ScriptContext *ctx);

BOOL ImageClipsSlotHasData(FieldSystem *fieldSystem, int param1, int slot);

UnkStruct_02041DC8 *sub_02041DC8(enum HeapID heapID, FieldSystem *fieldSystem, int param2, int slot);

BOOL ScrCmd_0A2(ScriptContext *ctx);

BOOL ScrCmd_0A3(ScriptContext *ctx);

BOOL ScrCmd_Unused_0A4(ScriptContext *ctx);

BOOL ScrCmd_GetCurNetID(ScriptContext *ctx);

BOOL ScrCmd_DrawPokemonPreview(ScriptContext *ctx);

BOOL ScrCmd_DrawPokemonPreviewFromPartySlot(ScriptContext *ctx);

BOOL ScrCmd_RemovePokemonPreview(ScriptContext *ctx);

BOOL ScrCmd_SetPokemonPreviewAnim(ScriptContext *ctx);

BOOL ScrCmd_WaitPokemonPreviewAnim(ScriptContext *ctx);

BOOL ScriptContext_WaitForPreviewAnimFinished(ScriptContext *ctx);

BOOL ScrCmd_StartVsSeeker(ScriptContext *ctx);

BOOL ScrCmd_SetMoveCodeForFacingDirection(ScriptContext *ctx);

BOOL ScrCmd_0A5(ScriptContext *ctx);

BOOL ScrCmd_30E(ScriptContext *ctx);

BOOL ScrCmd_0A6(ScriptContext *ctx);

BOOL ScrCmd_ShowDressUpPhoto(ScriptContext *ctx);

BOOL ScrCmd_0A8(ScriptContext *ctx);

BOOL ScrCmd_DressUpPhotoHasData(ScriptContext *ctx);

BOOL ScrCmd_ContestPhotoHasData(ScriptContext *ctx);

BOOL ScrCmd_SetDressUpPhotoTitle(ScriptContext *ctx);

BOOL ScrCmd_205(ScriptContext *ctx);

BOOL ScrCmd_StartLibraryTV(ScriptContext *ctx);

BOOL ScrCmd_OpenSealCapsuleEditor(ScriptContext *ctx);

BOOL ScrCmd_OpenRegionMap(ScriptContext *ctx);

BOOL ScrCmd_OpenPoffinCooking(ScriptContext *ctx);

BOOL ScrCmd_CheckCanCookPoffin(ScriptContext *ctx);

BOOL ScrCmd_OpenBattleTowerRecordsApp(ScriptContext *ctx);

BOOL ScrCmd_OpenPokemonStorage(ScriptContext *ctx);

BOOL ScrCmd_0AC(ScriptContext *ctx);

BOOL ScrCmd_OpenUnionRoomTrainerCase(ScriptContext *ctx);

BOOL ScrCmd_0AE(ScriptContext *ctx);

BOOL ScrCmd_0AF(ScriptContext *ctx);

BOOL ScrCmd_ClearGame(ScriptContext *ctx);

BOOL ScrCmd_OpenPCHallOfFameScreen(ScriptContext *ctx);

BOOL ScrCmd_CheckIsHallOfFameCorrupted(ScriptContext *ctx);

BOOL ScrCmd_TryStartGTSApp(ScriptContext *ctx);

BOOL ScrCmd_0B3(ScriptContext *ctx);

BOOL ScrCmd_StartChooseStarterScene(ScriptContext *ctx);

BOOL ScrCmd_SaveChosenStarter(ScriptContext *ctx);

BOOL ScrCmd_OpenBag(ScriptContext *ctx);

BOOL ScrCmd_GetSelectedItem(ScriptContext *ctx);

BOOL ScrCmd_Unused_0BA(ScriptContext *ctx);

BOOL ScrCmd_OpenPokemonNamingScreen(ScriptContext *ctx);

BOOL ScrCmd_OpenShayminTabletNamingScreen(ScriptContext *ctx);

BOOL ScrCmd_2C6(ScriptContext *ctx);

BOOL ScrCmd_IsCommGameCodePlatinum(ScriptContext *ctx);

BOOL ScrCmd_ChooseCustomMessageWord(ScriptContext *ctx);

BOOL ScrCmd_ChooseTwoCustomMessageWords(ScriptContext *ctx);

BOOL ScrCmd_BufferCustomMessageWord(ScriptContext *ctx);

BOOL ScrCmd_FadeScreen(ScriptContext *ctx);

BOOL ScrCmd_WaitFadeScreen(ScriptContext *ctx);

BOOL ScriptContext_ScreenWipeDone(ScriptContext *ctx);

BOOL ScrCmd_Warp(ScriptContext *ctx);

BOOL ScrCmd_WarpToColosseum(ScriptContext *ctx);

BOOL ScrCmd_204(ScriptContext *ctx);

BOOL ScrCmd_GetPreviousMapID(ScriptContext *ctx);

BOOL ScrCmd_GetCurrentMapID(ScriptContext *ctx);

BOOL ScrCmd_UseRockClimb(ScriptContext *ctx);

BOOL ScrCmd_UseSurf(ScriptContext *ctx);

BOOL ScrCmd_UseWaterfall(ScriptContext *ctx);

BOOL ScrCmd_UseFly(ScriptContext *ctx);

BOOL ScrCmd_0C3(ScriptContext *ctx);

BOOL ScrCmd_0C4(ScriptContext *ctx);

BOOL ScrCmd_PlayHMCutIn(ScriptContext *ctx);

BOOL ScriptContext_WaitForHMCutInFinished(ScriptContext *ctx);

BOOL ScrCmd_ChangeIntoContestAttire(ScriptContext *ctx);

BOOL ScrCmd_CheckPlayerOnBike(ScriptContext *ctx);

BOOL ScrCmd_SetPlayerBike(ScriptContext *ctx);

BOOL ScrCmd_SetCyclingBGM(ScriptContext *ctx);

BOOL ScrCmd_ForceBicycling(ScriptContext *ctx);

BOOL ScrCmd_GetPlayerState(ScriptContext *ctx);

BOOL ScrCmd_SetPlayerState(ScriptContext *ctx);

BOOL ScrCmd_ChangePlayerState(ScriptContext *ctx);

BOOL ScrCmd_GetSwarmMapAndSpecies(ScriptContext *ctx);

BOOL ScrCmd_GetPlayerStarterSpecies(ScriptContext *ctx);

BOOL ScrCmd_PrintTrainerDialogue(ScriptContext *ctx);

BOOL ScrCmd_StartBattleClient(ScriptContext *ctx);

BOOL sub_02042F74(ScriptContext *ctx);

BOOL ScrCmd_StartBattleServer(ScriptContext *ctx);

BOOL sub_0204300C(ScriptContext *ctx);

BOOL ScrCmd_Unused_0F4(ScriptContext *ctx);

BOOL ScrCmd_Unused_0F5(ScriptContext *ctx);

BOOL ScrCmd_StartLinkBattle(ScriptContext *ctx);

BOOL ScrCmd_Unused_0F7(ScriptContext *ctx);

BOOL ScrCmd_SetSpecialLocation(ScriptContext *ctx);

BOOL ScrCmd_GetFloorsAbove(ScriptContext *ctx);

BOOL ScrCmd_ShowCurrentFloor(ScriptContext *ctx);

BOOL ScrCmd_GetLocalDexSeenCount(ScriptContext *ctx);

BOOL ScrCmd_GetLocalDexCaughtCount_Unused(ScriptContext *ctx);

BOOL ScrCmd_GetNationalDexSeenCount(ScriptContext *ctx);

BOOL ScrCmd_GetNationalDexCaughtCount(ScriptContext *ctx);

BOOL ScrCmd_Unused_122(ScriptContext *ctx);

BOOL ScrCmd_LoadPokedexRating(ScriptContext *ctx);

BOOL ScrCmd_StartWildBattle(ScriptContext *ctx);

BOOL ScrCmd_StartLegendaryBattle(ScriptContext *ctx);

BOOL ScrCmd_StartGiratinaOriginBattle(ScriptContext *ctx);

BOOL ScrCmd_StartFatefulEncounter(ScriptContext *ctx);

BOOL ScrCmd_StartFirstBattle(ScriptContext *ctx);

BOOL ScrCmd_StartCatchingTutorial(ScriptContext *ctx);

BOOL ScrCmd_SlatherHoneyTree(ScriptContext *ctx);

BOOL ScrCmd_GetHoneyTreeStatus(ScriptContext *ctx);

BOOL ScrCmd_StartHoneyTreeBattle(ScriptContext *ctx);

BOOL ScrCmd_StopHoneyTreeShaking(ScriptContext *ctx);

BOOL ScrCmd_StartSignatureApp(ScriptContext *ctx);

BOOL ScrCmd_CheckSaveType(ScriptContext *ctx);

BOOL ScrCmd_TrySaveGame(ScriptContext *ctx);

BOOL ScrCmd_SaveExtraData(ScriptContext *ctx);

BOOL ScrCmd_CheckIsMiscSaveInit(ScriptContext *ctx);

BOOL ScrCmd_EnablePoketch(ScriptContext *ctx);

BOOL ScrCmd_CheckPoketchEnabled(ScriptContext *ctx);

BOOL ScrCmd_RegisterPoketchApp(ScriptContext *ctx);

BOOL ScrCmd_CheckPoketchAppRegistered(ScriptContext *ctx);

BOOL ScrCmd_135(ScriptContext *ctx);

BOOL sub_02043678(ScriptContext *ctx);

BOOL ScrCmd_ClearReceivedTempDataAllPlayers(ScriptContext *ctx);

BOOL ScrCmd_Unused_137(ScriptContext *ctx);

BOOL ScrCmd_GetUnionRoomTealaMessage(ScriptContext *ctx);

BOOL ScrCmd_139(ScriptContext *ctx);

BOOL ScrCmd_DoUnionRoomGreeting(ScriptContext *ctx);

BOOL ScrCmd_InitCommFieldCmd(ScriptContext *ctx);

BOOL ScrCmd_13E(ScriptContext *ctx);

BOOL sub_020437E8(ScriptContext *ctx);

BOOL ScrCmd_GetUnionRoomMessage(ScriptContext *ctx);

BOOL ScrCmd_2BA(ScriptContext *ctx);

BOOL ScrCmd_140(ScriptContext *ctx);

BOOL ScrCmd_146(ScriptContext *ctx);

BOOL ScrCmd_141(ScriptContext *ctx);

BOOL sub_02043938(ScriptContext *ctx);

BOOL ScrCmd_142(ScriptContext *ctx);

BOOL ScrCmd_13A(ScriptContext *ctx);

BOOL ScrCmd_13B(ScriptContext *ctx);

BOOL ScrCmd_143(ScriptContext *ctx);

BOOL ScrCmd_144(ScriptContext *ctx);

BOOL sub_020439F4(ScriptContext *ctx);

BOOL ScrCmd_145(ScriptContext *ctx);

BOOL sub_02043A4C(ScriptContext *ctx);

BOOL ScrCmd_153(ScriptContext *ctx);

BOOL ScrCmd_LoadTrainerAppearances(ScriptContext *ctx);

BOOL ScrCmd_GetTrainerInfoTrainerClass(ScriptContext *ctx);

BOOL ScrCmd_CalculateTrainerInfoAppearance(ScriptContext *ctx);

BOOL ScrCmd_SetTrainerInfoAppearance(ScriptContext *ctx);

BOOL ScrCmd_BlackOutFromBattle2(ScriptContext *ctx);

BOOL ScrCmd_SetBlackOutWarpId(ScriptContext *ctx);

BOOL ScrCmd_GetPlayerGender(ScriptContext *ctx);

BOOL ScrCmd_HealParty(ScriptContext *ctx);

BOOL ScrCmd_Dummy14F(ScriptContext *ctx);

BOOL ScrCmd_EndCommunication(ScriptContext *ctx);

BOOL ScriptContext_WaitForCommManIsDeleted(ScriptContext *ctx);

BOOL ScrCmd_2BB(ScriptContext *ctx);

BOOL ScrCmd_FieldCommEnterBattleRoom(ScriptContext *ctx);

BOOL ScrCmd_SetCommPlayerDir(ScriptContext *ctx);

BOOL ScrCmd_CheckPocketHasItems(ScriptContext *ctx);

BOOL ScrCmd_SetObjectEventPos(ScriptContext *ctx);

BOOL ScrCmd_SetPosition(ScriptContext *ctx);

BOOL ScrCmd_SetObjectEventMovementType(ScriptContext *ctx);

BOOL ScrCmd_SetObjectEventDir(ScriptContext *ctx);

BOOL ScrCmd_SetWarpEventPos(ScriptContext *ctx);

BOOL ScrCmd_SetBgEventPos(ScriptContext *ctx);

BOOL ScrCmd_18C(ScriptContext *ctx);

BOOL ScrCmd_StoreSaveResult(ScriptContext *ctx);

BOOL ScrCmd_LoadDoorAnimation(ScriptContext *ctx);

BOOL ScrCmd_WaitForAnimation(ScriptContext *ctx);

BOOL ScrCmd_UnloadAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayDoorOpenAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayDoorCloseAnimation(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForPastoriaGym(ScriptContext *ctx);

BOOL ScrCmd_PressPastoriaGymButton(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForHearthomeGym(ScriptContext *ctx);

BOOL ScrCmd_MoveHearthomeGymDPLift(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForCanalaveGym(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForVeilstoneGym(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForSunyshoreGym(ScriptContext *ctx);

BOOL ScrCmd_PressSunyshoreGymButton(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForEternaGym(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForVilla(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForDistortionWorld(ScriptContext *ctx);

BOOL ScrCmd_GetPlayer3DPos(ScriptContext *ctx);

BOOL ScrCmd_HatchEgg(ScriptContext *ctx);

BOOL ScrCmd_Dummy19E(ScriptContext *ctx);

BOOL ScriptContext_UndergroundVendorsDummy(ScriptContext *ctx);

BOOL ScrCmd_UndergroundNPCMessage(ScriptContext *ctx);

BOOL ScriptContext_WaitForFinishedPrinting2(ScriptContext *ctx);

BOOL ScrCmd_CloseUndergroundNPCMessage(ScriptContext *ctx);

BOOL ScrCmd_BufferTreasureNameForUndergroundVendor_Unused(ScriptContext *ctx);

BOOL ScrCmd_BufferTrapNameForUndergroundVendor_Unused(ScriptContext *ctx);

BOOL ScrCmd_Unused_03F(ScriptContext *ctx);

BOOL ScrCmd_ShowObject(ScriptContext *ctx);

BOOL ScrCmd_HideObject(ScriptContext *ctx);

BOOL ScrCmd_1B3(ScriptContext *ctx);

BOOL ScrCmd_CountMailInMailbox(ScriptContext *ctx);

BOOL ScrCmd_StartRankingsMachine(ScriptContext *ctx);

BOOL ScrCmd_GetTimeOfDay(ScriptContext *ctx);

BOOL ScrCmd_GetRandom(ScriptContext *ctx);

BOOL ScrCmd_GetRandom2(ScriptContext *ctx);

BOOL ScrCmd_CalcSizeContestResult(ScriptContext *ctx);

BOOL ScrCmd_UpdateSizeContestRecord(ScriptContext *ctx);

BOOL ScrCmd_BufferPartyPokemonSize(ScriptContext *ctx);

BOOL ScrCmd_BufferSizeContestRecord(ScriptContext *ctx);

BOOL ScrCmd_InitSizeContestRecord(ScriptContext *ctx);

BOOL ScrCmd_GiveJournal(ScriptContext *ctx);

BOOL ScrCmd_CreateJournalEvent(ScriptContext *ctx);

BOOL ScrCmd_Unused_1CE(ScriptContext *ctx);

BOOL ScrCmd_AddAccessory(ScriptContext *ctx);

BOOL ScrCmd_CanFitAccessory(ScriptContext *ctx);

BOOL ScrCmd_Unused_1D4(ScriptContext *ctx);

BOOL ScrCmd_AddContestBackdrop(ScriptContext *ctx);

BOOL ScrCmd_CheckBackdrop(ScriptContext *ctx);

BOOL ScrCmd_CheckLocalDexCompleted(ScriptContext *ctx);

BOOL ScrCmd_CheckNationalDexCompleted(ScriptContext *ctx);

BOOL ScrCmd_ShowDiplomaSinnoh(ScriptContext *ctx);

BOOL ScrCmd_ShowDiplomaNationalDex(ScriptContext *ctx);

BOOL ScrCmd_AddTrophyGardenMon(ScriptContext *ctx);

BOOL ScrCmd_GetTrophyGardenSlot1Species(ScriptContext *ctx);

BOOL ScrCmd_Unused_1EF(ScriptContext *ctx);

BOOL ScrCmd_IncrementGameRecord(ScriptContext *ctx);

BOOL ScrCmd_Unused_1E6(ScriptContext *ctx);

BOOL ScrCmd_Unused_1E7(ScriptContext *ctx);

BOOL ScrCmd_AddToGameRecord(ScriptContext *ctx);

BOOL ScrCmd_AddToGameRecordBigValue(ScriptContext *ctx);

BOOL ScrCmd_StartEndSafariGame(ScriptContext *ctx);

BOOL ScrCmd_StartGreatMarshLookout(ScriptContext *ctx);

BOOL ScrCmd_20D(ScriptContext *ctx);

BOOL ScrCmd_InitGreatMarshTram(ScriptContext *ctx);

BOOL ScrCmd_MoveGreatMarshTram(ScriptContext *ctx);

BOOL ScrCmd_CheckGreatMarshTramLocation(ScriptContext *ctx);

BOOL ScrCmd_SetPlayerHeightCalculationEnabled(ScriptContext *ctx);

BOOL ScrCmd_GetSpiritombCounter(ScriptContext *ctx);

BOOL ScrCmd_GetRandomSeenSpecies(ScriptContext *ctx);

BOOL ScrCmd_SetNewsPressDeadline(ScriptContext *ctx);

BOOL ScrCmd_GetNewsPressDeadline(ScriptContext *ctx);

BOOL ScrCmd_EnableSwarms(ScriptContext *ctx);

BOOL ScrCmd_ActivateRoamingPokemon(ScriptContext *ctx);

BOOL ScrCmd_InitNPCTrade(ScriptContext *ctx);

BOOL ScrCmd_GetNPCTradeSpecies(ScriptContext *ctx);

BOOL ScrCmd_GetNPCTradeRequestedSpecies(ScriptContext *ctx);

BOOL ScrCmd_StartNPCTrade(ScriptContext *ctx);

BOOL ScrCmd_FinishNPCTrade(ScriptContext *ctx);

BOOL ScrCmd_TurnOnPokedexLanguageDetection(ScriptContext *ctx);

BOOL ScrCmd_TurnOnPokedexFormDetection(ScriptContext *ctx);

BOOL ScrCmd_GetSetNationalDexEnabled(ScriptContext *ctx);

BOOL ScrCmd_GetPartyMonEVTotal(ScriptContext *ctx);

BOOL ScrCmd_GetDayOfWeek(ScriptContext *ctx);

BOOL ScrCmd_OpenBattleRegulationMenu(ScriptContext *ctx);

BOOL ScrCmd_GetPartyMonFootprintType(ScriptContext *ctx);

BOOL ScrCmd_PlayPokecenterHealingAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayElevatorAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayBoatCutscene(ScriptContext *ctx);

BOOL ScrCmd_GetGameVersion(ScriptContext *ctx);

BOOL ScrCmd_GetWallpaperFromCustomMessageWords(ScriptContext *ctx);

BOOL ScrCmd_GetCapturedFlagCount(ScriptContext *ctx);

BOOL ScrCmd_LoadPCAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayPCBootUpAnimation(ScriptContext *ctx);

BOOL ScrCmd_PlayPCShutDownAnimation(ScriptContext *ctx);

void FieldSystem_WriteSpeciesSeen(FieldSystem *fieldSystem, u16 species);

BOOL ScrCmd_SetSpeciesSeen(ScriptContext *ctx);

BOOL ScrCmd_GetPCBoxesFreeSlotCount(ScriptContext *ctx);

BOOL ScrCmd_258(ScriptContext *ctx);

BOOL ScrCmd_259(ScriptContext *ctx);

BOOL ScrCmd_PlayHallOfFameHealingAnimation(ScriptContext *ctx);

BOOL ScrCmd_InitPersistedMapFeaturesForPlatformLift(ScriptContext *ctx);

BOOL ScrCmd_TriggerPlatformLift(ScriptContext *ctx);

BOOL ScrCmd_CheckPlatformLiftNotUsedWhenEnteredMap(ScriptContext *ctx);

BOOL ScrCmd_InitLakeGuardianContainmentUnits(ScriptContext *ctx);

BOOL ScrCmd_DeactivateLakeGuardianContainmentUnits(ScriptContext *ctx);

BOOL ScrCmd_IncrementTrainerScore2(ScriptContext *ctx);

BOOL ScrCmd_CheckPartyHasSpecies2(ScriptContext *ctx);

BOOL ScrCmd_ChangeDeoxysForm(ScriptContext *ctx);

BOOL ScrCmd_CheckPartyCombeeGenderCount(ScriptContext *ctx);

BOOL ScrCmd_HidePoketch(ScriptContext *ctx);

BOOL ScrCmd_ShowPoketch(ScriptContext *ctx);

BOOL ScrCmd_267(ScriptContext *ctx);

BOOL ScrCmd_GetHour(ScriptContext *ctx);

BOOL ScrCmd_ShakeObject(ScriptContext *ctx);

BOOL ScrCmd_FlickerObject(ScriptContext *ctx);

BOOL ScrCmd_CheckHasAllLegendaryTitansInParty(ScriptContext *ctx);

BOOL ScrCmd_TryGetRandomMassageGirlAccessory(ScriptContext *ctx);

BOOL ScrCmd_GetGBACartridgeVersion(ScriptContext *ctx);

BOOL ScrCmd_ClearSpiritombCounter(ScriptContext *ctx);

BOOL ScrCmd_SetHiddenLocation(ScriptContext *ctx);

BOOL ScrCmd_BufferContestBackdropName(ScriptContext *ctx);

BOOL ScrCmd_CheckBonusRoundStreak(ScriptContext *ctx);

BOOL ScrCmd_GetDailyRandomLevel(ScriptContext *ctx);

BOOL ScrCmd_RemoveAccessory(ScriptContext *ctx);

BOOL ScrCmd_UseVistaLighthouseBinoculars(ScriptContext *ctx);

BOOL ScrCmd_InitDailyRandomLevel(ScriptContext *ctx);

BOOL ScrCmd_TryBufferAndUnlockRandomToughWord(ScriptContext *ctx);

BOOL ScrCmd_CheckAllToughWordsUnlocked(ScriptContext *ctx);

BOOL ScrCmd_CheckIsDepartmentStoreRegular(ScriptContext *ctx);

BOOL ScrCmd_CheckIsTodayPlayerBirthday(ScriptContext *ctx);

BOOL ScrCmd_GetUnownFormsSeenCount(ScriptContext *ctx);

BOOL ScrCmd_InitTurnbackCave(ScriptContext *ctx);

BOOL ScrCmd_GetUndergroundItemsGivenAway(ScriptContext *ctx);

BOOL ScrCmd_GetUndergroundFossilsUnearthed(ScriptContext *ctx);

BOOL ScrCmd_GetUndergroundTrapsSet(ScriptContext *ctx);

BOOL ScrCmd_GivePoffin(ScriptContext *ctx);

BOOL ScrCmd_CheckHasEmptyPoffinCaseSlot(ScriptContext *ctx);

BOOL ScrCmd_GetEmptyPoffinCaseSlotCount(ScriptContext *ctx);

BOOL ScrCmd_CheckDistributionEvent(ScriptContext *ctx);

BOOL ScrCmd_GetLeagueVictories(ScriptContext *ctx);

BOOL ScrCmd_OpenPartyMenuForDaycare(ScriptContext *ctx);

BOOL ScrCmd_GetDayCarePartyMenuResult(ScriptContext *ctx);

BOOL ScrCmd_CheckShouldShowGhost(ScriptContext *ctx);

BOOL ScrCmd_StartDestroyObstacleAnimation(ScriptContext *ctx);

BOOL ScrCmd_GetUndergroundTalkCounter(ScriptContext *ctx);

BOOL ScrCmd_29F(ScriptContext *ctx);

BOOL ScrCmd_CheckHasWiFiListValidLogin(ScriptContext *ctx);

BOOL ScrCmd_GetWiFListValidFriendsCount(ScriptContext *ctx);

BOOL ScrCmd_TrySetUnusedCollectedOrbFlag(ScriptContext *ctx);

BOOL ScrCmd_CheckItemIsPlate(ScriptContext *ctx);

BOOL ScrCmd_CheckIsMysteryGiftPhrase(ScriptContext *ctx);

BOOL ScrCmd_UnlockMysteryGift(ScriptContext *ctx);

BOOL ScrCmd_GetTrainerCasePlayerMessage(ScriptContext *ctx);

BOOL ScrCmd_2B0(ScriptContext *ctx);

BOOL ScrCmd_DestroyNetworkIcon(ScriptContext *ctx);

BOOL ScrCmd_2B2(ScriptContext *ctx);

BOOL ScrCmd_2B5(ScriptContext *ctx);

BOOL ScrCmd_2B6(ScriptContext *ctx);

BOOL ScrCmd_GetTrainerCardLevel(ScriptContext *ctx);

BOOL ScrCmd_OpenSaveInfo(ScriptContext *ctx);

BOOL ScrCmd_CloseSaveInfo(ScriptContext *ctx);

BOOL ScrCmd_Unused_2C3(ScriptContext *ctx);

BOOL ScrCmd_LaunchBattleFrontierScene(ScriptContext *ctx);

BOOL ScrCmd_AdvanceEternaGymClock(ScriptContext *ctx);

void sub_020462C0(SysTask *ctx, void *param1);

BOOL ScrCmd_2CD(ScriptContext *ctx);

BOOL ScrCmd_Unused_2CE(ScriptContext *ctx);

BOOL ScrCmd_PokeMartFrontier(ScriptContext *ctx);

BOOL ScrCmd_OpenFrontierRecordsApp(ScriptContext *ctx);

BOOL ScrCmd_OpenScratchOffCardsApp(ScriptContext *ctx);

BOOL ScrCmd_FreeScratchOffCardsArgs(ScriptContext *ctx);

BOOL ScrCmd_GetScratchOffCardsWonItem(ScriptContext *ctx);

extern const u16 sBattlegroundGymLeaders[8];

extern const u16 sBattlegroundStatTrainers[5];

BOOL ScrCmd_GetRandomBattlegroundTrainers(ScriptContext *ctx);

u8 GetRandomBattlegroundGymLeaderID(u16 trainer1ID, u16 trainer2ID, u16 trainer3ID, u16 trainer4ID);

u8 GetRandomBattlegroundStatTrainerID(u16 trainer1ID, u16 trainer2ID, u16 trainer3ID, u16 trainer4ID);

BOOL ScrCmd_2F6(ScriptContext *ctx);

BOOL ScrCmd_2F7(ScriptContext *ctx);

BOOL ScrCmd_2FB(ScriptContext *ctx);

BOOL ScrCmd_CheckABPress(ScriptContext *ctx);

BOOL ScrCmd_GetRotomFormsInSave(ScriptContext *ctx);

u32 SaveData_GetRotomFormsInSave(SaveData *saveData);

BOOL ScrCmd_IncrementTrainerScore(ScriptContext *ctx);

BOOL ScrCmd_AddDistortionWorldMapObject(ScriptContext *ctx);

BOOL ScrCmd_DeleteDistortionWorldMapObject(ScriptContext *ctx);

BOOL ScrCmd_ResetDistortionWorldPersistedCameraAngles(ScriptContext *ctx);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern u32 sFieldMapLastFreeMemory __asm__("dp_plat_scrcmd_sFieldMapLastFreeMemory");
#else
extern u32 sFieldMapLastFreeMemory;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern u32 sFieldLastFreeMemoryDummy __asm__("dp_plat_scrcmd_sFieldLastFreeMemoryDummy");
#else
extern u32 sFieldLastFreeMemoryDummy;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern u32 sFieldTaskLastFreeMemory __asm__("dp_plat_scrcmd_sFieldTaskLastFreeMemory");
#else
extern u32 sFieldTaskLastFreeMemory;
#endif

BOOL ScrCmd_CheckHeapMemory(ScriptContext *ctx);

BOOL ScrCmd_DoDWWarp(ScriptContext *ctx);

BOOL ScrCmd_StartDistortionWorldGiratinaShadowEvent(ScriptContext *ctx);

BOOL ScrCmd_FinishDistortionWorldGiratinaShadowEvent(ScriptContext *ctx);

BOOL ScrCmd_CheckNoWiFiPlazaCooldown(ScriptContext *ctx);

BOOL ScrCmd_SetPartyGiratinaForm(ScriptContext *ctx);

BOOL ScrCmd_CheckPartyHasFatefulEncounterRegigigas(ScriptContext *ctx);
