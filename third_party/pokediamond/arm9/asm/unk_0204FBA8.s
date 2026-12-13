	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020F5838
UNK_020F5838: ; 0x020F5838
	.word CommManUnderground_BaseTransitionStartTaskServer, CommManUnderground_BaseTransitionStartTaskClient, CommManUnderground_BaseTransitionStartTaskAlone, CommManUnderground_ClosedBaseTransitionStartTask

	.global UNK_020F5848
UNK_020F5848: ; 0x020F5848
	.word FieldCommTask_BattleRoomMovement, CommManUnderground_MainTaskClient, CommManUnderground_MainTaskServer, CommManUnderground_WaitForDataReadTaskClient
	.word CommManUnderground_WaitForFlagDataReceiptTaskClient, CommManUnderground_WaitForTrapDataReceiptTaskClient, CommManUnderground_WaitForBaseDataReceiptTaskClient, CommManUnderground_BaseTransitionStartTaskClient
	.word CommManUnderground_BaseTransitionTaskClient, CommManUnderground_BaseTransitionEndTaskClient, CommManUnderground_BaseTransitionStartTaskServer, CommManUnderground_BaseTransitionTaskServer
	.word CommManUnderground_BaseTransitionEndTaskServer, 0x00000000

	.section .data

	.global UNK_02105E74
UNK_02105E74: ; 0x02105E74
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00

	.global UNK_02105E80
UNK_02105E80: ; 0x02105E80
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0x00, 0x00

	.global UNK_02105E94
UNK_02105E94: ; 0x02105E94
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00

	.global UNK_02105EB0
UNK_02105EB0: ; 0x02105EB0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00

	.section .bss

	.global sFieldCommMan
sFieldCommMan: ; 0x021C5A6C
	.space 0x4

