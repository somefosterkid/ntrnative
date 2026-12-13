	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov40_02255314
ov40_02255314: ; 0x02255314
	.word ov40_022549F0, State_EditingAlarm, State_AlarmSet, State_AlarmBlaring
	.word ov40_02254D18

	.global ov40_02255328
ov40_02255328: ; 0x02255328
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global ov40_02255340
ov40_02255340: ; 0x02255340
	.byte 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0x00, 0, 0x00
	.byte 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
