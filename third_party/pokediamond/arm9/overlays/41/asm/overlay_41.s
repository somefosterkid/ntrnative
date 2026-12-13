	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov41_02255794
ov41_02255794: ; 0x02255794
	.word ov41_02254B58, State_EditTimer, State_TimerRunning, State_TimerPaused
	.word State_TimerSounding, State_SoundingPaused, ov41_02255018

	.global ov41_022557B0
ov41_022557B0: ; 0x022557B0
	.byte 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0

	.global ov41_022557DC
ov41_022557DC: ; 0x022557DC
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00, 0x00, 0, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00
