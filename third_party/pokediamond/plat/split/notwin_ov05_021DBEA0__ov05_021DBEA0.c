#include <nitro.h>

#include "game_overlay.h"

FS_EXTERN_OVERLAY(overlay51);

typedef struct UnkStruct_ov05_021DBEA0 {
    u8 unk_00[0x80];
    void *unk_80;
} UnkStruct_ov05_021DBEA0;

void *ov51_02254A68(UnkStruct_ov05_021DBEA0 *param0);
void ov51_02254AB8(void *param0);

void ov05_021DBEA0(UnkStruct_ov05_021DBEA0 *param0)
{
    Overlay_LoadByID(FS_OVERLAY_ID(overlay51), OVERLAY_LOAD_ASYNC);
    param0->unk_80 = ov51_02254A68(param0);
}
