	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020F6B70
	.global UNK_020F6B70
UNK_020F6B70: ; 0x020F6B70
	.word MovementAction_WalkEverSoSlightlyFastNorth_Step0, sub_0205BD84, MovementAction_End

	.global UNK_020F6B7C
	.global UNK_020F6B7C
UNK_020F6B7C: ; 0x020F6B7C
	.word MovementAction_JumpNearSlowWest_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6B88
	.global UNK_020F6B88
UNK_020F6B88: ; 0x020F6B88
	.word MovementAction_WalkSlightlyFastEast_Step0, MovementAction_WalkSlightlyFast_Step1, MovementAction_End

	.global UNK_020F6B94
	.global UNK_020F6B94
UNK_020F6B94: ; 0x020F6B94
	.word MovementAction_WalkEverSoSlightlyFastEast_Step0, sub_0205BD84, MovementAction_End

	.global UNK_020F6BA0
	.global UNK_020F6BA0
UNK_020F6BA0: ; 0x020F6BA0
	.word MovementAction_PokecenterNurseBow_Step0, MovementAction_PokecenterNurseBow_Step1, MovementAction_End

	.global UNK_020F6BAC
	.global UNK_020F6BAC
UNK_020F6BAC: ; 0x020F6BAC
	.word MovementAction_WalkSlightlyFasterWest_Step0, MovementAction_WalkSlightlyFaster_Step1, MovementAction_End

	.global UNK_020F6BB8
	.global UNK_020F6BB8
UNK_020F6BB8: ; 0x020F6BB8
	.word MovementAction_WalkSlightlyFasterEast_Step0, MovementAction_WalkSlightlyFaster_Step1, MovementAction_End

	.global UNK_020F6BC4
	.global UNK_020F6BC4
UNK_020F6BC4: ; 0x020F6BC4
	.word MovementAction_WalkSlightlyFasterSouth_Step0, MovementAction_WalkSlightlyFaster_Step1, MovementAction_End

	.global UNK_020F6BD0
	.global UNK_020F6BD0
UNK_020F6BD0: ; 0x020F6BD0
	.word MovementAction_WalkSlightlyFasterNorth_Step0, MovementAction_WalkSlightlyFaster_Step1, MovementAction_End

	.global UNK_020F6BDC
	.global UNK_020F6BDC
UNK_020F6BDC: ; 0x020F6BDC
	.word MovementAction_WalkFastNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6BE8
	.global UNK_020F6BE8
UNK_020F6BE8: ; 0x020F6BE8
	.word MovementAction_WalkSlightlyFastWest_Step0, MovementAction_WalkSlightlyFast_Step1, MovementAction_End

	.global UNK_020F6BF4
	.global UNK_020F6BF4
UNK_020F6BF4: ; 0x020F6BF4
	.word MovementAction_WalkSlightlyFastSouth_Step0, MovementAction_WalkSlightlyFast_Step1, MovementAction_End

	.global UNK_020F6C00
	.global UNK_020F6C00
UNK_020F6C00: ; 0x020F6C00
	.word MovementAction_WalkSlightlyFastNorth_Step0, MovementAction_WalkSlightlyFast_Step1, MovementAction_End

	.global UNK_020F6C0C
	.global UNK_020F6C0C
UNK_020F6C0C: ; 0x020F6C0C
	.word sub_0205BBE8, MovementAction_Emote_Step1, MovementAction_End

	.global UNK_020F6C18
	.global UNK_020F6C18
UNK_020F6C18: ; 0x020F6C18
	.word sub_0205BBDC, MovementAction_Emote_Step1, MovementAction_End

	.global UNK_020F6C24
	.global UNK_020F6C24
UNK_020F6C24: ; 0x020F6C24
	.word MovementAction_JumpOnSpotFastNorth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6C30
	.global UNK_020F6C30
UNK_020F6C30: ; 0x020F6C30
	.word MovementAction_JumpOnSpotSlowWest_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6C3C
	.global UNK_020F6C3C
UNK_020F6C3C: ; 0x020F6C3C
	.word MovementAction_RevealTrainer_Step0, MovementAction_RevealTrainer_Step1, MovementAction_End

	.global sStepSizes_WalkSlightlyFaster
sStepSizes_WalkSlightlyFaster: ; 0x020F6C48
	.word 0x00005000, 0x00006000, 0x00005000

	.global sMovementAnimationFuncs
sMovementAnimationFuncs: ; 0x020F6C54
	.word MovementAnimation_Init, MovementAnimation_CheckSet, MovementAnimation_Set, MovementAnimation_CheckFinished
	.word MovementAnimation_Increment, MovementAnimation_End

	.global sStepSizes_WalkSlightlyFast
sStepSizes_WalkSlightlyFast: ; 0x020F6C6C
	.word 0x00002000, 0x00003000, 0x00003000, 0x00002000
	.word 0x00003000, 0x00003000

	.global sStepSizes_WalkEverSoSlightlyFast
sStepSizes_WalkEverSoSlightlyFast: ; 0x020F6C84
	.word 0x00002500, 0x00002480, 0x00002480, 0x00002480
	.word 0x00002480, 0x00002480, 0x00002480

	.global sJumpHeights_High
sJumpHeights_High: ; 0x020F6CA0
	.word 0, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0, 0x00000000, 0x00000000

	.global sJumpHeights_Low
sJumpHeights_Low: ; 0x020F6CE0
	.word 0x00000000, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0x00000000, 0x00000000, 0x00000000

	.global sJumpHeights_Normal
sJumpHeights_Normal: ; 0x020F6D20
	.word 0, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0, 0, 0
	.word 0, 0, 0x00000000, 0x00000000

	.global UNK_020F6D60
	.global UNK_020F6D60
UNK_020F6D60: ; 0x020F6D60
	.word MovementAction_RunNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6D6C
	.global UNK_020F6D6C
UNK_020F6D6C: ; 0x020F6D6C
	.word MovementAction_WarpOut_Step0, MovementAction_WarpOut_Step1, MovementAction_End

	.global UNK_020F6D78
	.global UNK_020F6D78
UNK_020F6D78: ; 0x020F6D78
	.word sub_0205BA94, MovementAction_WarpIn_Step1, MovementAction_End

	.global UNK_020F6D84
	.global UNK_020F6D84
UNK_020F6D84: ; 0x020F6D84
	.word MovementAction_RunSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6D90
	.global UNK_020F6D90
UNK_020F6D90: ; 0x020F6D90
	.word MovementAction_Delay32_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6D9C
	.global UNK_020F6D9C
UNK_020F6D9C: ; 0x020F6D9C
	.word MovementAction_Delay16_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DA8
	.global UNK_020F6DA8
UNK_020F6DA8: ; 0x020F6DA8
	.word MovementAction_Delay15_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DB4
	.global UNK_020F6DB4
UNK_020F6DB4: ; 0x020F6DB4
	.word MovementAction_Delay8_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DC0
	.global UNK_020F6DC0
UNK_020F6DC0: ; 0x020F6DC0
	.word MovementAction_Delay4_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DCC
	.global UNK_020F6DCC
UNK_020F6DCC: ; 0x020F6DCC
	.word MovementAction_Delay2_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DD8
	.global UNK_020F6DD8
UNK_020F6DD8: ; 0x020F6DD8
	.word MovementAction_Delay1_Step0, MovementAction_Delay_Step1, MovementAction_End

	.global UNK_020F6DE4
	.global UNK_020F6DE4
UNK_020F6DE4: ; 0x020F6DE4
	.word sub_0205B978, sub_0205B61C, MovementAction_End

	.global UNK_020F6DF0
	.global UNK_020F6DF0
UNK_020F6DF0: ; 0x020F6DF0
	.word sub_0205B954, sub_0205B61C, MovementAction_End

	.global UNK_020F6DFC
	.global UNK_020F6DFC
UNK_020F6DFC: ; 0x020F6DFC
	.word MovementAction_JumpNearSlowEast_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E08
	.global UNK_020F6E08
UNK_020F6E08: ; 0x020F6E08
	.word MovementAction_WalkNormalEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6E14
	.global UNK_020F6E14
UNK_020F6E14: ; 0x020F6E14
	.word MovementAction_JumpFarEast_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E20
	.global UNK_020F6E20
UNK_020F6E20: ; 0x020F6E20
	.word MovementAction_JumpFarWest_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E2C
	.global UNK_020F6E2C
UNK_020F6E2C: ; 0x020F6E2C
	.word MovementAction_JumpFarSouth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E38
	.global UNK_020F6E38
UNK_020F6E38: ; 0x020F6E38
	.word MovementAction_JumpFarNorth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E44
	.global UNK_020F6E44
UNK_020F6E44: ; 0x020F6E44
	.word MovementAction_JumpNearFastEast_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E50
	.global UNK_020F6E50
UNK_020F6E50: ; 0x020F6E50
	.word MovementAction_JumpNearFastWest_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E5C
	.global UNK_020F6E5C
UNK_020F6E5C: ; 0x020F6E5C
	.word MovementAction_JumpNearFastSouth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E68
	.global UNK_020F6E68
UNK_020F6E68: ; 0x020F6E68
	.word MovementAction_PlayerGive_Step0, sub_0205BED8, MovementAction_End

	.global UNK_020F6E74
	.global UNK_020F6E74
UNK_020F6E74: ; 0x020F6E74
	.word MovementAction_JumpOnSpotFastEast_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E80
	.global UNK_020F6E80
UNK_020F6E80: ; 0x020F6E80
	.word MovementAction_JumpOnSpotFastWest_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E8C
	.global UNK_020F6E8C
UNK_020F6E8C: ; 0x020F6E8C
	.word MovementAction_JumpOnSpotFastSouth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6E98
	.global UNK_020F6E98
UNK_020F6E98: ; 0x020F6E98
	.word MovementAction_WalkOnSpotFastWest_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6EA4
	.global UNK_020F6EA4
UNK_020F6EA4: ; 0x020F6EA4
	.word MovementAction_JumpOnSpotSlowEast_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6EB0
	.global UNK_020F6EB0
UNK_020F6EB0: ; 0x020F6EB0
	.word MovementAction_WalkOnSpotFasterNorth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6EBC
	.global UNK_020F6EBC
UNK_020F6EBC: ; 0x020F6EBC
	.word MovementAction_JumpOnSpotSlowSouth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6EC8
	.global UNK_020F6EC8
UNK_020F6EC8: ; 0x020F6EC8
	.word MovementAction_RunWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6ED4
	.global UNK_020F6ED4
UNK_020F6ED4: ; 0x020F6ED4
	.word MovementAction_WalkOnSpotFasterSouth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6EE0
	.global UNK_020F6EE0
UNK_020F6EE0: ; 0x020F6EE0
	.word MovementAction_WalkOnSpotFasterWest_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6EEC
	.global UNK_020F6EEC
UNK_020F6EEC: ; 0x020F6EEC
	.word MovementAction_WalkOnSpotFasterEast_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6EF8
	.global UNK_020F6EF8
UNK_020F6EF8: ; 0x020F6EF8
	.word MovementAction_JumpOnSpotSlowNorth_Step0, sub_0205B61C, MovementAction_End

	.global UNK_020F6F04
	.global UNK_020F6F04
UNK_020F6F04: ; 0x020F6F04
	.word MovementAction_WalkOnSpotFastEast_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F10
	.global UNK_020F6F10
UNK_020F6F10: ; 0x020F6F10
	.word MovementAction_RunEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6F1C
	.global UNK_020F6F1C
UNK_020F6F1C: ; 0x020F6F1C
	.word MovementAction_WalkOnSpotFastSouth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F28
	.global UNK_020F6F28
UNK_020F6F28: ; 0x020F6F28
	.word MovementAction_WalkOnSpotFastNorth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F34
	.global UNK_020F6F34
UNK_020F6F34: ; 0x020F6F34
	.word MovementAction_WalkOnSpotNormalEast_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F40
	.global UNK_020F6F40
UNK_020F6F40: ; 0x020F6F40
	.word MovementAction_WalkOnSpotNormalWest_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F4C
	.global UNK_020F6F4C
UNK_020F6F4C: ; 0x020F6F4C
	.word MovementAction_WalkOnSpotNormalSouth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F58
	.global UNK_020F6F58
UNK_020F6F58: ; 0x020F6F58
	.word MovementAction_WalkOnSpotNormalNorth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F64
	.global UNK_020F6F64
UNK_020F6F64: ; 0x020F6F64
	.word MovementAction_WalkOnSpotSlowEast_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F70
	.global UNK_020F6F70
UNK_020F6F70: ; 0x020F6F70
	.word MovementAction_WalkOnSpotSlowWest_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F7C
	.global UNK_020F6F7C
UNK_020F6F7C: ; 0x020F6F7C
	.word MovementAction_WalkOnSpotSlowSouth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F88
	.global UNK_020F6F88
UNK_020F6F88: ; 0x020F6F88
	.word MovementAction_WalkOnSpotSlowNorth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6F94
	.global UNK_020F6F94
UNK_020F6F94: ; 0x020F6F94
	.word MovementAction_WalkOnSpotSlowerEast_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6FA0
	.global UNK_020F6FA0
UNK_020F6FA0: ; 0x020F6FA0
	.word MovementAction_WalkOnSpotSlowerWest_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6FAC
	.global UNK_020F6FAC
UNK_020F6FAC: ; 0x020F6FAC
	.word MovementAction_WalkOnSpotSlowerSouth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6FB8
	.global UNK_020F6FB8
UNK_020F6FB8: ; 0x020F6FB8
	.word MovementAction_WalkOnSpotSlowerNorth_Step0, MovementAction_WalkOnSpot_Step1, MovementAction_End

	.global UNK_020F6FC4
	.global UNK_020F6FC4
UNK_020F6FC4: ; 0x020F6FC4
	.word MovementAction_WalkFastestEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6FD0
	.global UNK_020F6FD0
UNK_020F6FD0: ; 0x020F6FD0
	.word MovementAction_WalkFastestWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6FDC
	.global UNK_020F6FDC
UNK_020F6FDC: ; 0x020F6FDC
	.word MovementAction_WalkFastestSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6FE8
	.global UNK_020F6FE8
UNK_020F6FE8: ; 0x020F6FE8
	.word MovementAction_WalkFastestNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F6FF4
	.global UNK_020F6FF4
UNK_020F6FF4: ; 0x020F6FF4
	.word MovementAction_WalkFasterEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7000
	.global UNK_020F7000
UNK_020F7000: ; 0x020F7000
	.word MovementAction_WalkFasterWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F700C
	.global UNK_020F700C
UNK_020F700C: ; 0x020F700C
	.word MovementAction_WalkFasterSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7018
	.global UNK_020F7018
UNK_020F7018: ; 0x020F7018
	.word MovementAction_WalkFasterNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7024
	.global UNK_020F7024
UNK_020F7024: ; 0x020F7024
	.word MovementAction_WalkFastEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7030
	.global UNK_020F7030
UNK_020F7030: ; 0x020F7030
	.word MovementAction_WalkFastWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F703C
	.global UNK_020F703C
UNK_020F703C: ; 0x020F703C
	.word MovementAction_WalkFastSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7048
	.global UNK_020F7048
UNK_020F7048: ; 0x020F7048
	.word MovementAction_PlayerReceive_Step0, sub_0205BED8, MovementAction_End

	.global UNK_020F7054
	.global UNK_020F7054
UNK_020F7054: ; 0x020F7054
	.word MovementAction_WalkNormalWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7060
	.global UNK_020F7060
UNK_020F7060: ; 0x020F7060
	.word MovementAction_WalkNormalSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F706C
	.global UNK_020F706C
UNK_020F706C: ; 0x020F706C
	.word MovementAction_WalkNormalNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7078
	.global UNK_020F7078
UNK_020F7078: ; 0x020F7078
	.word MovementAction_WalkSlowEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7084
	.global UNK_020F7084
UNK_020F7084: ; 0x020F7084
	.word MovementAction_WalkSlowWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F7090
	.global UNK_020F7090
UNK_020F7090: ; 0x020F7090
	.word MovementAction_WalkSlowSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F709C
	.global UNK_020F709C
UNK_020F709C: ; 0x020F709C
	.word MovementAction_WalkSlowNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F70A8
	.global UNK_020F70A8
UNK_020F70A8: ; 0x020F70A8
	.word MovementAction_WalkSlowerEast_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F70B4
	.global UNK_020F70B4
UNK_020F70B4: ; 0x020F70B4
	.word MovementAction_WalkSlowerWest_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F70C0
	.global UNK_020F70C0
UNK_020F70C0: ; 0x020F70C0
	.word MovementAction_WalkSlowerSouth_Step0, MovementAction_Walk_Step1, MovementAction_End

	.global UNK_020F70CC
	.global UNK_020F70CC
UNK_020F70CC: ; 0x020F70CC
	.word MovementAction_WalkSlowerNorth_Step0, MovementAction_Walk_Step1, MovementAction_End

