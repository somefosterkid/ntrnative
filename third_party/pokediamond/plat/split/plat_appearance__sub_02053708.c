#include "appearance.h"

#include <nitro.h>
#include <string.h>

#include "generated/trainer_classes.h"

#include "graphics.h"
#include "heap.h"
#include "string_template.h"

typedef struct Appearance {
    int index;
    int class1;
    int class2;
} Appearance;

extern const Appearance sTrainerAppearances[APPEARANCES_COUNT * 2];

extern const int sAppearanceShuffleTable[APPEARANCES_COUNT][VARIANTS_COUNT];

void Appearance_LoadVariants(u32 trainerId, int trainerGender, StringTemplate *stringTemplate);

int Appearance_CalculateFromTrainerInfo(u32 trainerId, int trainerGender, u32 variant);

enum TrainerAppearance GetAppearanceIndex(int gender, int appearance);

enum TrainerAppearance Appearance_GetIndex(int gender, int appearance);

int Appearance_GetData(int gender, int appearance, enum AppearanceDataParam param);

u16 *sub_0205CA4C(enum HeapID heapID)
{
    u8 *v0, *v1;
    NNSG2dPaletteData *v2, *v3;
    u16 *v4, *v5;
    int v6;

    v0 = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__RECORD, 7, &v2, heapID);
    v4 = Heap_Alloc(heapID, 16 * 18 * 2);
    v5 = (u16 *)v2->pRawData;

    for (v6 = 0; v6 < 16 * 16; v6++) {
        v4[v6] = v5[v6];
    }

    Heap_Free(v0);

    return v4;
}
