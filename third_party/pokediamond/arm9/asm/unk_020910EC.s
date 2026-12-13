	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020FF500
UNK_020FF500: ; 0x020FF500
	.byte 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00

	.global UNK_020FF50C
UNK_020FF50C: ; 0x020FF50C
	.byte 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00

	.global UNK_020FF518
UNK_020FF518: ; 0x020FF518
	.byte 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00, 0x00

	.global UNK_020FF524
UNK_020FF524: ; 0x020FF524
	.byte 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global UNK_020FF534
UNK_020FF534: ; 0x020FF534
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global UNK_020FF554
UNK_020FF554: ; 0x020FF554
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global UNK_020FF564
UNK_020FF564: ; 0x020FF564
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global UNK_020FF56C
UNK_020FF56C: ; 0x020FF56C
	.byte 0, 0x00, 0, 0x00

	.global UNK_020FF570
UNK_020FF570: ; 0x020FF570
	.byte 0, 0x00

	.global UNK_020FF572
UNK_020FF572: ; 0x020FF572
	.byte 0

	.global UNK_020FF573
UNK_020FF573: ; 0x020FF573
	.byte 0x00

	.section .data

	.global UNK_02106170
UNK_02106170: ; 0x02106170
	.word UNK_020FF573
	.word UNK_020FF572
	.word UNK_020FF570
	.word UNK_020FF56C
	.word UNK_020FF564
	.word UNK_020FF554
	.word UNK_020FF534

