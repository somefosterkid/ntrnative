	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov22_02255618
ov22_02255618: ; 0x02255618
	.byte 0xFE, 0x70, 0x70, 0x27

	.global ov22_0225561C
ov22_0225561C: ; 0x0225561C
	.word ov22_022549FC, State_InactiveTimer, State_ActiveTimer, State_HoldingButton
	.word State_ResetSequence, ov22_02254C50

	.global ov22_02255634
ov22_02255634: ; 0x02255634
	.byte 0x02, 0x03, 0x04, 0x00

	.global ov22_02255638
ov22_02255638: ; 0x02255638
	.word Task_HandleInactiveTimerGraphics, ov22_02255268, Task_HandleActiveTimer, ov22_02255300
	.word Task_HandleSpeedUpButtonBlinking, Task_BeginExplosion, Task_PostResetBlinkingAnimation

	.global ov22_02255654
ov22_02255654: ; 0x02255654
	.byte 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x0E, 0x00
	.byte 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
