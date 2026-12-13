	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.global sGroupRNGEntries
sGroupRNGEntries: ; 0x020F7650
	.byte 0x01, 0x02, 0x03, 0x04, 0x05, 0x00, 0x00, 0x00

	.global sBerryLookoutArrivalFlags
sBerryLookoutArrivalFlags: ; 0x020F7658
	.short 0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007
	.short 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F
	.short 0x0010, 0x0011

	.global sProgramTypes
sProgramTypes: ; 0x020F767C
	.word 1
	.byte 0x6D, 0x01, 0x0E
	.word UNK_020F76F4
	.word 2
	.byte 0x6E, 0x01, 0x19
	.word UNK_020F77E4
	.word 3
	.byte 0x6F, 0x01, 0x0A
	.word UNK_020F76AC
	.word 4
	.byte 0x70, 0x01, 0x12
	.word UNK_020F775C

	.global UNK_020F76AC
UNK_020F76AC: ; 0x020F76AC
	.word TVSegment_LoadMessage_BattleTowerMaster, TVSegment_IsEligible_BattleTowerMaster, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_PokemonSize, TVSegment_IsEligible_PokemonSize, TVSegment_LoadMessage_SlotGameMaster, 0x00000000
	.word 0x00000000, 0x00000000, sub_02061750, 0x00000000
	.word 0x00000000, 0x00000000, sub_02061B24, TVSegment_IsEligible_GTSMaster
	.word TVSegment_LoadMessage_GTSMaster, TVSegment_IsEligible_GTSMaster

	.global UNK_020F76F4
UNK_020F76F4: ; 0x020F76F4
	.word 0x00000000, 0x00000000, TVSegment_LoadMessage_BattleTowerCorner, sub_02061C48
	.word 0x00000000, 0x00000000, TVSegment_LoadMessage_YourPokemonCorner, TVSegment_IsEligible_YourPokemonCorner
	.word 0x00000000, 0x00000000, TVSegment_LoadMessage_ThePoketchWatch, 0x00000000
	.word TVSegment_LoadMessage_ContestHall, TVSegment_IsEligible_ContestHall, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_RightOnPhotoCorner, TVSegment_IsEligible_RightOnPhotoCorner, TVSegment_LoadMessage_StreetCornerPersonalityCheckup, 0x00000000
	.word TVSegment_LoadMessage_ThreeCheersForPoffinCorner, 0x00000000, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_AmitySquareWatch, 0x00000000

	.global UNK_020F775C
UNK_020F775C: ; 0x020F775C
	.word TVSegment_LoadMessage_DiscoveringGroups, TVSegment_IsEligible_DiscoveringGroups, TVSegment_LoadMessage_OnTheSpotWeather, FieldSystem_AlwaysTrue
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_SwarmNewsFlash, TVSegment_IsEligible_SwarmNewsFlash, 0x00000000, 0x00000000
	.word sub_020622C4, sub_02062348, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_BerryLookout, TVSegment_IsEligible_BerryLookout, 0x00000000, 0x00000000
	.word sub_02062474, sub_02062508, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_PokemonPhotoRating, TVSegment_IsEligible_PokemonPhotoRating

	.global UNK_020F77E4
UNK_020F77E4: ; 0x020F77E4
	.word TVSegment_LoadMessage_CatchThatPokemonShow_Success, TVSegment_IsEligible_CatchThatPokemonShow_Success, TVSegment_LoadMessage_CatchThatPokemonShow_Failure, 0x00000000
	.word TVSegment_LoadMessage_WhatsFishing, TVSegment_IsEligible_WhatsFishing, TVSegment_LoadMessage_LoveThatGroupCorner_SwitchGroup, 0x00000000
	.word 0x00000000, 0x00000000, sub_0206139C, 0x00000000
	.word 0x00000000, 0x00000000, TVSegment_LoadMessage_HappyHappyEggClub, TVSegment_IsEligible_HappyHappyEggClub
	.word 0x00000000, 0x00000000, TVSegment_LoadMessage_RateThatNameChange, TVSegment_IsEligible_RateThatNameChange
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word sub_02061534, TVSegment_IsEligible_HasExplorerKit, 0x00000000, 0x00000000
	.word TVSegment_LoadMessage_SafariGameSpecialNewsBulletin, TVSegment_IsEligible_SafariGameSpecialNewsBulletin, 0x00000000, 0x00000000
	.word sub_02061648, TVSegment_IsEligible_PokemonStorageSpecialNewsBulletin, TVSegment_LoadMessage_PlantingAndWateringShow, 0x00000000
	.word TVSegment_LoadMessage_PlantingAndWateringShow_NoBerries, 0x00000000, TVSegment_LoadMessage_LoveThatGroupCorner_NewGroup, 0x00000000
	.word TVSegment_LoadMessage_SealClubShow, TVSegment_IsEligible_SealClubShow, TVSegment_LoadMessage_CaptureTheFlagDigest_TakeFlag, TVSegment_IsEligible_HasExplorerKit
	.word TVSegment_LoadMessage_CaptureTheFlagDigest_LoseFlag, TVSegment_IsEligible_HasExplorerKit, 0x00000000, 0x00000000

	.global UNK_020F78A4
UNK_020F78A4: ; 0x020F78A4
	.byte 0x00, 0

	.global UNK_020F78A6
UNK_020F78A6: ; 0x020F78A6
	.byte 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0x00, 0, 0x00, 0, 0, 0x00

	.global sBerryLookoutPatchInfo
sBerryLookoutPatchInfo: ; 0x020F79EE
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0x00, 0, 0, 0x00, 0x00

	.section .data

	.global sOnTheSpotWeatherLocations
sOnTheSpotWeatherLocations: ; 0x02105FBC
	.byte 0x73, 0x01, 0x75, 0x01, 0x7F, 0x01, 0x54, 0x01, 0xA5, 0x00, 0x00, 0x00

