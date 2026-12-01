#ifndef POKEHEARTGOLD_OVERLAY_102_APP_021EB1E0_H
#define POKEHEARTGOLD_OVERLAY_102_APP_021EB1E0_H

// Ov102App_021EB1E0: hk65 per-app struct: size from the asm (alloc / reach of the asm closure), embedded typed records at the shifts
// generic callees take them, pads elsewhere (split into fields where code accesses them).

#include "bg_window.h"
#include "gf_gfx_loader.h"
#include "overlay_102_unk_struct_ov20_021d3980.h"

typedef struct Ov102App_021EB1E0 {
    UnkStruct_ov20_021D3980 unk_0; // unk_0.unk_00: the view (Ov102App_021E937C)
    BgConfig *unk_10;
    struct MsgData *unk_14;
    struct String *unk_18[3];
    Window unk_24[3];
    void *unk_54;
    void *unk_58;
    struct NNSG2dScreenData *unk_5C;
    struct NNSG2dScreenData *unk_60;
    struct SysTask *unk_64;
} Ov102App_021EB1E0;

void ov102_021EB2EC(Ov102App_021EB1E0 *arg0, s32 arg1, s32 arg2);
void ov102_021EB3B4(Ov102App_021EB1E0 *arg0, s32 arg1);
void ov102_021EB664(Ov102App_021EB1E0 *arg0);
void ov102_021EB67C(Ov102App_021EB1E0 *arg0);

// The DS layout (ILP32): the checks run only under mwcc.
#ifdef __MWERKS__
typedef char Ov102App_021EB1E0_size_check[(sizeof(Ov102App_021EB1E0) == 0x68) ? 1 : -1];
typedef char Ov102App_021EB1E0_24_check[(offsetof(Ov102App_021EB1E0, unk_24) == 0x24) ? 1 : -1];
typedef char Ov102App_021EB1E0_54_check[(offsetof(Ov102App_021EB1E0, unk_54) == 0x54) ? 1 : -1];
#endif

#endif // POKEHEARTGOLD_OVERLAY_102_APP_021EB1E0_H
