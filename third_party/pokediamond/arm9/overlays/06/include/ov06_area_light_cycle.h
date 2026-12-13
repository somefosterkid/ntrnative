#ifndef POKEDIAMOND_OVERLAY_06_AREA_LIGHT_CYCLE_H
#define POKEDIAMOND_OVERLAY_06_AREA_LIGHT_CYCLE_H

#include "global.h"

#include "field_system.h"
#include "heap.h"

/* Platinum overlay005/area_light.h AreaLightTemplate: one light/material preset, active until endTime */
typedef struct AreaLightTemplate {
    u32 endTime;
    u8 validLightsMask;
    GXRgb lightColors[4];
    VecFx16 lightVectors[4];
    GXRgb diffuseReflectColor;
    GXRgb ambientReflectColor;
    GXRgb specularReflectColor;
    GXRgb emissionColor;
} AreaLightTemplate;

/* D/P ov06 area light cycle (no Platinum twin): steps fieldSystem->areaModelAttrs through a template list */
typedef struct AreaLightCycle {
    FieldSystem *fieldSystem;
    const AreaLightTemplate *templates;
    u32 count;
    u32 frame;
    u32 index;
    int state;
} AreaLightCycle;

void AreaLightTemplate_ApplyToModelAttributes(const AreaLightTemplate *template, struct ModelAttributes *modelAttrs);
void ov05_021DB52C(struct AreaLightManager *areaLightMan, BOOL applyToAreaModelAttrs);

AreaLightCycle *ov06_0223B71C(enum HeapID heapID, FieldSystem *fieldSystem);
void ov06_0223B744(AreaLightCycle *cycle);
void ov06_0223B768(AreaLightCycle *cycle);
int ov06_0223B810(AreaLightCycle *cycle);

#endif // POKEDIAMOND_OVERLAY_06_AREA_LIGHT_CYCLE_H
