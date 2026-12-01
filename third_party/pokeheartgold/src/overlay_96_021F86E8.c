#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "heap.h"
#include "overlay_96_scene.h"
#include "unk_02013534.h"

Ov96Scene *ov96_021F86E8(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *course);

Ov96Scene *ov96_021F86E8(enum HeapID heapID, BgConfig *bgConfig, PokeathlonCourseData *course) {
    s32 i;
    Ov96Scene *scene;

    scene = Heap_Alloc(heapID, sizeof(Ov96Scene));
    MI_CpuFill8(scene, 0U, sizeof(Ov96Scene));
    scene->heapID = heapID;
    scene->fontSystem = FontSystem_NewInit(0xA, heapID);
    scene->bgConfig = bgConfig;
    scene->course = course;
    for (i = 0; i < 5; i++) {
        scene->plates[i].unk_34 = i;
    }
    return scene;
}
