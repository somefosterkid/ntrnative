#include "config.h"
	.include "macros.inc"
	.include "overlay_45_thumb.inc"
	.include "global.inc"

	.public ov45_0222E96C
	.public ov45_0222E9BC
	.public ov45_0222E9E0
	.public ov45_0222E9F8
	.public ov45_0222EA2C
	.public ov45_0222EA4C
	.public ov45_0222EA78
	.public ov45_0222EAD4
	.public ov45_0222EC10
	.public ov45_0222EC3C
	.public ov45_0222EC68
	.public ov45_0222EC90
	.public ov45_0222ECA4
	.public ov45_0222ECB8
	.public ov45_0222ECDC
	.public ov45_0222EDC4
	.public ov45_0222EDF0
	.public ov45_0222EE20
	.public ov45_0222EE80
	.public ov45_0222EEF0
	.public ov45_0222EF4C
	.public ov45_0222F484
	.public ov45_0222F4AC
	.public ov45_0222F848
	.public ov45_0222F878
	.public ov45_0222F9B8
	.public ov45_0222FA10
	.public ov45_02230144
	.public ov45_022302E4
	.public ov45_022303E4
	.public ov45_022303FC
	.public ov45_02230B64
	.public ov45_02230B8C
	.public ov45_02230BFC
	.public ov45_02230C40
	.public ov45_02230CD8
	.public ov45_02230D20
	.public ov45_02230D5C
	.public ov45_02230F94
	.public ov45_0222C388
	.public ov45_0222C3A8
	.public ov45_0222C3B0
	.public ov45_0222C408
	.public ov45_0222C480
	.public ov45_0222C4E4
	.public ov45_0222C4FC
	.public ov45_0222C514
	.public ov45_0222C54C
	.public ov45_0222C580
	.public ov45_0222C5B4
	.public ov45_0222C5E8
	.public ov45_0222C658
	.public ov45_0222C688
	.public ov45_0222C73C
	.public ov45_0222C79C
	.public ov45_0222C800
	.public ov45_0222C828
	.public ov45_0222C83C
	.public ov45_0222C858
	.public ov45_0222C88C
	.public ov45_0222C8AC
	.public ov45_0222C8C8
	.public ov45_0222C900
	.public ov45_0222C944
	.public ov45_0222C95C
	.public ov45_0222C978
	.public ov45_0222C994
	.public ov45_0222C9A0
	.public ov45_0222C9D0
	.public ov45_0222C9EC
	.public ov45_0222CA7C
	.public ov45_0222CA8C
	.public ov45_0222CAA0
	.public ov45_0222CB3C
	.public ov45_0222CB40
	.public ov45_0222CB44
	.public ov45_0222CB74
	.public ov45_0222CBD0
	.public ov45_0222CC50
	.public ov45_0222CC7C
	.public ov45_0222CCDC
	.public ov45_0222CCE4
	.public ov45_0222CD04
	.public ov45_0222CD1C
	.public ov45_0222CD68
	.public ov45_0222CD84
	.public ov45_0222CD90
	.public ov45_0222CDC0
	.public ov45_0222CF00
	.public ov45_0222CF24
	.public ov45_0222CF40
	.public ov45_0222CF68
	.public ov45_0222CFF4
	.public ov45_0222D01C
	.public ov45_0222D028
	.public ov45_0222D054
	.public ov45_0222D078
	.public ov45_0222D0BC
	.public ov45_0222D0C8
	.public ov45_0222D0D8
	.public ov45_0222D0FC
	.public ov45_0222D130
	.public ov45_0222D13C
	.public ov45_0222D14C
	.public ov45_0222D164
	.public ov45_0222D19C
	.public ov45_0222D1B0
	.public ov45_0222D1DC
	.public ov45_0222D20C
	.public ov45_0222D23C
	.public ov45_0222D250
	.public ov45_0222D27C
	.public ov45_0222D2AC
	.public ov45_0222D2E4
	.public ov45_0222D2F8
	.public ov45_0222D324
	.public ov45_0222D354
	.public ov45_0222D380
	.public ov45_0222D38C
	.public ov45_0222D3B0
	.public ov45_0222D3C4
	.public ov45_0222D3D8
	.public ov45_0222D410
	.public ov45_0222D41C
	.public ov45_0222D428
	.public ov45_0222D448
	.public ov45_0222D44C
	.public ov45_0222D484
	.public ov45_0222D4C0
	.public ov45_0222D4CC
	.public ov45_0222D4DC
	.public ov45_0222D500
	.public ov45_0222D638
	.public ov45_0222D79C
	.public ov45_0222D860
	.public ov45_0222D890
	.public ov45_0222D8A4
	.public ov45_0222D8BC
	.public ov45_0222D8C8
	.public ov45_0222D8D4
	.public ov45_0222D8F0
	.public ov45_0222D940
	.public ov45_0222D990
	.public ov45_0222D9EC
	.public ov45_0222DA80
	.public ov45_0222DAE0
	.public ov45_0222DB3C
	.public ov45_0222DB98
	.public ov45_0222DC08
	.public ov45_0222DC64
	.public ov45_0222E14C
	.public ov45_0222E1A0
	.public ov45_0222E200
	.public ov45_0222E33C
	.public ov45_0222E39C
	.public ov45_0222E414
	.public ov45_0222E484
	.public ov45_0222E4A8
	.public ov45_0222E540
	.public ov45_0222E550
	.public ov45_0222E560
	.public ov45_0222E574
	.public ov45_0222E584
	.public ov45_0222E598
	.public ov45_0222E59C
	.public ov45_0222E5A0
	.public ov45_0222E5D4
	.public ov45_0222E688
	.public ov45_0222A0F0
	.public ov45_0222A15C
	.public ov45_0222A1F8
	.public ov45_0222B2B4
	.public ov45_0222B470
	.public ov45_0222B530
	.public ov45_0222B5A0
	.public ov45_0222B75C
	.public ov45_0222B8A0
	.public ov45_0222BC3C
	.public ov45_0222BCC8
	.public ov45_0222BD30
	.public ov45_0222BD40
	.public ov45_0222BE9C
	.public ov45_0222BF18
	.public ov45_0222BF98
	.public ov45_0222C0CC
	.public ov45_0222C130
	.public ov45_0222C1EC
	.public ov45_0222C2A8
	.public ov45_0222C36C
	.public ov45_02229FE0
	.public ov45_02229FF4
	.data

	.data

	.global _02254A28
_02254A28:
	.global hgasset_asm_overlay_45_thumb_s__02254A28
	.set hgasset_asm_overlay_45_thumb_s__02254A28, _02254A28
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00
	.byte 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00, 0, 0x00

	.global ov45_02254A3C
ov45_02254A3C:
	.global hgasset_asm_overlay_45_thumb_s_ov45_02254A3C
	.set hgasset_asm_overlay_45_thumb_s_ov45_02254A3C, ov45_02254A3C ; 0x02254A3C
	.byte 0x00, 0x00, 0x00, 0x00
	.byte 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00
	.byte 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00

	.data
	.balign 4, 0

	.global _02254E20
_02254E20:
	.word ov45_0222CF24
	.word ov45_0222D01C
	.word ov45_0222D0BC
	.word ov45_0222D380
	.word ov45_0222D380
	.word ov45_0222D130
	.word ov45_0222D19C
	.word ov45_0222D23C
	.word ov45_0222D2E4
	.word ov45_0222D410
	.word ov45_0222D410
	.word ov45_0222D4C0
	.word ov45_0222D4C0

	.global ov45_02254E54
ov45_02254E54: ; 0x02254E54
	.word ov45_0222CF40
	.word ov45_0222D028
	.word ov45_0222D0C8
	.word ov45_0222D3B0
	.word ov45_0222D3C4
	.word ov45_0222D13C
	.word ov45_0222D1B0
	.word ov45_0222D250
	.word ov45_0222D2F8
	.word ov45_0222D41C
	.word ov45_0222D428
	.word ov45_0222D4CC
	.word ov45_0222D4CC

	.global ov45_02254E88
ov45_02254E88: ; 0x02254E88
	.word ov45_0222CF00
	.word ov45_0222CFF4
	.word ov45_0222D078
	.word ov45_0222D354
	.word ov45_0222D354
	.word ov45_0222D0FC
	.word ov45_0222D164
	.word ov45_0222D20C
	.word ov45_0222D2AC
	.word ov45_0222D3D8
	.word ov45_0222D3D8
	.word ov45_0222D44C
	.word ov45_0222D484

	.global ov45_02254EBC
ov45_02254EBC: ; 0x02254EBC
	.word ov45_0222CF68
	.word ov45_0222D054
	.word ov45_0222D0D8
	.word ov45_0222D38C
	.word ov45_0222D38C
	.word ov45_0222D14C
	.word ov45_0222D1DC
	.word ov45_0222D27C
	.word ov45_0222D324
	.word ov45_0222D448
	.word ov45_0222D448
	.word ov45_0222D4DC
	.word ov45_0222D4DC

	.global ov45_02254EF0
ov45_02254EF0: ; 0x02254EF0
	.word ov45_02254EF4

	.balign 4, 0
ov45_02254EF4:
	.asciz "b_lby_wlddata"

	.balign 4, 0
	.global ov45_02254F04
ov45_02254F04: ; 0x02254F04
	.asciz "pokemonplatds"

	.balign 4, 0
	.bss

	.global _022577C0
_022577C0:
	.space 0x4
