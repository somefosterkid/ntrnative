	.include "asm/macros.inc"
	.include "global.inc"
	.rodata

	.global ov76_021D8F1C
ov76_021D8F1C: ; 0x021D8F1C
	.word MoveReminder_ShouldTeachMove_Yes

	.global ov76_021D8F20
ov76_021D8F20: ; 0x021D8F20
	.word MoveReminder_ShouldTeachMove_No, MoveReminder_GiveUpTeachingMon_Yes, MoveReminder_GiveUpTeachingMon_No, MoveReminder_MoreThanFourMovesDelete_Yes
	.word MoveReminder_MoreThanFourMovesDelete_No, MoveReminder_StopTryingToTeachMove_Yes, MoveReminder_StopTryingToTeachMove_No, MoveReminder_ForgetThisMove_Yes
	.word MoveReminder_ForgetThisMove_No

	.global ov76_021D8F44
ov76_021D8F44: ; 0x021D8F44
	.byte 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
