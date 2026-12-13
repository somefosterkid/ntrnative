#include "overlay005/area_light.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"

#include "overlay005/model_attributes.h"

#include "ascii_util.h"
#include "graphics.h"
#include "heap.h"
#include "rtc.h"

#define AREA_LIGHT_FILE_COUNT 4
#define SCRATCH_BUFFER_SIZE   256
#define INVALID_LIGHT_COLOR   0xFFFF

void AreaLightManager_ApplyActiveTemplateToAreaModelAttrs(AreaLightManager *areaLightMan);
u32 AreaLightTemplate_New(u32 archiveID, AreaLightTemplate **templates);
void AreaLightTemplate_Free(AreaLightTemplate **template);
char *AreaLightTemplate_ParseLightAttrs(char *fileIter, GXRgb *lightColor, VecFx16 *lightVector);
char *AreaLightTemplate_ParseColor(char *fileIter, GXRgb *color);

AreaLightManager *AreaLightManager_New(ModelAttributes *areaModelAttrs, const u8 archiveID);

void AreaLightManager_Free(AreaLightManager **areaLightMan)
{
    GF_ASSERT(areaLightMan);

    AreaLightTemplate_Free(&(*areaLightMan)->templates);
    Heap_FreeExplicit(HEAP_ID_FIELD1, *areaLightMan);

    *areaLightMan = NULL;
}

void AreaLightManager_UpdateActiveTemplate(AreaLightManager *areaLightMan)
{
    GF_ASSERT(areaLightMan);

    int currentTime = GetSecondsSinceMidnight() / 2;

    if (areaLightMan->templateCount > 1) {
        int previousEndTime = areaLightMan->activeTemplateIndex - 1 >= 0
            ? areaLightMan->templates[areaLightMan->activeTemplateIndex - 1].endTime
            : 0;

        int activeEndTime = areaLightMan->templates[areaLightMan->activeTemplateIndex].endTime;

        if (currentTime >= activeEndTime || currentTime < previousEndTime) {
            areaLightMan->activeTemplateIndex++;

            if (areaLightMan->activeTemplateIndex >= areaLightMan->templateCount) {
                areaLightMan->activeTemplateIndex = 0;
            }

            if (areaLightMan->applyToAreaModelAttrs) {
                AreaLightManager_ApplyActiveTemplateToAreaModelAttrs(areaLightMan);
            }
        }
    }
}

void AreaLightTemplate_ApplyToModelAttributes(const AreaLightTemplate *template, ModelAttributes *modelAttrs);

void AreaLightManager_ApplyActiveTemplateToAreaModelAttrs(AreaLightManager *areaLightMan);

void AreaLight_UseGlobalModelAttributes(NNSG3dResMdl *model);

u32 AreaLightTemplate_New(u32 archiveID, AreaLightTemplate **templates);

void AreaLightTemplate_Free(AreaLightTemplate **template);

char *AreaLightTemplate_ParseLightAttrs(char *fileIter, GXRgb *lightColor, VecFx16 *lightVector);

char *AreaLightTemplate_ParseColor(char *fileIter, GXRgb *color);
