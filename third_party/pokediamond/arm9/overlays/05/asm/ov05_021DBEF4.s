	.include "asm/macros.inc"
	.include "global.inc"
	.section .data

	.balign 4
	.global ov05_021FD228
ov05_021FD228: ; 0x021FD228
	.asciz "sea"

	.balign 4
	.global ov05_021FD22C
ov05_021FD22C: ; 0x021FD22C
	.asciz "rhana"

	.balign 4
	.global ov05_021FD234
ov05_021FD234: ; 0x021FD234
	.asciz "hamabe"

	.balign 4
	.global ov05_021FD23C
ov05_021FD23C: ; 0x021FD23C
	.asciz "asasea"

	.balign 4
	.global ov05_021FD244
ov05_021FD244: ; 0x021FD244
	.asciz "lakep.1"

	.balign 4
	.global ov05_021FD24C
ov05_021FD24C: ; 0x021FD24C
	.asciz "dun_sea"

	.balign 4
	.global ov05_021FD254
ov05_021FD254: ; 0x021FD254
	.asciz "t3_fl_p.1"

	.balign 4
	.global ov05_021FD260
ov05_021FD260: ; 0x021FD260
	.asciz "t3_fl_r.1"

	.balign 4
	.global ov05_021FD26C
ov05_021FD26C: ; 0x021FD26C
	.asciz "t3_fl_y.1"

	.balign 4
	.global ov05_021FD278
ov05_021FD278: ; 0x021FD278
	.asciz "asahamabe"

	.balign 4
	.global ov05_021FD284
ov05_021FD284: ; 0x021FD284
	.asciz "t3_fl_b.1"

	.balign 4
	.global ov05_021FD290
ov05_021FD290: ; 0x021FD290
	.word ov05_021FD228, ov05_021FD22C, ov05_021FD23C, ov05_021FD234
	.word ov05_021FD278, ov05_021FD284, ov05_021FD254, ov05_021FD260
	.word ov05_021FD26C, ov05_021FD24C, ov05_021FD244

	.global ov05_021FD2BC
ov05_021FD2BC: ; 0x021FD2BC
	.asciz "data/fld_anime%d.bin"
