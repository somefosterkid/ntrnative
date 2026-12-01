#include "global.h"

// PC form: on the DS this function is still asm (asm/overlay_96_021EEFAC.s, same 0x10 allocation); the C form sizes the
// block with sizeof(Ov96App_021EEFAC), which holds pointers.
#if defined(SDK_PORT)
#include "pokeathlon/pokeathlon.h"

#include "constants/heap.h"

#include "gf_gfx_planes.h"
#include "heap.h"
#include "sprite_system.h"
#include "system.h"
#include "unk_0200FA24.h"
#include "unk_0203A3B0.h"
#include "overlay_96_app_021eefac.h"

void ov96_021EEEEC(void *data);
Ov96TextBox *ov96_021EE740(enum HeapID heapID);
void ov96_021EE75C(Ov96TextBox *arg0, BgConfig *arg1, s32 arg2, s32 arg3, SaveData *arg4);
void ov96_021EEECC(void);
void ov96_021EEF0C(BgConfig *bgConfig, enum HeapID heapID);
void ov96_021EEFAC(PokeathlonCourseData *data);

void ov96_021EEFAC(PokeathlonCourseData *data) {
    Ov96App_021EEFAC *work;

    Heap_Create(HEAP_ID_POKEATHLON, HEAP_ID_159, 0x40000);
    Main_SetVBlankIntrCB(NULL, NULL);
    Main_SetHBlankIntrCB(NULL, NULL);
    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xFFFFE0FF;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xFFFFE0FF;
    ov96_021EEECC();
    work = PokeathlonCourse_AllocPtr4FromHeap(data, sizeof(Ov96App_021EEFAC));
    MI_CpuFill8(work, 0, sizeof(Ov96App_021EEFAC));
    work->heapId = HEAP_ID_159;
    work->bgConfig = BgConfig_Alloc(HEAP_ID_159);
    ov96_021EEF0C(work->bgConfig, work->heapId);
    work->textBox = ov96_021EE740(work->heapId);
    ov96_021EE75C(work->textBox, work->bgConfig, 0, PokeathlonCourse_GetMode(data), PokeathlonCourse_GetSaveData(data));
    Main_SetVBlankIntrCB(ov96_021EEEEC, work);
    gSystem.screensFlipped = 0;
    GfGfx_SwapDisplay();
}
#endif
