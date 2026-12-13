	.include "asm/macros.inc"
	.include "global.inc"


	.section .data
	.section .bss

	.global gSPLRandomState
gSPLRandomState: ; 0x021C8C5C
	.space 0x4

	.global wvrLockId
wvrLockId: ; 0x021C8C60
	.space 0x4

	.global wvrVRam
wvrVRam: ; 0x021C8C64
	.space 0x4

	.global wvrArg
wvrArg: ; 0x021C8C68
	.space 0x4

	.global wvrCallback
wvrCallback: ; 0x021C8C6C
	.space 0x4

