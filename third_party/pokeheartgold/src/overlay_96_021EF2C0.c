#include "global.h"

// PC form: on the DS this function is still asm (asm/overlay_96_021EF2C0.s, same 0x48 allocation); the C form sizes the
// block with sizeof(UnkStruct_ov96_021EF610), which holds pointers.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "gf_gfx_planes.h"
#include "heap.h"
#include "filesystem.h"
#include "poke_overlay.h"
#include "sprite_system.h"
#include "system.h"
#include "unk_0200FA24.h"
#include "unk_0203A3B0.h"
#include "overlay_96_unk_struct_ov96_021_ef610.h"

FS_EXTERN_OVERLAY(OVY_98);

void ov96_021EF260(void);
u8 ov96_021EF2A0(PokeathlonCourseData *data);
BOOL ov96_021EF2AC(PokeathlonCourseData *data);
void ov96_021EF23C(void *param0);
void ov96_021EF2C0(PokeathlonCourseData *data);

void ov96_021EF2C0(PokeathlonCourseData *data) {
    UnkStruct_ov96_021EF610 *work;
    s32 heapId;

    PokeathlonCourse_GetHeapAllocPtr4(data);
    Heap_Create((enum HeapID)0x5c, (enum HeapID)0x88, 0x40000);
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_98), (PMOverlayLoadType)2);
    heapId = 0x88;
    Main_SetVBlankIntrCB(NULL, NULL);
    Main_SetHBlankIntrCB(NULL, NULL);
    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
    ov96_021EF260();
    work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(UnkStruct_ov96_021EF610));
    MI_CpuFill8(work, 0, sizeof(UnkStruct_ov96_021EF610));
    work->unk_8 = NARC_New(NARC_a_2_1_9, (enum HeapID)heapId);
    work->unk_4 = BgConfig_Alloc((enum HeapID)heapId);
    work->unk_20 = ov96_021EF2A0(data);
    work->unk_22 = PokeathlonCourse_GetCurrentParticipantIndex(data);
    if (PokeathlonCourse_GetMode(data) == 1) {
        work->unk_24 = 1;
    } else {
        work->unk_24 = 0;
    }
    work->data = data;
    work->unk_C = (enum HeapID)0x88;
    Main_SetVBlankIntrCB(ov96_021EF23C, work);
    gSystem.screensFlipped = 1;
    GfGfx_SwapDisplay();
    sub_0200FC20(0x7FFF);
    if (work->unk_24 != 0) {
        work->unk_28 = 0;
        return;
    }
    work->unk_28 = ov96_021EF2AC(data);
}
#endif
