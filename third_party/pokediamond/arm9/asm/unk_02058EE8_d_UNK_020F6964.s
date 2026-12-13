	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020F6AFC
	.global UNK_020F6AFC
UNK_020F6AFC: ; 0x020F6AFC
	.word MovementAction_ResumeAnimation_Step0, MovementAction_End

	.global UNK_020F6B04
	.global UNK_020F6B04
UNK_020F6B04: ; 0x020F6B04
	.word MovementAction_FaceSouth_Step0, MovementAction_End

	.global UNK_020F6B0C
	.global UNK_020F6B0C
UNK_020F6B0C: ; 0x020F6B0C
	.word MovementAction_LockDir_Step0, MovementAction_End

	.global UNK_020F6B14
	.global UNK_020F6B14
UNK_020F6B14: ; 0x020F6B14
	.word sub_0205B0F4, MovementAction_End

	.global UNK_020F6B1C
	.global UNK_020F6B1C
UNK_020F6B1C: ; 0x020F6B1C
	.word MovementAction_SetVisible_Step0, MovementAction_End

	.global UNK_020F6B24
	.global UNK_020F6B24
UNK_020F6B24: ; 0x020F6B24
	.word MovementAction_FaceWest_Step0, MovementAction_End

	.global UNK_020F6B2C
	.global UNK_020F6B2C
UNK_020F6B2C: ; 0x020F6B2C
	.word MovementAction_UnlockDir_Step0, MovementAction_End

	.global UNK_020F6B34
	.global UNK_020F6B34
UNK_020F6B34: ; 0x020F6B34
	.word MovementAction_PauseAnimation_Step0, MovementAction_End

	.global UNK_020F6B3C
	.global UNK_020F6B3C
UNK_020F6B3C: ; 0x020F6B3C
	.word MovementAction_FaceEast_Step0, MovementAction_End

	.global UNK_020F6B44
	.global UNK_020F6B44
UNK_020F6B44: ; 0x020F6B44
	.word MovementAction_SetInvisible_Step0, MovementAction_End
