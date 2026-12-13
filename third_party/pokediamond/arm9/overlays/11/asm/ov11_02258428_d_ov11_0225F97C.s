	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov11_0225FAAC
ov11_0225FAAC: ; 0x0225FAAC
	.byte 0, 0x00, 0, 0x00, 0, 0, 0, 0, 0x00, 0x00, 0, 0
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_OpenActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_OpenActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_DrawActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_DrawActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D0, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_OpenFirstBattleMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D0, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_DrawFirstBattleMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_OpenActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F7E8, ov11_0225F75C, ov11_0225FE10, BattleSystem_Cursor_Menu, SaveActionMenuCursorPos, BattleSubscreen_DrawActionMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word sPalParkMenuTouchRects, ov11_0225F77C, ov11_0225FE14, BattleSystem_Cursor_PalPark, 0x00000000, BattleSubscreen_OpenPalParkMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word sPalParkMenuTouchRects, ov11_0225F77C, ov11_0225FE14, BattleSystem_Cursor_PalPark, 0x00000000, BattleSubscreen_DrawPalParkMenu, BattleSubscreen_ProcessActionInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word sMoveSelectMenuTouchRects, ov11_0225F810, ov11_0225FE18, BattleSystem_Cursor_Moves, SaveMoveSelectMenuCursorPos, BattleSubscreen_DrawMoveSelectMenu, BattleSubscreen_ProcessMoveInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word sTargetSelectMenuTouchRects, ov11_0225F7C0, ov11_0225FE20, BattleSystem_Cursor_Battler, SaveTargetSelectMenuCursorPos, BattleSubscreen_DrawTargetSelectMenu, BattleSubscreen_ProcessTargetInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D8, ov11_0225F6B0, ov11_0225FE0C, BattleSystem_Cursor_YesNo, 0x00000000, BattleSubscreen_DrawYesNoMenu, BattleSubscreen_ProcessYesNoInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D8, ov11_0225F6B0, ov11_0225FE0C, BattleSystem_Cursor_YesNo, 0x00000000, BattleSubscreen_DrawForgetMoveMenu, BattleSubscreen_ProcessYesNoInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D8, ov11_0225F6B0, ov11_0225FE0C, BattleSystem_Cursor_YesNo, 0x00000000, BattleSubscreen_DrawGiveUpMoveMenu, BattleSubscreen_ProcessYesNoInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D8, ov11_0225F6B0, ov11_0225FE0C, BattleSystem_Cursor_YesNo, 0x00000000, BattleSubscreen_DrawUseNextMonMenu, BattleSubscreen_ProcessYesNoInput

	.short 0, 0, 0, 0, 0x0000, 0, 0, 0, 0, 0x0000
	.word ov11_0225F6D8, ov11_0225F6B0, ov11_0225FE0C, BattleSystem_Cursor_YesNo, 0x00000000, ov11_02259B94, BattleSubscreen_ProcessYesNoInput

	.global ov11_0225FE0C
ov11_0225FE0C: ; 0x0225FE0C
	.byte 0x01, 0x04, 0x00, 0x00

	.global ov11_0225FE10
ov11_0225FE10: ; 0x0225FE10
	.byte 0x01, 0x02, 0x03, 0x04

	.global ov11_0225FE14
ov11_0225FE14: ; 0x0225FE14
	.byte 0x01, 0x04, 0x00, 0x00

	.global ov11_0225FE18
ov11_0225FE18: ; 0x0225FE18
	.byte 0x04, 0x08, 0x09, 0x0A, 0x0B, 0x00, 0x00, 0x00

	.global ov11_0225FE20
ov11_0225FE20: ; 0x0225FE20
	.byte 0x06, 0x0C, 0x0D, 0x05, 0x04, 0x00, 0x00, 0x00
