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

const int sAppearanceShuffleTable[APPEARANCES_COUNT][VARIANTS_COUNT] = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 }
};

void Appearance_LoadVariants(u32 trainerId, int trainerGender, StringTemplate *stringTemplate);

int Appearance_CalculateFromTrainerInfo(u32 trainerId, int trainerGender, u32 variant);

enum TrainerAppearance GetAppearanceIndex(int gender, int appearance);

enum TrainerAppearance Appearance_GetIndex(int gender, int appearance);

int Appearance_GetData(int gender, int appearance, enum AppearanceDataParam param);

u16 *sub_0205CA4C(enum HeapID heapID);
