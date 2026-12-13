	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov05_021F65FC
ov05_021F65FC: ; 0x021F65FC
	.word ov05_021FD1F8, ov05_021FD1E0, ov05_021FD210

	.section .data

	.global ov05_021FD1E0
ov05_021FD1E0: ; 0x021FD1E0
	.asciz "data/area01light.txt"

	.balign 4
	.global ov05_021FD1F8
ov05_021FD1F8: ; 0x021FD1F8
	.asciz "data/area00light.txt"

	.balign 4
	.global ov05_021FD210
ov05_021FD210: ; 0x021FD210
	.asciz "data/area02light.txt"
