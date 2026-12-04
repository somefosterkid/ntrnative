#include "global.h"

#include "heap.h"
#include "poke_overlay.h"
#include "overlay_45.h"
#include "overlay_45_unk_struct_ov66_02230c90.h"
#include "overlay_91_unk_struct_ov66_02230dbc.h"

s32 ov45_0222CE94(void *);

void ov45_0222D23C(void **arg0);

void ov45_0222D23C(void **arg0) {
    ov45_0222CE94(*arg0);
    Heap_Free(*arg0);
}

s32 ov45_0222CDC4(void *, void **, s32 *);


FS_EXTERN_OVERLAY(OVY_90);

extern s32 ov45_02254BA4;

void ov45_0222D250(UnkStruct_ov66_02230C90 *arg0, void **arg1);

void ov45_0222D250(UnkStruct_ov66_02230C90 *arg0, void **arg1) {
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_90), OVY_LOAD_ASYNC);
    ov45_0222CEB0(*arg1, arg0->unk_3C, arg0->heapID);
    ov45_0222CDC4(arg0, arg1, &ov45_02254BA4);
}
