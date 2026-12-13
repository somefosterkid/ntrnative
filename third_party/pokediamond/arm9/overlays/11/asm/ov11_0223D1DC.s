	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global ov11_0225E178
ov11_0225E178: ; 0x0225E178
	.byte 0x21

	.global ov11_0225E179
ov11_0225E179: ; 0x0225E179
	.byte 0x64, 0x24, 0x64
	.byte 0x2B, 0x64, 0x32, 0x64, 0x3C, 0x64, 0x4B, 0x64, 0x01, 0x01, 0x85, 0x64
	.byte 0xA6, 0x64, 0x02, 0x01, 0xE9, 0x64, 0x85, 0x32, 0x03, 0x01, 0x00, 0x00

	.global sBattleControlCommands
sBattleControlCommands: ; 0x0225E194
	.word BattleControllerPlayer_InitBattleMons
	.word BattleControllerPlayer_StartEncounter, BattleControllerPlayer_TrainerMessage, BattleControllerPlayer_ShowBattleMon, BattleControllerPlayer_InitCommandSelection
	.word BattleControllerPlayer_CommandSelectionInput, BattleControllerPlayer_CalcTurnOrder, BattleControllerPlayer_CheckPreMoveActions, BattleControllerPlayer_BranchActions
	.word BattleControllerPlayer_CheckFieldConditions, BattleControllerPlayer_CheckMonConditions, BattleControllerPlayer_CheckSideConditions, BattleControllerPlayer_TurnEnd
	.word BattleControllerPlayer_FightCommand, BattleControllerPlayer_ItemCommand, BattleControllerPlayer_SwitchCommand, BattleControllerPlayer_FleeCommand
	.word BattleControllerPlayer_SafariBallCommand, ov11_0223F770, ov11_0223F7CC, BattleControllerPlayer_SafariFleeCommand
	.word BattleControllerPlayer_ExecScript, BattleControllerPlayer_BeforeMove, BattleControllerPlayer_TryMove, BattleControllerPlayer_PrimaryEffect
	.word BattleControllerPlayer_CheckMoveFailure, BattleControllerPlayer_UseMove, BattleControllerPlayer_UpdateHP, BattleControllerPlayer_AfterMoveMessage
	.word BattleControllerPlayer_LeftoverState29, BattleControllerPlayer_AfterMoveEffects, BattleControllerPlayer_LoopMultiHit, BattleControllerPlayer_LeftoverState32
	.word BattleControllerPlayer_LoopWhileFainted, BattleControllerPlayer_LoopSpreadMoves, BattleControllerPlayer_FaintAfterSelfdestruct, BattleControllerPlayer_TriggerAfterHitEffects
	.word BattleControllerPlayer_LeftoverState37, BattleControllerPlayer_UpdateMoveBuffers, BattleControllerPlayer_MoveEnd, BattleControllerPlayer_CheckAnyFainted
	.word BattleControllerPlayer_HandleResult, BattleControllerPlayer_EndFight, BattleControllerPlayer_EndWait
