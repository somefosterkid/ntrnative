	.include "asm/macros.inc"
	.include "global.inc"


	.section .rodata

	.global UNK_020FD154
UNK_020FD154: ; 0x020FD154
	.byte 0x04, 0x08, 0x00, 0x00

	.global UNK_020FD158
UNK_020FD158: ; 0x020FD158
	.byte 0, 0, 0, 0x00

	.global UNK_020FD15C
UNK_020FD15C: ; 0x020FD15C
	.word PoffinManager_Init, PoffinManager_Main, PoffinManager_Exit, SDK_OVERLAY_OVERLAY_65_ID

	.global UNK_020FD16C
UNK_020FD16C: ; 0x020FD16C
	.word PoffinCutscene_Init, PoffinCutscene_Main, PoffinCutscene_Exit, SDK_OVERLAY_OVERLAY_65_ID

	.global sFlavorPreferences
sFlavorPreferences: ; 0x020FD17C
	.byte 0

	.global UNK_020FD17D
UNK_020FD17D: ; 0x020FD17D
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0, 0x00, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0x00, 0x00

	.global gPoffinCaseAppTemplate
gPoffinCaseAppTemplate: ; 0x020FD1B0
	.word PoffinCaseApp_Init, PoffinCaseApp_Main, PoffinCaseApp_Exit, 0xFFFFFFFF

