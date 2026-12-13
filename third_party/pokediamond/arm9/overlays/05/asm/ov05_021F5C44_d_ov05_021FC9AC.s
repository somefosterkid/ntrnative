	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global sFishingActions
sFishingActions: ; 0x021FC9B8
	.word FishingTask_Start, FishingTask_PreparePlayerAvatar, FishingTask_CastRod, FishingTask_SetFishWait
	.word ov05_021F5E64, FishingTask_CheckForReelInFish, FishingTask_CaughtFish, FishingTask_ReelFishIn
	.word FishingTask_WaitCloseFishingMessage, FishingTask_SetCaughtFish, FishingTask_ReeledInEarly, FishingTask_FishGotAway
	.word FishingTask_SetNoFishWait, FishingTask_WaitForNoFish, FishingTask_WaitCloseMessage, FishingTask_PutRodAway
	.word FishingTask_DelayBeforeFishFishing, ov05_021F606C
