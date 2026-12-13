	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov28_02255E78
ov28_02255E78: ; 0x02255E78
	.byte 0x01, 0x23, 0x46, 0x96, 0xC8, 0xFF, 0x00, 0x00

	.global ov28_02255E80
ov28_02255E80: ; 0x02255E80
	.word ov28_02254A10, ov28_02254A50, ov28_02254AC0

	.global ov28_02255E8C
ov28_02255E8C: ; 0x02255E8C
	.byte 0x64, 0x96, 0xAF, 0xC8

	.global ov28_02255E90
ov28_02255E90: ; 0x02255E90
	.byte 0x64, 0x96, 0xAF, 0xC8

	.global ov28_02255E94
ov28_02255E94: ; 0x02255E94
	.word TapStateIdle, TapStateFirstTap, TapStateHeldTooLong, TapStateReleasedFirst
	.word TapStateDoubleTap

	.global ov28_02255EA8
ov28_02255EA8: ; 0x02255EA8
	.word HandleWanderAction, HandleGatherAction, HandleRunAwayAction, HandleShowLikeAction
	.word HandleShowDislikeAction, HandleJumpAction

	.global ov28_02255EC0
ov28_02255EC0: ; 0x02255EC0
	.short 0x30, 0x2C, 0xB0, 0x2C, 0x30, 0x5C, 0xB0, 0x5C
	.short 0x30, 0x8C, 0xB0, 0x8C

	.global ov28_02255ED8
ov28_02255ED8: ; 0x02255ED8
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x01, 0x00, 0x0E, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.section .data

	.global ov28_02255F20
ov28_02255F20: ; 0x02255F20
	.asciz "icon[%d] REF[%d]\n"

	.balign 4
	.global ov28_02255F34
ov28_02255F34: ; 0x02255F34
	.asciz "------------\n"

	.balign 4
	.global ov28_02255F44
ov28_02255F44: ; 0x02255F44
	.asciz " icon[%d] Default\n"

	.balign 4
	.global ov28_02255F58
ov28_02255F58: ; 0x02255F58
	.asciz " icon[%d] ReaLike\n"

	.balign 4
	.global ov28_02255F6C
ov28_02255F6C: ; 0x02255F6C
	.asciz " icon[%d] ReaHate\n"

	.balign 4
	.global ov28_02255F80
ov28_02255F80: ; 0x02255F80
	.asciz " icon[%d] TcgLike\n"

	.balign 4
	.global ov28_02255F94
ov28_02255F94: ; 0x02255F94
	.asciz " icon[%d] TchHate\n"

	.balign 4
	.global ov28_02255FA8
ov28_02255FA8: ; 0x02255FA8
	.asciz " icon[%d] Reset!!\n"
