#ifndef POKEDIAMOND_UNK_020051F4_H
#define POKEDIAMOND_UNK_020051F4_H

#include "global.h"

#include "heap.h"
#include "unk_0200CA44.h"

u32 Sound_PlayBasicBGM(u16 param0);
u32 Sound_PlayBGM(u16 param0);
void sub_0200526C(u16 param0, int playerNo);
u32 sub_02005288(u16 param0, u32 param1, int playerNo);
u32 sub_020052B8(u16 param0, u32 param1, int playerNo);
u32 sub_02005308(u32 param0, u16 param1);
void Sound_StopBGM(u16 param0, u32 param1);
void sub_02005374();
void Sound_FadeInBGM(s32 param0, u32 param1, u32 param2);
void GF_SndStartFadeOutBGM(u16 param0, u16 param1);
u16 GF_SndGetFadeTimer();
u16 sub_02005410(u16 param0);
void Sound_StopWaveOutAndSequences();
void sub_02005454();
u32 sub_020054A8(u16 param0, u32 param1);
u32 PlaySE(u16 param0);
void sub_020054F0(u32 param0, u32 param1);
void sub_020054F8(s32 param0, u32 param1);
u16 Sound_IsEffectPlaying(u16 param0);
BOOL Sound_IsAnyEffectPlaying();
void Sound_PanEffect(u16 param0, u32 param1, u32 param2);
void Sound_PanAllEffects(u32 param0);
u32 sub_02005578(u16 species);
void Sound_StopPokemonCries(u32 param0);
BOOL Sound_IsPokemonCryPlaying();
u32 sub_020056AC(u32 param0, u16 param1, s32 param2, s32 param3, enum HeapID heapID);
void sub_02005AC8(u32 param0, int playerNo, s32 param2);
void sub_02005AE0(u32 param0, enum HeapID heapID);
void sub_02005B2C(SysTask *param0, s32 *param1);
void sub_02005BA0();
u32 sub_02005BC8(u16 param0, s32 param1);
void sub_02005BF8(u32 param0, s32 param1, s32 param2, s32 param3, enum HeapID heapID);
u32 PlaySound(u16 param0);
BOOL sub_02005C74();
void sub_02005CA0(u32 param0);
BOOL Sound_IsBGMPausedByFanfare();
void sub_02005CEC(u16 param0);

#endif // POKEDIAMOND_UNK_020051F4_H
