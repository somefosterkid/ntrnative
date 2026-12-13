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

int Appearance_GetData(int gender, int appearance, enum AppearanceDataParam param)
{
    enum TrainerAppearance appearanceIndex = GetAppearanceIndex(gender, appearance);

    switch (param) {
    case APPEARANCE_DATA_INDEX:
        return appearanceIndex;
    case APPEARANCE_DATA_TRAINER_CLASS_1:
        return sTrainerAppearances[appearanceIndex].class1;
    case APPEARANCE_DATA_TRAINER_CLASS_2:
        return sTrainerAppearances[appearanceIndex].class2;
    default:
        GF_ASSERT(FALSE);
        return 0;
    }
}

u16 *sub_0205CA4C(enum HeapID heapID);
