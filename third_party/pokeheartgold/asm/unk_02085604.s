#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/ribbon.h"
#include "constants/field_move_response.h"
#include "msgdata/msg/msg_0300.h"
	.include "macros.inc"
	.include "unk_02085604.inc"
	.include "global.inc"

	.public gOverlayTemplate_Battle
	.public gNatureStatMods

	.public sub_02085820
	.public sub_020858DC
	.public sub_02085938
	.public sub_02085974
	.text

	.rodata
	.balign 4, 0

	.global _0210271C
_0210271C:
	.word sub_02085820
	.word sub_02085938
	.word sub_02085974
	.word sub_020858DC
	.data
