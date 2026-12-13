	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.global sRenderFuncs
sRenderFuncs: ; 0x020EE658
	.word SpriteList_DrawSprite_Stub, SpriteList_DrawSprite

	.global UNK_020EE660
UNK_020EE660: ; 0x020EE660
	.word Sprite_UpdateAnimInternal_Stub, Sprite_UpdateAnimInternal

	.section .data

	.global UNK_02105BBC
UNK_02105BBC: ; 0x02105BBC
	.asciz "data/clact_default.NANR"

	.section .bss

	.global sBillboardLists
sBillboardLists: ; 0x021C59A8
	.space 0x8

