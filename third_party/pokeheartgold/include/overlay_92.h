#ifndef POKEHEARTGOLD_OVERLAY_92_H
#define POKEHEARTGOLD_OVERLAY_92_H

#include "global.h"
#include "bg_window.h"
#include "pm_string.h"
#include "sys_task.h"

void ov92_0225C540(int param0, int param1, void *param2, void *param3);
void ov92_0225C558(int param0, int param1, void *param2, void *param3);
void ov92_0225C564(int param0, int param1, void *param2, void *param3);
void ov92_0225C578(int param0, int param1, void *param2, void *param3);
void ov92_0225C584(void);

int ov92_0225C58C(void);
int ov92_0225C590(void);

int ov92_0225C594(void);
int ov92_0225C598(void);

void ov92_0225C5A8(void *arg0);

void ov92_0225D894(void *param0);

struct NARC;
struct UnkStruct_ov116_0226501C;
struct UnkStruct_ov116_022649E4;
struct UnkStruct_ov116_02262A8C;
void ov92_0225D9A8(struct UnkStruct_ov116_0226501C *arg0, struct NARC *arg1, int arg2);
void ov92_0225D9B4(struct UnkStruct_ov116_0226501C *param0, int param1);
void ov92_0225DA2C(struct UnkStruct_ov116_0226501C *param0);
BOOL ov92_02260428(struct UnkStruct_ov116_0226501C *param0, int param1, int param2, int param3, int param4, f32 param5, BOOL param6);

int ov92_0225E188(Window *param0, String *param1);


struct UnkStruct_ov116_02262A8C *ov92_0225EB88(int arg0, u32 arg1, struct UnkStruct_ov116_022649E4 *arg2);

void ov92_02261448(SysTask *param0, void *param1);

void ov92_02261BA0(SysTask *param0, void *param1);

void ov92_02263824(void *arg0, MtxFx43 *arg1);

#endif // POKEHEARTGOLD_OVERLAY_92_H
