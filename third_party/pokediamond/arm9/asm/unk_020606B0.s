	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global tradeSequenceAppMan
tradeSequenceAppMan: ; 0x020F7630
	.word TradeSequence_Init, TradeSequence_Main, TradeSequence_Exit, SDK_OVERLAY_OVERLAY_81_ID

