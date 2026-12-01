#ifndef POKEHEARTGOLD_OVERLAY_93_THUMB_1_H
#define POKEHEARTGOLD_OVERLAY_93_THUMB_1_H

#include "global.h"
#include "gf_3d_vramman.h"
#include "overlay_manager.h"
#include "constants/heap.h"
#include "filesystem.h"
#include "sys_task.h"
struct UnkStruct_ov117_02261280_t;

s32 ov93_0225C540(OverlayManager *arg0, int *);

s32 ov93_0225C6C0(OverlayManager *arg0, int *);

GF3DVramMan *ov93_0225CF14(enum HeapID arg0);

void ov93_0225D380(struct UnkStruct_ov117_02261280_t *arg0);

u32 ov93_0225D744(u32 param0, BOOL param1);

u32 ov93_0225D768(u32 param0, BOOL param1);
void ov93_0225D78C(struct UnkStruct_ov117_02261280_t *arg0, NARC *arg1);

void ov93_0225DB2C(struct UnkStruct_ov117_02261280_t *arg0, NARC *arg1);
void ov93_0225DBC8(struct UnkStruct_ov117_02261280_t *arg0, NARC *arg1);

static inline void inline_ov61_0222C3B0_sub(SysTask *param0, void *param1);

void ov93_0225EAE0(struct UnkStruct_ov117_02261280_t *arg0, void *arg1, s32 arg2, s32 arg3);

#endif // POKEHEARTGOLD_OVERLAY_93_THUMB_1_H
