#include "global.h"

#include "bg_window.h"
#include "overlay_33_ov33work.h"

extern const Ov33Config ov33_0225DA50[2];

void ov33_0225D7D4(Ov33Work *param_1);

void ov33_0225D7D4(Ov33Work *param_1) {
    u32 i = 0;
    u32 count = param_1->count;
    const Ov33Config *config = &ov33_0225DA50[count - 1];

    for (; i < param_1->count; i++) {
        AddWindow(param_1->bgConfig, &param_1->windows[i], &config->windowTemplates[i]);
        FillWindowPixelBuffer(&param_1->windows[i], 0);
    }
}

void ov33_0225D820(Ov33Work *param_1);

void ov33_0225D820(Ov33Work *param_1) {
    u32 i;

    for (i = 0; i < param_1->count; i++) {
        RemoveWindow(&param_1->windows[i]);
    }
}
