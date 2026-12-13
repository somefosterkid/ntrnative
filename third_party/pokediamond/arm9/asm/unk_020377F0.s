	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.balign 4
	.global UNK_020F2BC4
UNK_020F2BC4: ; 0x020F2BC4
	.byte 0x04, 0xFF

	.balign 4
	.global UNK_020F2BC8
UNK_020F2BC8: ; 0x020F2BC8
	.byte 0x00, 0xFF

	.balign 4
	.global UNK_020F2BCC
UNK_020F2BCC: ; 0x020F2BCC
	.byte 0x03, 0x05, 0x08

	.balign 4
	.global UNK_020F2BD0
UNK_020F2BD0: ; 0x020F2BD0
	.byte 0x00, 0x01, 0x02, 0x04, 0x03, 0x05, 0x06, 0x07, 0x08

	.balign 4
	.global UNK_020F2BDC
UNK_020F2BDC: ; 0x020F2BDC
	.byte 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0xFF

	.balign 4
	.global UNK_020F2BE8
UNK_020F2BE8: ; 0x020F2BE8
	.byte 0x00, 0x05, 0x01, 0x01, 0x04, 0x04, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03

	.balign 4
	.global UNK_020F2BF4
UNK_020F2BF4: ; 0x020F2BF4
	.word PCHallOfFameManager_Init, PCHallOfFameManager_Main, PCHallOfFameManager_Exit, SDK_OVERLAY_OVERLAY_70_ID

	.balign 4
	.global UNK_020F2C04
UNK_020F2C04: ; 0x020F2C04
	.word EndCreditsApp_Init, EndCreditsApp_Main, EndCreditsApp_Exit, SDK_OVERLAY_OVERLAY_84_ID

	.balign 4
	.global UNK_020F2C14
UNK_020F2C14: ; 0x020F2C14
	.word ov85_021D74E0, ov85_021D75A0, ov85_021D7644, SDK_OVERLAY_OVERLAY_85_ID

	.balign 4
	.global UNK_020F2C24
UNK_020F2C24: ; 0x020F2C24
	.word SignatureApp_Init, SignatureApp_Main, SignatureApp_Exit, SDK_OVERLAY_OVERLAY_58_ID

	.balign 4
	.global UNK_020F2C34
UNK_020F2C34: ; 0x020F2C34
	.word ChooseStarter_Init, ChooseStarter_Main, ChooseStarter_Exit, SDK_OVERLAY_OVERLAY_64_ID

	.balign 4
	.global UNK_020F2C44
UNK_020F2C44: ; 0x020F2C44
	.word PokedexMain_Init, PokedexMain_Main, PokedexMain_Exit, SDK_OVERLAY_OVERLAY_16_ID

	.balign 4
	.global UNK_020F2C54
UNK_020F2C54: ; 0x020F2C54
	.word TrainerCaseApp_Init, TrainerCaseApp_Main, TrainerCaseApp_Exit, SDK_OVERLAY_OVERLAY_57_ID

	.balign 4
	.global UNK_020F2C64
UNK_020F2C64: ; 0x020F2C64
	.word GTSApplication_Init, GTSApplication_Main, GTSApplication_Exit, SDK_OVERLAY_OVERLAY_80_ID

	.balign 4
	.global UNK_020F2C74
UNK_020F2C74: ; 0x020F2C74
	.word WifiBattleTower_AppInit, WifiBattleTower_AppMain, WifiBattleTower_AppExit, SDK_OVERLAY_OVERLAY_82_ID

	.balign 4
	.global UNK_020F2C84
UNK_020F2C84: ; 0x020F2C84
	.word MoveReminder_Init, MoveReminder_Main, MoveReminder_Exit, SDK_OVERLAY_OVERLAY_76_ID

	.balign 4
	.global UNK_020F2C94
UNK_020F2C94: ; 0x020F2C94
	.word ov53_021D74E0, ov53_021D7654, ov53_021D7764, SDK_OVERLAY_OVERLAY_53_ID

	.balign 4
	.global UNK_020F2CA4
UNK_020F2CA4: ; 0x020F2CA4
	.word TradeSequence_Init, TradeSequence_Main, TradeSequence_Exit, SDK_OVERLAY_OVERLAY_81_ID

	.balign 4
	.global UNK_020F2CB4
UNK_020F2CB4: ; 0x020F2CB4
	.word BattleTowerRecordsApp_Init, BattleTowerRecordsApp_Main, BattleTowerRecordsApp_Free, SDK_OVERLAY_OVERLAY_74_ID

	.balign 4
	.global UNK_020F2CC4
UNK_020F2CC4: ; 0x020F2CC4
	.word OptionsMenu_Init, OptionsMenu_Main, OptionsMenu_Exit, SDK_OVERLAY_OVERLAY_60_ID

	.balign 4
	.global UNK_020F2CD4
UNK_020F2CD4: ; 0x020F2CD4
	.word TownMap_Init, TownMap_Main, TownMap_Exit, SDK_OVERLAY_OVERLAY_66_ID

	.balign 4
	.global UNK_020F2CE4
UNK_020F2CE4: ; 0x020F2CE4
	.word EasyChat_Init, EasyChat_Main, EasyChat_Exit, SDK_OVERLAY_OVERLAY_15_ID

	.balign 4
	.global UNK_020F2CF4
UNK_020F2CF4: ; 0x020F2CF4
	.word StoragePC_Overlay_Init, StoragePC_Overlay_Run, StoragePC_Overlay_Teardown, SDK_OVERLAY_OVERLAY_14_ID

	.balign 4
	.global UNK_020F2D04
UNK_020F2D04: ; 0x020F2D04
	.word ov54_021D74E0, ov54_021D764C, ov54_021D7740, SDK_OVERLAY_OVERLAY_54_ID

	.balign 4
	.global UNK_020F2D14
UNK_020F2D14: ; 0x020F2D14
	.word WiFiEarth_Init, WiFiEarth_Main, WiFiEarth_Exit, SDK_OVERLAY_OVERLAY_77_ID

	.balign 4
	.global UNK_020F2D24
UNK_020F2D24: ; 0x020F2D24
	.word JournalController_Init, JournalController_Main, JournalController_Exit, SDK_OVERLAY_OVERLAY_67_ID

	.balign 4
	.global UNK_020F2D34
UNK_020F2D34: ; 0x020F2D34
	.word ov55_021D7614, ov55_021D76BC, ov55_021D77AC, SDK_OVERLAY_OVERLAY_55_ID

	.balign 4
	.global UNK_020F2D44
UNK_020F2D44: ; 0x020F2D44
	.word BerryTag_Init, BerryTag_Main, BerryTag_Exit, SDK_OVERLAY_OVERLAY_68_ID

	.balign 4
	.global UNK_020F2D54
UNK_020F2D54: ; 0x020F2D54
	.word ov55_021D756C, ov55_021D76BC, ov55_021D77AC, SDK_OVERLAY_OVERLAY_55_ID

	.balign 4
	.global UNK_020F2D64
UNK_020F2D64: ; 0x020F2D64
	.word HOF_OverlayInit, HOF_OverlayRun, HOF_OverlayTeardown, SDK_OVERLAY_OVERLAY_69_ID

	.balign 4
	.global UNK_020F2D74
UNK_020F2D74: ; 0x020F2D74
	.word BagApplication_Init, BagApplication_Main, BagApplication_Exit, SDK_OVERLAY_OVERLAY_75_ID

	.balign 4
	.global UNK_020F2D84
UNK_020F2D84: ; 0x020F2D84
	.word BoatCutscene_CanalaveShip_Init, BoatCutscene_CanalaveShip_Main, BoatCutscene_CanalaveShip_Exit, SDK_OVERLAY_OVERLAY_78_ID

	.balign 4
	.global UNK_020F2D94
UNK_020F2D94: ; 0x020F2D94
	.word ApplicationInit_Battle, ApplicationMain_Battle, ApplicationExit_Battle, SDK_OVERLAY_OVERLAY_11_ID

	.balign 4
	.global UNK_020F2DA4
UNK_020F2DA4: ; 0x020F2DA4
	.word Diploma_Init, Diploma_Main, Diploma_Exit, SDK_OVERLAY_OVERLAY_86_ID

	.section .data

	.balign 4
	.global UNK_02105DB8
UNK_02105DB8: ; 0x02105DB8
	.word 0 ; u8 *

	.balign 4
	.global UNK_02105DBC
UNK_02105DBC: ; 0x02105DBC
	.word TradeRoom_Init, TradeRoom_Main, TradeRoom_Exit, SDK_OVERLAY_OVERLAY_71_ID

	.balign 4
	.global UNK_02105DCC
UNK_02105DCC: ; 0x02105DCC
	.word ov17_021DDB58, ov17_021DDC30, ov17_021DDCF4, SDK_OVERLAY_OVERLAY_17_ID

	.balign 4
	.global UNK_02105DDC
UNK_02105DDC: ; 0x02105DDC
	.word ov17_021D83E4, ov17_021D84F0, ov17_021D8738, SDK_OVERLAY_OVERLAY_17_ID

