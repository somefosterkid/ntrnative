	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global giftHandlers
giftHandlers: ; 0x020F43E4
	.word CanReceivePokemon, sub_02042F6C, PrepReceivedPokemonMsg, PrepCannotReceivePokemonMsg
	.word CanReceivePokemon, sub_020432C0, PrepReceivedEggMsg, PrepCannotReceivePokemonMsg
	.word CanReceiveItem, GiveItem, PrepReceivedItemMsg, PrepCannotReceiveItemMsg
	.word CanReceiveBattleReg, GiveBattleReg, PrepReceivedRulesMsg, PrepCannotReceiveRulesMsg
	.word CanReceiveDecorationGood, GiveDecorationGood, PrepReceivedDecoGoodMsg, sub_020434A4
	.word CanReceiveCosmetic, GiveCosmetic, PrepReceivedCosmeticMsg, PrepCannotReceiveCosmeticMsg
	.word CanReceivePokemon, GenerateManaphyEgg, PrepReceivedManaphyEggMsg, PrepCannotReceivePokemonMsg
	.word CanReceiveMemberCard, InitDarkraiEvent, PrepReceivedMemberCardMsg, PrepCannotReceiveMemberCardMsg
	.word CanReceiveOaksLetter, InitShayminEvent, PrepReceivedOaksLetterMsg, PrepCannotReceivedOaksLetterMsg
	.word CanReceiveAzureFlute, InitArceusEvent, PrepReceivedAzureFluteMsg, PrepCannotReceiveAzureFluteMsg
	.word CanReceivePoketchApp, GivePoketchApp, sub_02043818, PrepCannotReceivePoketchAppMsg

