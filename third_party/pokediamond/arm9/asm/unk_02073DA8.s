	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.global sPartyMenuActions
sPartyMenuActions: ; 0x020F9CAC
	.word PartyMenu_SelectSwitch, PartyMenu_CleanupContextMenu2, PartyMenu_SelectItem, PartyMenu_SelectItemGive
	.word PartyMenu_SelectItemTake, PartyMenu_SelectMail, PartyMenu_SelectMailRead, PartyMenu_SelectMailTake
	.word PartyMenu_SelectBallSeal, 0xFFFFFFFE, 0xFFFFFFFE, PartyMenu_SelectChooseWithLimit
	.word PartyMenu_PrintAllEligibilities, PartyMenu_CleanupContextMenu, PartyMenu_SetBallCapsuleAction, PartyMenu_SelectCut
	.word PartyMenu_SelectFly, PartyMenu_SelectSurf, PartyMenu_SelectStrength, PartyMenu_SelectDefog
	.word PartyMenu_SelectRockSmash, PartyMenu_SelectWaterfall, PartyMenu_SelectRockClimb, PartyMenu_SelectFlash
	.word PartyMenu_SelectTeleport, PartyMenu_SelectDig, PartyMenu_SelectSweetScent, PartyMenu_SelectChatter
	.word PartyMenu_SelectMilkDrink, PartyMenu_SelectSoftboiled, 0xFFFFFFFE

