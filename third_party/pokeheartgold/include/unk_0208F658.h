#ifndef POKEHEARTGOLD_UNK_0208F658_H
#define POKEHEARTGOLD_UNK_0208F658_H

#include "global.h"
#include "save_palpad.h"

void sub_0208F658(void *fieldSystem);

s32 sub_0208F66C(u32 param_1);

struct FieldSystem;
void sub_0208F680(s32 senderNetId, s32 unused, void *data, struct FieldSystem *fieldSystemPtr);

void sub_0208F6F4(u32 param_1, u32 param_2, u8 *param_3, struct FieldSystem *fieldSystem);
void sub_0208F714(s32 param_1, u32 param_2, u8 *param_3, struct FieldSystem *fieldSystem);
void sub_0208F724(void);
void sub_0208F728(void);

void sub_0208F72C(s32 arg0, s32 arg1, s32 arg2, struct FieldSystem *arg3);

void sub_0208F738(void);
void sub_0208F73C(u32 param_1, u32 param_2, u8 *param_3, struct FieldSystem *param_4);
void sub_0208F74C(int senderNetId, int unused, void *data, void *fieldSystemPtr);
void sub_0208F77C(u32 param_1, u32 param_2, SavePalPad *param_3, struct FieldSystem *param_4);
void sub_0208F7A8(u32 param_1, u32 param_2, void *param_3, struct FieldSystem *param_4);

struct TradeRoom;
void sub_0208F7E0(struct FieldSystem *arg0, struct TradeRoom *arg1);
s32 sub_0208F7E8(void);
s32 sub_0208F7F0(void);
s32 sub_0208F7F4(void);
s32 sub_0208F7F8(void);
u8 *sub_0208F800(s32 arg0, struct FieldSystem *arg1);

#endif // POKEHEARTGOLD_UNK_0208F658_H
