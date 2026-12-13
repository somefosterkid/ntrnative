#include "ov06_area_light_cycle.h"

#include "global.h"

extern const AreaLightTemplate ov06_0224F248[3];

void ov06_0223B744(AreaLightCycle *cycle) {
    cycle->templates = ov06_0224F248;
    cycle->count = 3;
    cycle->frame = 0;
    cycle->index = 0;
    cycle->state = 1;
    ov05_021DB52C(cycle->fieldSystem->areaLightMan, FALSE);
}

void ov06_0223B768(AreaLightCycle *cycle) {
    switch (cycle->state) {
    case 0:
        break;
    case 1:
        cycle->frame++;
        if (cycle->templates[cycle->index].endTime <= cycle->frame) {
            if (cycle->index + 1 >= cycle->count) {
                cycle->state++;
            } else {
                cycle->index++;
                AreaLightTemplate_ApplyToModelAttributes(&cycle->templates[cycle->index], cycle->fieldSystem->areaModelAttrs);
            }
        }
        break;
    case 2:
        break;
    case 3:
        cycle->frame--;
        if (cycle->index != 0) {
            if (cycle->templates[cycle->index - 1].endTime > cycle->frame) {
                cycle->index--;
                AreaLightTemplate_ApplyToModelAttributes(&cycle->templates[cycle->index], cycle->fieldSystem->areaModelAttrs);
            }
        } else if (cycle->frame == 0) {
            ov05_021DB52C(cycle->fieldSystem->areaLightMan, TRUE);
            cycle->state++;
        }
        break;
    case 4:
        break;
    }
}

int ov06_0223B810(AreaLightCycle *cycle) {
    return cycle->state;
}
