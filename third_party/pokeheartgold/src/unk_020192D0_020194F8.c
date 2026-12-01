#include "global.h"
#include "field_system_def.h"
#include "unk_struct_02017498.h"
#include "save.h"
#include "overlay_manager.h"

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);
void Heap_Free(void *ptr);
void sub_02034DE0(void);
void UnloadDwcOverlay(void);
void UnloadOVY38(void);

void sub_020194F8(UnkStruct_02017498 *param0);

void sub_020194F8(UnkStruct_02017498 *param0) {
    if (param0->unk_88 == 1) {
        NNS_FndDestroyExpHeap(param0->unk_1C);

        Heap_Free(param0->unk_18);
        UnloadOVY38();
        UnloadDwcOverlay();
        sub_02034DE0();

        param0->unk_88 = 0;
    }
}
