	.include "asm/macros.inc"
	.include "global.inc"

	.section .rodata

	.global cAdpcmIndexTable2
cAdpcmIndexTable2: ; 0x020FF5B8
	.byte 0xFF, 0x01, 0xFF, 0x01

	.global cAdpcmIndexTable3
cAdpcmIndexTable3: ; 0x020FF5BC
	.byte 0xFF, 0xFF, 0x01, 0x02, 0xFF, 0xFF, 0x01, 0x02

	.global cAdpcmIndexTable4
cAdpcmIndexTable4: ; 0x020FF5C4
	.byte 0xFF, 0xFF, 0xFF, 0xFF, 0x02, 0x04, 0x06, 0x08, 0xFF, 0xFF, 0xFF, 0xFF, 0x02, 0x04, 0x06, 0x08

	.global cAdpcmStepSizeTable
cAdpcmStepSizeTable: ; 0x020FF5D4
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0, 0, 0, 0, 0, 0, 0
	.short 0, 0x0000

	.global sCodecInfo
sCodecInfo: ; 0x020FF688
	.byte 0, 0x00
	.byte 0, 0x00
	.byte 0, 0
	.byte 0, 0
	.byte 0, 0

	.balign 4, 0
	.global UNK_020FF694
UNK_020FF694: ; 0x020FF694
	.byte 0x01, 0x00, 0x00
	.byte 0x01, 0x01, 0x00
	.byte 0x01, 0x01, 0x01
	.byte 0x01, 0x01, 0x02
	.byte 0x01, 0x02, 0x02
	.byte 0x02, 0x02, 0x02
	.byte 0x02, 0x02, 0x03

	.balign 4, 0
	.global sRequestEvent
sRequestEvent: ; 0x020FF6AC
	.byte 0, 0, 0, 0, 0x00, 0x00, 0x00, 0x00

	.global sResponseEvent
sResponseEvent: ; 0x020FF6B4
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00

	.global sRecvState
sRecvState: ; 0x020FF6BC
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0x00
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0

	.balign 4, 0
	.global sTransRecvState
sTransRecvState: ; 0x020FF700
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0x00
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0

	.balign 4, 0
	.global sSendState
sSendState: ; 0x020FF744
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0x00
	.byte 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0

	.balign 4, 0
	.global sTransSendState
sTransSendState: ; 0x020FF788
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0, 0, 0, 0
	.byte 0, 0, 0, 0, 0, 0, 0x00, 0x00, 0x00, 0, 0x00
	.byte 0, 0, 0, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0

	.section .data

	.global sEnableVAD
sEnableVAD: ; 0x0210646C
	.word 1

	.global UNK_02106470
UNK_02106470: ; 0x02106470
	.word 0x0000003F
	.word 0x0000007F
	.word 0x000000FF
	.word 0x000001FF
	.word 0x000003FF
	.word 0x000007FF
	.word 0x00000FFF
	.word 0x00001FFF

	.global sTransceiverLimit
sTransceiverLimit: ; 0x02106490
	; u64
	.word 15709687, 0

	.global sVADInfo
sVADInfo: ; 0x02106498
	.word 0x00000000, 0x00000000, 0x0000000F, 0x000003FC

	.global sImpulseResponse
sImpulseResponse: ; 0x021064A8
	.short 0xE9FB, 0x403D, 0xC7BC, 0x2CD1, 0xD02A, 0x037C, 0x08F0, 0xF593

	.bss

	.global UNK_021CA8B0
UNK_021CA8B0: ; 0x021CA8B0
	.space 0x4

	.global sBitmap
sBitmap: ; 0x021CA8B4
	.space 0x4

	.global sChangeVAD
sChangeVAD: ; 0x021CA8B8
	.space 0x4

	.global UNK_021CA8BC
UNK_021CA8BC: ; 0x021CA8BC
	.space 0x4

	.global UNK_021CA8C0
UNK_021CA8C0: ; 0x021CA8C0
	.space 0x4

	.global UNK_021CA8C4
UNK_021CA8C4: ; 0x021CA8C4
	.space 0x4

	.global UNK_021CA8C8
UNK_021CA8C8: ; 0x021CA8C8
	.space 0x4

	.global UNK_021CA8CC
UNK_021CA8CC: ; 0x021CA8CC
	.space 0x4

	.global sNumStream
sNumStream: ; 0x021CA8D0
	.space 0x4

	.global UNK_021CA8D4
UNK_021CA8D4: ; 0x021CA8D4
	.space 0x4

	.global UNK_021CA8D8
UNK_021CA8D8: ; 0x021CA8D8
	.space 0x4

	.global UNK_021CA8DC
UNK_021CA8DC: ; 0x021CA8DC
	.space 0xc

	.global sStream
sStream: ; 0x021CA8E8
	.space 0x1bc

	.global UNK_021CAAA4
UNK_021CAAA4: ; 0x021CAAA4
	.space 0x45c

	.global UNK_021CAF00
UNK_021CAF00: ; 0x021CAF00
	.space 0x8d8

	.global UNK_021CB7D8
UNK_021CB7D8: ; 0x021CB7D8
	.space 0x4

	.global UNK_021CB7DC
UNK_021CB7DC: ; 0x021CB7DC
	.space 0x4

	.global data_ov013_021b4ba0
data_ov013_021b4ba0: ; 0x021CB7E0
	.space 0xc

	.global UNK_021CB7EC
UNK_021CB7EC: ; 0x021CB7EC
	.space 0x4

	.global UNK_021CB7F0
UNK_021CB7F0: ; 0x021CB7F0
	.space 0xc

	.global sCount
sCount: ; 0x021CB7FC
	.space 0xc

	.global UNK_021CB808
UNK_021CB808: ; 0x021CB808
	.space 0xc

	.global sNumOfNotifyAID
sNumOfNotifyAID: ; 0x021CB814
	.space 0x4

	.global sNotifyAID
sNotifyAID: ; 0x021CB818
	.space 0x4

	.global sTransTalkTime
sTransTalkTime: ; 0x021CB81C
	.space 0x8

	.global UNK_021CB824
UNK_021CB824: ; 0x021CB824
	.space 0x14

	.global UNK_021CB838
UNK_021CB838: ; 0x021CB838
	.space 0x18

	.global UNK_021CB850
UNK_021CB850: ; 0x021CB850
	.space 0x18

	.global UNK_021CB868
UNK_021CB868: ; 0x021CB868
	.space 0x4

	.global sFreeBuffer
sFreeBuffer: ; 0x021CB86C
	.space 0x4

	.global sBuffer
sBuffer: ; 0x021CB870
	.space 0x4

	.global sNoiseThreshold
sNoiseThreshold: ; 0x021CB874
	.space 0x4

	.global sIndex
sIndex: ; 0x021CB878
	.space 0x4

	.global sLostCount
sLostCount: ; 0x021CB87C
	.space 0x4

	.global E2scales
E2scales: ; 0x021CB880
	.space 0x10

	.global UNK_021CB890
UNK_021CB890: ; 0x021CB890
	.space 0x4

	.global sCounterIn
sCounterIn: ; 0x021CB894
	.space 0x4

	.global sCounterOut
sCounterOut: ; 0x021CB898
	.space 0x4

	.global UNK_021CB89C
UNK_021CB89C: ; 0x021CB89C
	.space 0x4

	.global UNK_021CB8A0
UNK_021CB8A0: ; 0x021CB8A0
	.space 0x4

	.global sH
sH: ; 0x021CB8A4
	.space 0x18

	.global sTap
sTap: ; 0x021CB8BC
	.space 0x18

	.global UNK_021CB8D4
UNK_021CB8D4: ; 0x021CB8D4
	.space 0x440

	.global sDelayLine
sDelayLine: ; 0x021CBD14
	.space 0x1000

	.global UNK_021CCD14
UNK_021CCD14: ; 0x021CCD14
	.space 0x4

	.global sRecvPerFrame
sRecvPerFrame: ; 0x021CCD18
	.space 0x4

	.global initialized
initialized: ; 0x021CCD1C
	.space 0x4

	.global __vct
__vct: ; 0x021CCD20
	.space 0x18

