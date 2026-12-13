	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global sBottomScreenHandlers
sBottomScreenHandlers: ; 0x021F6788
	.word ov05_021DBE90

	.global ov05_021F678C
ov05_021F678C: ; 0x021F678C
	.word 0x00000000

	.global ov05_021F6790
ov05_021F6790: ; 0x021F6790
	.word ov05_021DBEBC

	.global ov05_021F6794
ov05_021F6794: ; 0x021F6794
	.word ov05_021DBEE4, ov05_021DBE98, 0x00000000, ov05_021DBEC4
	.word ov05_021DBEF0, ov05_021DBEA0, 0x00000000, ov05_021DBECC
	.word ov05_021DBEEC, ov05_021EFBB4, 0x00000000, ov05_021EFBCC
	.word ov05_021EFBD8
