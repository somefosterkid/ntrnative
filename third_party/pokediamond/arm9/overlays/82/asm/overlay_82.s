	.include "asm/macros.inc"
	.include "global.inc"
	.rodata
	.data
	.global ov82_0222F8E0
ov82_0222F8E0: ; 0x0222F8E0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00

	.global ov82_0222F92C
ov82_0222F92C: ; 0x0222F92C
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00

	.global ov82_0222F978
ov82_0222F978: ; 0x0222F978
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00

	.global ov82_0222F9C4
ov82_0222F9C4: ; 0x0222F9C4
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00

	.global ov82_0222FA0C
ov82_0222FA0C: ; 0x0222FA0C
	.word WifiBattleTower_ScreenInit

	.global ov82_0222FA10
ov82_0222FA10: ; 0x0222FA10
	.word WifiBattleTower_ScreenMain

	.global ov82_0222FA14
ov82_0222FA14: ; 0x0222FA14
	.word WifiBattleTower_ScreenExit

	.global ov82_0222FA18
ov82_0222FA18: ; 0x0222FA18
	.word WifiBattleTower_State_InitialPrompt, WifiBattleTower_State_InitialYesNoMenu, WifiBattleTower_State_InitInet, ov82_0222E67C
	.word WifiBattleTower_State_InitNasLogin, ov82_0222E708, WifiBattleTower_State_InitHttp, ov82_0222E7E8
	.word ov82_0222E7F8, ov82_0222E8B0, ov82_0222E8C8, WifiBattleTower_State_SelectOpponentPrompt
	.word WifiBattleTower_State_DrawOpponentSelect, WifiBattleTower_State_SelectOpponent, ov82_0222EAA4, WifiBattleTower_State_RequestDownload
	.word WifiBattleTower_State_WaitDownload, WifiBattleTower_State_DownloadCompletePrompt, WifiBattleTower_State_AlreadyChallengedPrompt, WifiBattleTower_State_ExitPrompt
	.word WifiBattleTower_State_ExitYesNo, WifiBattleTower_State_ExitMatchListPrompt, WifiBattleTower_State_ExitMatchListYesNo, WifiBattleTower_State_UploadPrompt
	.word WifiBattleTower_State_RequestUpload, WifiBattleTower_State_WaitUpload, WifiBattleTower_State_UploadCompletePrompt, WifiBattleTower_State_SelectRankPrompt
	.word WifiBattleTower_State_DrawRankSelect, WifiBattleTower_State_SelectRank, WifiBattleTower_State_MatchListSelectPrompt, WifiBattleTower_State_DrawMatchListSelect
	.word WifiBattleTower_State_SelectMatchList, WifiBattleTower_State_DownloadMatchListPrompt, ov82_0222F0A8, WifiBattleTower_State_WaitMatchList
	.word WifiBattleTower_State_MatchListCompletePrompt, WifiBattleTower_State_InitSave, WifiBattleTower_State_WaitSave, WifiBattleTower_State_GoodbyePrompt
	.word WifiBattleTower_State_CleanupInet, WifiBattleTower_State_DisconnectingPrompt, WifiBattleTower_State_Idle, WifiBattleTower_State_DisconnectEntry
	.word WifiBattleTower_State_EndSession, WifiBattleTower_State_WaitText, WifiBattleTower_State_WaitTextYesNo, WifiBattleTower_State_WaitTextTimed
	.word WifiBattleTower_State_DisconnectYesNo, WifiBattleTower_State_ConnectedPrompt, WifiBattleTower_State_ConnectedYesNoMenu, WifiBattleTower_State_ShowError
	.word WifiBattleTower_State_ErrorCleanup, WifiBattleTower_State_ShowDwcError, WifiBattleTower_State_DwcErrorAck, 0x00000000
	.word 0x00000000, 0x00000000

	.bss
	.global ov82_0222FB00
ov82_0222FB00: ; 0x0222FB00
	.space 0xC

	.global ov82_0222FB0C
ov82_0222FB0C: ; 0x0222FB0C
	.space 0x8

	.global ov82_0222FB14
ov82_0222FB14: ; 0x0222FB14
	.space 0xCC

	.global ov82_0222FBE0
ov82_0222FBE0: ; 0x0222FBE0
	.space 0x1B

	.global ov82_0222FBFB
ov82_0222FBFB: ; 0x0222FBFB
	.space 0x5

	.global ov82_0222FC00
ov82_0222FC00: ; 0x0222FC00
	.space 0x3

	.global ov82_0222FC03
ov82_0222FC03: ; 0x0222FC03
	.space 0x9

	.global ov82_0222FC0C
ov82_0222FC0C: ; 0x0222FC0C
	.space 0x14
