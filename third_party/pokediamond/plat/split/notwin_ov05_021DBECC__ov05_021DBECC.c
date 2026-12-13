#include <nitro.h>

#include "game_overlay.h"

FS_EXTERN_OVERLAY(overlay51);

typedef struct UnkStruct_ov05_021DBECC {
    u8 unk_00[0x80];
    void *unk_80;
} UnkStruct_ov05_021DBECC;

void *ov51_02254A68(UnkStruct_ov05_021DBECC *param0);
void ov51_02254AB8(void *param0);

void ov05_021DBECC(UnkStruct_ov05_021DBECC *param0)
{
    ov51_02254AB8(param0->unk_80);
    Overlay_UnloadByID(FS_OVERLAY_ID(overlay51));
}
