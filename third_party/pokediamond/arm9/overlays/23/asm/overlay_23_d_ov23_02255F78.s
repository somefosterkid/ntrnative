	.include "asm/macros.inc"
	.include "global.inc"
	.section .rodata

	.global sButtonPositions
sButtonPositions: ; 0x02255FB8
	.byte 0

	.global ov23_02255FB9
ov23_02255FB9: ; 0x02255FB9
	.byte 0

	.global ov23_02255FBA
ov23_02255FBA: ; 0x02255FBA
	.byte 0

	.global ov23_02255FBB
ov23_02255FBB: ; 0x02255FBB
	.byte 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0

	.global sPressedButtonTiles
sPressedButtonTiles: ; 0x02255FF
	.word sPressed0Tiles, ov23_02255D38, ov23_02255E18, ov23_02255D78
	.word sPressed4Tiles, ov23_02255D58, sPressed6Tiles, sPressed7Tiles
	.word ov23_02255E78, ov23_02255E58, ov23_02255E38, ov23_02255DD8
	.word sPressedPlusTiles, ov23_02255DB8, ov23_02255D98, sPressedEqualsTiles
	.word sPressedClearTiles
