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
	.include "overlay_01_021F8D80.inc"
	.include "global.inc"

	.public ov01_021F9140
	.public ov01_021F9154
	.public ov01_021F917C
	.public ov01_021F91A4
	.public ov01_021F9344
	.public ov01_021F8FC0
	.text

	.rodata
	.balign 4, 0

	.global ov01_02208B5C
ov01_02208B5C: ; 0x02208B5C
	.word ov01_021F9154
	.word ov01_021F917C
