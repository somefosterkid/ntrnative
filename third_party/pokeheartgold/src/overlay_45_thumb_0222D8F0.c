#include "global.h"

#include "overlay_45_unk_struct_ov66_0223177_c_t.h"

void ov45_0222DE8C(UnkStruct_ov66_02231D38 *, u32, u32);

u16 ov45_0222DF38(const UnkStruct_ov66_02231D38 *, u32);

void ov45_0222D8F0(UnkStruct_ov66_0223177C_t *arg0, u32 arg1);

void *ov45_0222E04C(void *, u16);
s32 ov45_0222E0A4(u8 *, u8 *);
s32 ov45_0222E0E0(u8 *, s32, s32, s32, void *, void *, void *, void *, u16, u16, u16, u16, s32, s32, s32);
void ov45_0222D940(u8 *arg0, void *arg1);
void ov45_0222D990(u8 *arg0, void *arg1);

void ov45_0222D8F0(UnkStruct_ov66_0223177C_t *arg0, u32 arg1) {
    s32 i;
    u16 v2;

    i = 0;
    do {
        v2 = ov45_0222DF38(&arg0->unk_08, i);
        if (v2 & 2) {
            ov45_0222DE8C(&arg0->unk_08, i, v2 & (~2));
        }
        i++;
    } while (i < 0x14);
    ov45_0222DE8C(&arg0->unk_08, arg1, 2 | ov45_0222DF38(&arg0->unk_08, arg1));
}

void ov45_0222D940(u8 *arg0, void *arg1) {
    u8 *v0;

    v0 = ov45_0222E04C(arg0 + 0x5C, 8);
    if (v0 != 0) {
        ov45_0222E0E0(v0, 0, 0, 0, *(void **)arg1, *(void **)((u8 *)arg1 + 4), 0, 0, (s32) * (u16 *)((u8 *)arg1 + 8), (s32) * (u16 *)((u8 *)arg1 + 0xA), 0, 0, 0x258, 8, 0);
        ov45_0222E0A4(arg0 + 0x5C, v0);
    }
}

void ov45_0222D990(u8 *arg0, void *arg1) {
    u8 *v0;

    if ((u32) * (u32 *)((u8 *)arg1 + 0xC) < 0x1BU) {
        v0 = ov45_0222E04C(arg0 + 0x5C, 7);
        if (v0 != 0) {
            ov45_0222E0E0(v0, *(u32 *)((u8 *)arg1 + 0xC), 0, 0, *(void **)arg1, *(void **)((u8 *)arg1 + 4), 0, 0, (s32) * (u16 *)((u8 *)arg1 + 8), (s32) * (u16 *)((u8 *)arg1 + 0xA), 0, 0, 0x258, 7, 1);
            ov45_0222E0A4(arg0 + 0x5C, v0);
        }
    }
}
