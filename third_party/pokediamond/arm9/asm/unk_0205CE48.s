	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.global sItemUseFuncs
sItemUseFuncs: ; 0x020F7260
	.word 0x00000000, UseBagMessageItem, 0x00000000
	.word UseHealingItemFromMenu, 0x00000000, 0x00000000
	.word UseTownMapFromMenu, UseTownMapInField, 0x00000000
	.word UseExplorerKitFromMenu, UseExplorerKitInField, CanUseExplorerKit
	.word UseBicycleFromMenu, UseBicycleInField, CanUseBicycle
	.word UseJournalFromMenu, UseJournalInField, 0x00000000
	.word sub_0205D400, 0x00000000, 0x00000000
	.word UseMailFromMenu, 0x00000000, 0x00000000
	.word UseBerryFromMenu, 0x00000000, CanUseBerry
	.word UsePoffinCaseFromMenu, UsePoffinCaseInField, 0x00000000
	.word UsePalPadFromMenu, UsePalPadInField, 0x00000000
	.word UsePokeRadarFromMenu, UsePokeRadarInField, CanUsePokeRadar
	.word UseSprayDuckFromMenu, UseSprayDuckInField, CanUseSprayDuck
	.word UseMulchFromMenu, 0x00000000, CanUseMulch
	.word UseHoneyFromMenu, 0x00000000, 0x00000000
	.word UseVsSeekerFromMenu, UseVsSeekerInField, CanUseVsSeeker
	.word UseOldRodFromMenu, UseOldRodInField, CanUseFishingRod
	.word UseGoodRodFromMenu, UseGoodRodInField, CanUseFishingRod
	.word UseSuperRodFromMenu, UseSuperRodInField, CanUseFishingRod
	.word 0x00000000, UseBagMessageItem, 0x00000000
	.word UseEvoStoneFromMenu, 0x00000000, 0x00000000
	.word UseEscapeRopeFromMenu, 0x00000000, CanUseEscapeRope
	.word UseAzureFluteFromMenu, UseAzureFluteInField, CanUseAzureFlute

