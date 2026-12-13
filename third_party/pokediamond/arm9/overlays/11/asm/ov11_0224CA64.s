	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov11_0225E70C
ov11_0225E70C: ; 0x0225E70C
	.word BtlIOCmd_None, ov11_0224CB78, ov11_0224CB98
	.word BtlIOCmd_ShowEncounter, BtlIOCmd_ShowPokemon, BtlIOCmd_ReturnPokemon, BtlIOCmd_OpenCaptureBall
	.word BtlIOCmd_DeletePokemon, BtlIOCmd_SetTrainerEncounter, BtlIOCmd_ThrowTrainerBall, ov11_0224CC48
	.word BtlIOCmd_SlideTrainerIn, BtlIOCmd_SlideHealthBoxIn, BtlIOCmd_SlideHealthBoxOut, BtlIOCmd_SetCommandSelection
	.word BtlIOCmd_ShowMoveSelectMenu, BtlIOCmd_ShowTargetSelectMenu, BtlIOCmd_ShowBagMenu, BtlIOCmd_ShowPartyMenu
	.word BtlIOCmd_ShowYesNoMenu, BtlIOCmd_PrintAttackMessage, BtlIOCmd_PrintBattleMessage, BtlIOCmd_SetMoveAnimation
	.word BtlIOCmd_FlickerBattler, BtlIOCmd_UpdateHPGauge, BtlIOCmd_UpdateExpGauge, BtlIOCmd_PlayFaintingSequence
	.word BtlIOCmd_PlaySound, BtlIOCmd_FadeOut, BtlIOCmd_ToggleVanish, BtlIOCmd_SetStatusIcon
	.word BtlIOCmd_PrintTrainerMessage, BtlIOCmd_PrintRecallMessage, BtlIOCmd_PrintSendOutMessage, BtlIOCmd_PrintBattleStartMessage
	.word BtlIOCmd_PrintLeadMonMessage, BtlIOCmd_PlayLevelUpAnimation, BtlIOCmd_SetAlertMessage, BtlIOCmd_RefreshHPGauge
	.word BtlIOCmd_UpdatePartyMon, BtlIOCmd_SlideInPanel, BtlIOCmd_StopGaugeAnimation, BtlIOCmd_RefreshPartyStatus
	.word BtlIOCmd_ForgetMove, BtlIOCmd_SetMosaic, BtlIOCmd_ChangeWeatherForm, ov11_0224D184
	.word BtlIOCmd_ClearTouchScreen, BtlIOCmd_ShowBattleStartPartyGauge, BtlIOCmd_HideBattleStartPartyGauge, BtlIOCmd_ShowPartyGauge
	.word BtlIOCmd_HidePartyGauge, BtlIOCmd_LoadPartyGaugeGraphics, BtlIOCmd_FreePartyGaugeGraphics, BtlIOCmd_IncrementRecord
	.word ov11_0224D364, BtlIOCmd_RestoreSprite, BtlIOCmd_SpriteToOAM, BtlIOCmd_OAMToSprite
	.word BtlIOCmd_PrintResultMessage, BtlIOCmd_RefreshSprite, ov11_0224D3CC, BtlIOCmd_FlyMoveHitSoundEffect
	.word BtlIOCmd_PlayMusic, ov11_0224D404, BtlIOCmd_SubmitResult, BtlIOCmd_ClearMessageBox
