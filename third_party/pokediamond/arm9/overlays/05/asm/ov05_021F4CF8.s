	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global sEncounterTableIndexes_DPt
sEncounterTableIndexes_DPt: ; 0x021FC644
.ifdef DIAMOND
	.word 2, 3, 4
.else
	.word 5, 6, 7
.endif
