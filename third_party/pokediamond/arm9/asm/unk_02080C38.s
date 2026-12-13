	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global sNormalRankCameraFrameDelays
sNormalRankCameraFrameDelays: ; 0x020FBB90
	.byte 0x14, 0x14, 0xFF, 0x0F, 0x19, 0xFF, 0x00, 0x00

	.global sGreatRankCameraFrameDelays
sGreatRankCameraFrameDelays: ; 0x020FBB98
	.byte 0x0A, 0x0A, 0x1E, 0xFF, 0x0F, 0x0F, 0x0F, 0xFF

	.global sUltraRankCameraFrameDelays
sUltraRankCameraFrameDelays: ; 0x020FBBA0
	.byte 0x0A, 0x08, 0x14, 0x1C, 0xFF, 0x0F, 0x0F, 0x08, 0x08, 0xFF, 0x00, 0x00

	.global sLinkMasterRankCameraFrameDelays
sLinkMasterRankCameraFrameDelays: ; 0x020FBBAC
	.byte 0x08, 0x08, 0x08, 0x08, 0x1E, 0xFF, 0x0F, 0x0F, 0x08, 0x08, 0x14, 0xFF

	.global ContestFinalScoringAppTemplate
ContestFinalScoringAppTemplate: ; 0x020FBBB8
	.word ContestFinalScoring_Init, ContestFinalScoring_Main, ContestFinalScoring_Exit, SDK_OVERLAY_OVERLAY_12_ID

	.global VisualCompetitionScoringAppTemplate
VisualCompetitionScoringAppTemplate: ; 0x020FBBC8
	.word VisualCompetitionScoring_Init, VisualCompetitionScoring_Main, VisualCompetitionScoring_Exit, SDK_OVERLAY_OVERLAY_12_ID

	.global VisualCompetitionAppTemplate
VisualCompetitionAppTemplate: ; 0x020FBBD8
	.word VisualCompetition_Init, VisualCompetition_Main, VisualCompetition_Exit, SDK_OVERLAY_OVERLAY_17_ID

	.global ActingCompetitionAppTemplate
ActingCompetitionAppTemplate: ; 0x020FBBE8
	.word ActingCompetition_Init, ActingCompetition_Main, ActingCompetition_Exit, SDK_OVERLAY_OVERLAY_12_ID

	.global DanceCompetitionAppTemplate
DanceCompetitionAppTemplate: ; 0x020FBBF8
	.word DanceCompetition_Init, DanceCompetition_Main, DanceCompetition_Exit, SDK_OVERLAY_OVERLAY_12_ID

