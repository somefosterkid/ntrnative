#include "constants/sndseq.h"
#include "constants/moves.h"
#include "constants/std_script.h"
#include "constants/species.h"
#include "constants/sprites.h"
#include "constants/maps.h"
#include "constants/mmodel.h"
#include "constants/items.h"
#include "msgdata/msg/msg_0096_D31R0201.h"
#include "msgdata/msg/msg_0066_D23R0102.h"
	.include "macros.inc"
	.include "overlay_01_02203A18.inc"
	.include "global.inc"

	.public ov01_02203B28
	.public ov01_02203BB4
	.public ov01_02203CA0
	.public ov01_02203CB8
	.public ov01_02203DC0
	.text

	.rodata
	.balign 4, 0

	.global ov01_02209518
ov01_02209518: ; 0x02209518
	.word 0x00000068
	.word ov01_02203BB4
	.word ov01_02203CA0
	.word ov01_02203CB8
	.word ov01_02203DC0

	.global ov01_0220952C
ov01_0220952C: ; 0x0220952C
	.byte 0x00, 0x00, 0x00, 0x00
	.byte 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x02, 0x00, 0x00, 0x00

	.global ov01_02209544
ov01_02209544: ; 0x02209544
	.word 0x00000002, 0x00000096
	.word 0x00000003, 0x00000097
	.word 0x00000004, 0x00000098
	.word 0x00000005, 0x00000099
	.word 0x00000006, 0x0000009A
	.word 0x00000007, 0x0000009B
	.word 0x00000008, 0x0000009C
	.word 0x00000009, 0x0000009D
	.word 0x0000000A, 0x0000009E
	.word 0x0000000B, 0x0000009F
	.word 0x0000000C, 0x000000A0
	.word 0x0000000D, 0x000000A1
	.word 0x0000000E, 0x000000A2
	.word 0x0000000F, 0x000000A3
