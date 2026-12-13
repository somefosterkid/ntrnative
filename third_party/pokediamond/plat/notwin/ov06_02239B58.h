#ifndef DP_NOTWIN_OV06_02239B58_H
#define DP_NOTWIN_OV06_02239B58_H

#include "overlay006/struct_ov6_0223FDE4_decl.h"
#include "overlay006/struct_ov6_022401B8_decl.h"
#include "overlay006/struct_ov6_02240C44_decl.h"

#include "../notwin/ov06_02239D18.h"

typedef struct UnkStruct_ov06_02239B58 {
    int state;
    int counter;
    u8 unk_08[0x3C];
    UnkStruct_ov6_022401B8 *unk_44;
    UnkStruct_ov6_0223FDE4 *unk_48;
    void *unk_4C;
    UnkStruct_ov6_02240C44 *unk_50;
    UnkStruct_ov06_02239D18 unk_54;
    UnkStruct_ov06_02239E60 unk_68;
} UnkStruct_ov06_02239B58;

#endif /* DP_NOTWIN_OV06_02239B58_H */
