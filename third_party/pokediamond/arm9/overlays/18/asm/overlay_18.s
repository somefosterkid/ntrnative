	.include "asm/macros.inc"
	.include "global.inc"
	.rodata
	.global ov18_0224FFE4
ov18_0224FFE4: ; 0x0224FFE4
	.byte 0, 0

	.global ov18_0224FFE6
ov18_0224FFE6: ; 0x0224FFE6
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00

	.global ov18_0224FFF0
ov18_0224FFF0: ; 0x0224FFF0
	.byte 0, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0, 0x00, 0x00, 0x00

	.global ov18_02250000
ov18_02250000: ; 0x02250000
	.byte 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.global ov18_02250010
ov18_02250010: ; 0x02250010
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.global ov18_0225002C
ov18_0225002C: ; 0x0225002C
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0, 0, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.global ov18_02250048
ov18_02250048: ; 0x02250048
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.global ov18_02250064
ov18_02250064: ; 0x02250064
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.global ov18_02250080
ov18_02250080: ; 0x02250080
	.byte 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00

	.global ov18_022500A8
ov18_022500A8: ; 0x022500A8
	.byte 0x00, 0, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global sBubbleSizeRadii
sBubbleSizeRadii: ; 0x022500C0
	.byte 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00

	.global ov18_022500CC
ov18_022500CC: ; 0x022500CC
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00

	.global ov18_022500DC
ov18_022500DC: ; 0x022500DC
	.byte 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00

	.global ov18_022500F4
ov18_022500F4: ; 0x022500F4
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00
	.byte 0, 0x00, 0x00, 0x00

	.global sTrapEffectClientFuncs
sTrapEffectClientFuncs: ; 0x02250118
	.word 0x00000000, Traps_MoveTrapUpEffectClient, Traps_MoveTrapRightEffectClient, Traps_MoveTrapDownEffectClient
	.word Traps_MoveTrapLeftEffectClient, Traps_HurlTrapUpEffectClient, Traps_HurlTrapRightEffectClient, Traps_HurlTrapDownEffectClient
	.word Traps_HurlTrapLeftEffectClient, 0x00000000, 0x00000000, Traps_HoleTrapEffectClient
	.word Traps_PitTrapEffectClient, Traps_ReverseTrapEffectClient, Traps_ConfuseTrapEffectClient, 0x00000000
	.word 0x00000000, 0x00000000, ov18_0223FF88, ov18_0223FF88
	.word Traps_RockTrapEffectClient, Traps_RockTrapEffectClient, ov18_0224259C, ov18_0224259C
	.word ov18_022439EC, ov18_022439EC, ov18_022439EC, ov18_022439EC
	.word ov18_0223FFB4, ov18_0223FFB4, Traps_FireTrapEffectClient, Traps_FireTrapEffectClient
	.word 0x00000000, Traps_DummyClient, 0x00000000

	.global sTrapEffectServerFuncs
sTrapEffectServerFuncs: ; 0x022501A4
	.word 0x00000000, Traps_MoveTrapEffectServer, Traps_MoveTrapEffectServer, Traps_MoveTrapEffectServer
	.word Traps_MoveTrapEffectServer, Traps_MoveTrapEffectServer, Traps_MoveTrapEffectServer, Traps_MoveTrapEffectServer
	.word Traps_MoveTrapEffectServer, 0x00000000, 0x00000000, Traps_HoleTrapEffectServer
	.word Traps_PitTrapEffectServer, Traps_ReverseTrapEffectServer, Traps_ConfuseTrapEffectServer, 0x00000000
	.word 0x00000000, 0x00000000, Traps_SmokeTrapEffectServer, Traps_SmokeTrapEffectServer
	.word Traps_RockTrapEffectServer, Traps_RockTrapEffectServer, Traps_BubbleTrapEffectServer, Traps_BubbleTrapEffectServer
	.word Traps_AlertTrapEffectServer, Traps_AlertTrapEffectServer, Traps_AlertTrapEffectServer, Traps_AlertTrapEffectServer
	.word Traps_LeafTrapEffectServer, Traps_LeafTrapEffectServer, Traps_FireTrapEffectServer, Traps_FireTrapEffectServer
	.word 0x00000000, Traps_DummyServer, 0x00000000

	.global sTrapEffectServerSecondFuncs
sTrapEffectServerSecondFuncs: ; 0x02250230
	.word 0x00000000, Traps_MoveTrapUpEffectServer, Traps_MoveTrapRightEffectServer, Traps_MoveTrapDownEffectServer
	.word Traps_MoveTrapLeftEffectServer, Traps_HurlTrapUpEffectServer, Traps_HurlTrapRightEffectServer, Traps_HurlTrapDownEffectServer
	.word Traps_HurlTrapLeftEffectServer, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000

	.global sEndTrapEffectServerFuncs
sEndTrapEffectServerFuncs: ; 0x022502BC
	.word 0x00000000, Traps_EndMoveTrapEffectServer, Traps_EndMoveTrapEffectServer, Traps_EndMoveTrapEffectServer
	.word Traps_EndMoveTrapEffectServer, Traps_EndMoveTrapEffectServer, Traps_EndMoveTrapEffectServer, Traps_EndMoveTrapEffectServer
	.word Traps_EndMoveTrapEffectServer, 0x00000000, 0x00000000, Traps_EndHoleTrapEffectServer
	.word Traps_EndHoleTrapEffectServer, Traps_EndAlteredMovementTrapEffectServer, Traps_EndAlteredMovementTrapEffectServer, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000, 0x00000000
	.word 0x00000000, 0x00000000, 0x00000000

	.global sEndTrapEffectClientFuncs
sEndTrapEffectClientFuncs: ; 0x02250348
	.word 0x00000000, Traps_EndMoveTrapEffectClient, Traps_EndMoveTrapEffectClient, Traps_EndMoveTrapEffectClient
	.word Traps_EndMoveTrapEffectClient, Traps_EndMoveTrapEffectClient, Traps_EndMoveTrapEffectClient, Traps_EndMoveTrapEffectClient
	.word Traps_EndMoveTrapEffectClient, 0x00000000, 0x00000000, Traps_EndHoleTrapEffectClient
	.word Traps_EndHoleTrapEffectClient, Traps_EndAlterMovementTrapEffectClient, Traps_EndAlterMovementTrapEffectClient, 0x00000000
	.word 0x00000000, 0x00000000, Traps_EndSmokeTrapEffectClient, Traps_EndSmokeTrapEffectClient
	.word Traps_EndRockTrapEffectClient, Traps_EndRockTrapEffectClient, Traps_EndBubbleTrapEffectClient, Traps_EndBubbleTrapEffectClient
	.word Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient
	.word Traps_EndLeafTrapEffectClient, Traps_EndLeafTrapEffectClient, Traps_EndFireTrapEffectClient, Traps_EndFireTrapEffectClient
	.word 0x00000000, 0x00000000, 0x00000000

	.global sForceEndTrapEffectClientFuncs
sForceEndTrapEffectClientFuncs: ; 0x022503D4
	.word 0x00000000, Traps_ForceEndMoveTrapEffectClient, Traps_ForceEndMoveTrapEffectClient, Traps_ForceEndMoveTrapEffectClient
	.word Traps_ForceEndMoveTrapEffectClient, Traps_ForceEndMoveTrapEffectClient, Traps_ForceEndMoveTrapEffectClient, Traps_ForceEndMoveTrapEffectClient
	.word Traps_ForceEndMoveTrapEffectClient, 0x00000000, 0x00000000, Traps_ForceEndHoleTrapEffectClient
	.word Traps_ForceEndHoleTrapEffectClient, Traps_ForceEndAlterMovementTrapEffectClient, Traps_ForceEndAlterMovementTrapEffectClient, 0x00000000
	.word 0x00000000, 0x00000000, Traps_EndSmokeTrapEffectClient, Traps_EndSmokeTrapEffectClient
	.word Traps_EndRockTrapEffectClient, Traps_EndRockTrapEffectClient, Traps_EndBubbleTrapEffectClient, Traps_EndBubbleTrapEffectClient
	.word Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient, Traps_EndAlertTrapEffectClient
	.word Traps_EndLeafTrapEffectClient, Traps_EndLeafTrapEffectClient, Traps_EndFireTrapEffectClient, Traps_EndFireTrapEffectClient
	.word 0x00000000, 0x00000000, 0x00000000

	.global ov18_02250460
ov18_02250460: ; 0x02250460
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00
	.data
	.global ov18_02250860
ov18_02250860: ; 0x02250860
	.byte 0, 0, 0, 0

	.global ov18_02250864
ov18_02250864: ; 0x02250864
	.byte 0, 0, 0, 0

	.global ov18_02250868
ov18_02250868: ; 0x02250868
	.byte 0, 0, 0, 0

	.global ov18_0225086C
ov18_0225086C: ; 0x0225086C
	.byte 0, 0, 0, 0

	.global ov18_02250870
ov18_02250870: ; 0x02250870
	.byte 0, 0, 0, 0

	.global sPickaxeButtonRectangle
sPickaxeButtonRectangle: ; 0x02250874
	.byte 0, 0, 0, 0

	.global sHammerButtonRectangle
sHammerButtonRectangle: ; 0x02250878
	.byte 0, 0, 0, 0

	.global ov18_0225087C
ov18_0225087C: ; 0x0225087C
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_02250882
ov18_02250882: ; 0x02250882
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_02250888
ov18_02250888: ; 0x02250888
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_0225088E
ov18_0225088E: ; 0x0225088E
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_02250894
ov18_02250894: ; 0x02250894
	.byte 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225089A
ov18_0225089A: ; 0x0225089A
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_022508A0
ov18_022508A0: ; 0x022508A0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_022508A6
ov18_022508A6: ; 0x022508A6
	.byte 0, 0
	.byte 0, 0, 0, 0

	.global ov18_022508AC
ov18_022508AC: ; 0x022508AC
	.byte 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022508B4
ov18_022508B4: ; 0x022508B4
	.byte 0, 0, 0, 0
	.byte 0, 0, 0, 0

	.global ov18_022508BC
ov18_022508BC: ; 0x022508BC
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022508C5
ov18_022508C5: ; 0x022508C5
	.byte 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_022508CE
ov18_022508CE: ; 0x022508CE
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022508D7
ov18_022508D7: ; 0x022508D7
	.byte 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022508E0
ov18_022508E0: ; 0x022508E0
	.byte 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0

	.global ov18_022508E9
ov18_022508E9: ; 0x022508E9
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022508F2
ov18_022508F2: ; 0x022508F2
	.byte 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_022508FE
ov18_022508FE: ; 0x022508FE
	.byte 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0, 0
	.byte 0, 0x00

	.global ov18_0225090A
ov18_0225090A: ; 0x0225090A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250916
ov18_02250916: ; 0x02250916
	.byte 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250922
ov18_02250922: ; 0x02250922
	.byte 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_0225092E
ov18_0225092E: ; 0x0225092E
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225093A
ov18_0225093A: ; 0x0225093A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225094A
ov18_0225094A: ; 0x0225094A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225095A
ov18_0225095A: ; 0x0225095A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225096A
ov18_0225096A: ; 0x0225096A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225097A
ov18_0225097A: ; 0x0225097A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225098A
ov18_0225098A: ; 0x0225098A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_0225099A
ov18_0225099A: ; 0x0225099A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_022509AA
ov18_022509AA: ; 0x022509AA
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_022509BA
ov18_022509BA: ; 0x022509BA
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0

	.global ov18_022509CC
ov18_022509CC: ; 0x022509CC
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_022509DE
ov18_022509DE: ; 0x022509DE
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_022509F2
ov18_022509F2: ; 0x022509F2
	.byte 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250A06
ov18_02250A06: ; 0x02250A06
	.byte 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_02250A1A
ov18_02250A1A: ; 0x02250A1A
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0

	.global ov18_02250A2E
ov18_02250A2E: ; 0x02250A2E
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250A42
ov18_02250A42: ; 0x02250A42
	.byte 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250A56
ov18_02250A56: ; 0x02250A56
	.byte 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250A6F
ov18_02250A6F: ; 0x02250A6F
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250A88
ov18_02250A88: ; 0x02250A88
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov18_02250AA1
ov18_02250AA1: ; 0x02250AA1
	.byte 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0

	.global ov18_02250ABA
ov18_02250ABA: ; 0x02250ABA
	.byte 0x00, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0x00, 0, 0, 0, 0x00, 0x00

	.global ov18_02250AD4
ov18_02250AD4: ; 0x02250AD4
	.word ov18_0225086C, ov18_022511DC, ov18_022511E8, ov18_02250868
	.word ov18_02250864, ov18_022511E0, ov18_022511E4

	.global ov18_02250AF0
ov18_02250AF0: ; 0x02250AF0
	.byte 0x00, 0x00, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0x00
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00
	.byte 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0, 0, 0, 0x00, 0x00

	.global sMiningObjects
sMiningObjects: ; 0x02250B30
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global ov18_02250B3C
ov18_02250B3C: ; 0x02250B3C
	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0x00, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0x00, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508CE
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508D7
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508B4
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508AC
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508C5
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508BC
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250916
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225090A
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225098A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225093A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225098A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225093A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022509DE
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022509F2
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A06
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A1A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A2E
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A56
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A6F
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A88
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250AA1
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225095A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225096A
	.byte 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022509BA
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022509CC
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508D7
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508E0
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508E9
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250922
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225092E
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250870
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250A42
	.byte 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225097A
	.byte 0, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225099A
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022509AA
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225094A
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508F2
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508FE
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225087C
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250882
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508A0
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225089A
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_0225088E
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_022508A6
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250888
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word ov18_02250894
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00
	.word 0x00000000
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.byte 0, 0, 0, 0x00, 0, 0x00, 0, 0x00

	.global ov18_022511D4
ov18_022511D4: ; 0x022511D4
	.byte 0, 0, 0, 0

	.global ov18_022511D8
ov18_022511D8: ; 0x022511D8
	.byte 0x00, 0x00, 0, 0

	.global ov18_022511DC
ov18_022511DC: ; 0x022511DC
	.byte 0, 0, 0, 0

	.global ov18_022511E0
ov18_022511E0: ; 0x022511E0
	.byte 0, 0, 0, 0

	.global ov18_022511E4
ov18_022511E4: ; 0x022511E4
	.byte 0x00, 0, 0, 0

	.global ov18_022511E8
ov18_022511E8: ; 0x022511E8
	.byte 0, 0, 0, 0

	.global ov18_022511EC
ov18_022511EC: ; 0x022511EC
	.byte 0, 0, 0x00, 0x00

	.global ov18_022511F0
ov18_022511F0: ; 0x022511F0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0x00, 0
	.bss
	.global sMiningEnv
sMiningEnv: ; 0x02251380
	.space 0x4

	.global spheresEnv
spheresEnv: ; 0x02251384
	.space 0x4

	.global sUndergroundMan
sUndergroundMan: ; 0x02251388
	.space 0x18

	.global ov18_022513A0
ov18_022513A0: ; 0x022513A0
	.space 0x8
