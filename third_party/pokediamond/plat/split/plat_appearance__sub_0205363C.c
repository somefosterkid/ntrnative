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

void Appearance_LoadVariants(u32 trainerId, int trainerGender, StringTemplate *stringTemplate)
{
    int rnd = trainerId % APPEARANCES_COUNT;
    int variant;

    for (variant = 0; variant < VARIANTS_COUNT; variant++) {
        int appearanceIndex = sAppearanceShuffleTable[rnd][variant] + APPEARANCES_COUNT * trainerGender;
        StringTemplate_SetTrainerClassName(stringTemplate, variant, sTrainerAppearances[appearanceIndex].class1);
    }
}

int Appearance_CalculateFromTrainerInfo(u32 trainerId, int trainerGender, u32 variant)
{
    int rnd = trainerId % APPEARANCES_COUNT;
    int appearanceIndex = sAppearanceShuffleTable[rnd][variant] + APPEARANCES_COUNT * trainerGender;

    return sTrainerAppearances[appearanceIndex].index;
}

enum TrainerAppearance GetAppearanceIndex(int gender, int appearance)
{
    for (int i = 0; i < APPEARANCES_COUNT; i++) {
        if (sTrainerAppearances[i + gender * APPEARANCES_COUNT].index == appearance) {
            return i + gender * APPEARANCES_COUNT;
        }
    }

    return 0;
}

enum TrainerAppearance Appearance_GetIndex(int gender, int appearance)
{
    return GetAppearanceIndex(gender, appearance);
}

int Appearance_GetData(int gender, int appearance, enum AppearanceDataParam param);

u16 *sub_0205CA4C(enum HeapID heapID);
