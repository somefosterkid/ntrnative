	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global UNK_020FCAA8
UNK_020FCAA8: ; 0x020FCAA8
	.word MailViewer_Init, MailViewer_Main, ov61_021D7568, SDK_OVERLAY_OVERLAY_61_ID

	.global UNK_020FCAB8
UNK_020FCAB8: ; 0x020FCAB8
	.word EasyChat_Init, EasyChat_Main, EasyChat_Exit, SDK_OVERLAY_OVERLAY_15_ID
