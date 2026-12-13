	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global sPlayerAvatarBitUpdateFuncs
sPlayerAvatarBitUpdateFuncs: ; 0x021F7734
	.word ov05_021E6014, PlayerAvatar_RequestStateCycle, ov05_021E609C, ov05_021E610C
	.word ov05_021E6118, ov05_021E6134, ov05_021E6150, ov05_021E616C
	.word ov05_021E6188
