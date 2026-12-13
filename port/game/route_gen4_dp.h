// port/game/route_gen4_dp.h: Diamond's and Pearl's names for Platinum's functions, for the files of port/game that are compiled for
// both from one text (route_gen4.c's first half, save_gen4.c). Included before the decomp's headers, so that their prototypes
// take the name too; the pairs are those of the decomp's own names headers (build/pokediamond/plat/names), the arguments the same
// (an object at a tile has one argument less: the D/P function does not read the fourth). The structs need nothing: the D/P C has
// Platinum's field names at D/P's places (layer/*.h). tools/dp_sweep_tests.py checks the list's form.
#ifndef BWPORT_ROUTE_GEN4_DP_H
#define BWPORT_ROUTE_GEN4_DP_H

#define Bag_CanRemoveItem                        Bag_HasItem
#define Bag_RegisterItem                         Bag_SetRegisteredItem
#define Bag_TryAddItem                           Bag_AddItem
#define BattleSystem_TypeMatchupMultiplier       ov11_02246B9C
#define Encounter_NewVsWild                      sub_020469B8
#define FieldBattleDTO_New                       BattleSetup_New
#define FieldSystem_CheckFlag                    FieldSystem_FlagCheck
#define FieldSystem_ClearFlag                    FlagClear
#define FieldSystem_GetVarPointer                GetVarPointer
#define FieldSystem_IsRunningTask                sub_0204646C
#define FieldSystem_Save                         Field_SaveGame
#define FieldSystem_SetFlag                      FieldSystem_FlagSet
#define FieldTask_StartMapChangeFull             CallTask_ScriptWarp
#define MainMapMatrixData_GetMapHeaderIDAtCoords MapMatrix_MapData_GetData
#define MapHeaderData_GetNumBgEvents             sub_02034AF8
#define MapHeaderData_GetNumObjectEvents         sub_02034B64
#define MapMatrix_GetMapHeaderIDAtCoords         MapMatrix_GetMapHeader
#define MapObject_CheckStatus                    MapObject_GetFlagsBitsMask
#define MapObject_GetCurrTileBehavior            sub_02058720
#define MapObject_GetDataAt                      MapObject_GetParam
#define MapObject_GetFacingDir                   MapObject_GetFacingDirection
#define MapObject_GetGraphicsID                  MapObject_GetSpriteID
#define MapObject_GetLocalID                     MapObject_GetID
#define MapObject_GetMovementType                MapObject_GetMovement
#define MapObject_GetPos                         MapObject_GetPositionVector
#define MapObject_GetScript                      MapObject_GetScriptID
#define MapObject_GetTrainerType                 MapObject_GetType
#define MapObject_GetX                           MapObject_GetXCoord
#define MapObject_GetXPrev                       MapObject_GetPreviousXCoord
#define MapObject_GetY                           MapObject_GetYCoord
#define MapObject_GetZ                           MapObject_GetZCoord
#define MapObject_GetZPrev                       MapObject_GetPreviousZCoord
#define MapObjectMan_FindObjectWithStatus        MapObjectManager_GetNextObjectWithFlagFromIndex
#define MapObjMan_GetLocalMapObjByMovementType   MapObjectManager_GetFirstActiveObjectWithMovement
#define MapObjMan_LocalMapObjByIndex             MapObjectManager_GetFirstActiveObjectByID
#define MoveTable_LoadParam                      GetWazaAttr
#define Party_AddPokemon                         Party_AddMon
#define Party_AddPokemonBySlotIndex              ReplacePartySlotWithMon
#define Party_GetCurrentCount                    Party_GetCount
#define Party_GetPokemonBySlotIndex              Party_GetMonByIndex
#define Party_HealAllMembers                     HealParty
#define Party_SwapSlots                          SwapSlotsInParty
#define PCBoxes_TryStoreBoxMon                   PCStorage_PlaceMonInFirstEmptySlotInAnyBox
#define PlayerAvatar_GetCyclingGear              PlayerAvatar_GetPlayerSaveDataUnk0
#define PlayerAvatar_GetFacingDir                PlayerAvatar_GetFacingDirection
#define PlayerAvatar_GetPlayerMoveState          PlayerAvatar_GetUnk14
#define PlayerAvatar_GetPlayerState              PlayerAvatar_GetState
#define PlayerAvatar_GetPos                      PlayerAvatar_GetPositionVector
#define PlayerAvatar_GetXPos                     PlayerAvatar_GetXCoord
#define PlayerAvatar_GetZPos                     PlayerAvatar_GetZCoord
#define PlayerAvatar_IsOnCyclingRoad             PlayerAvatar_CheckBikeStateLocked
#define Pokemon_CalcLevelAndStats                CalcMonLevelAndStats
#define Pokemon_GetLevel                         CalcMonLevel
#define Pokemon_GetSpeciesBaseExpAt              GetMonExpBySpeciesAndLevel
#define Pokemon_GetValue                         GetMonData
#define Pokemon_Init                             ZeroMonData
#define Pokemon_InitWith                         CreateMon
#define Pokemon_New                              AllocMonZeroed
#define Pokemon_SetCatchData                     sub_0206A014
#define Pokemon_SetMoveSlot                      MonSetMoveInSlot
#define Pokemon_SetValue                         SetMonData
#define PlayerData_SetRunningShoes               PlayerSaveData_SetRunningShoesFlag
#define FieldSystem_EnablePoketch                Field_GivePoketch
#define Poketch_IsEnabled                        Save_Poketch_IsGiven
#define Poketch_RegisterApp                      Save_Poketch_UnlockApp
#define SaveData_GetBag                          Save_Bag_Get
#define SaveData_GetFieldOverworldState          Save_LocalFieldData_Get
#define SaveData_GetParty                        SaveArray_Party_Get
#define SaveData_GetPCBoxes                      SaveArray_PCStorage_Get
#define SaveData_GetPoketch                      Save_Poketch_Get
#define SaveData_GetTrainerInfo                  Save_PlayerData_GetProfile
#define SaveData_GetVarsFlags                    Save_VarsFlags_Get
#define SaveData_OverwriteCheck                  Save_FileDoesNotBelongToPlayer
#define Script_GetHiddenItemFlag                 sub_02039694
#define Script_IsTrainerDefeated                 TrainerFieldSystem_FlagCheck
#define sub_0206326C                             MapObjectManager_GetFirstObjectWithXAndZ
#define SystemFlag_CheckInPalPark                Save_VarsFlags_CheckPalParkSysFlag
#define SystemFlag_CheckSafariGameActive         Save_VarsFlags_CheckSafariSysFlag
#define TerrainCollisionManager_GetHeight        sub_0204A708
#define TileBehavior_IsJumpEast                  sub_0205486C
#define TileBehavior_IsJumpNorth                 sub_02054848
#define TileBehavior_IsJumpSouth                 sub_02054854
#define TileBehavior_IsJumpWest                  sub_02054860
#define TileBehavior_IsMud                       sub_02054974
#define TileBehavior_IsMudWithGrass              sub_02054990
#define TileBehavior_IsTable                     sub_020547A4
#define TileBehavior_IsTallGrass                 sub_0205478C
#define TileBehavior_IsVeryTallGrass             sub_02054798
#define TileBehavior_IsWarpEntranceEast          sub_020547BC
#define TileBehavior_IsWarpEntranceNorth         sub_020547D4
#define TileBehavior_IsWarpEntranceSouth         sub_020547E0
#define TileBehavior_IsWarpEntranceWest          sub_020547C8
#define TileBehavior_IsWaterfall                 MetatileBehavior_IsWaterfall
#define TrainerInfo_Money                        PlayerProfile_GetMoney
#define TrainerInfo_SetBadge                     PlayerProfile_SetBadgeFlag
#define TrainerInfo_SetMoney                     PlayerProfile_SetMoney
#define VarsFlags_CheckFlag                      Save_VarsFlags_CheckFlagInArray
#define VarsFlags_ClearFlag                      Save_VarsFlags_ClearFlagInArray
#define VarsFlags_GetVarAddress                  Save_VarsFlags_GetVarAddr
#define VarsFlags_SetFlag                        Save_VarsFlags_SetFlagInArray

// values that differ from Platinum's are set in route_gen4.c, after the headers
#endif
