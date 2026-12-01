#include "global.h"
#include "overlay_108_safari_decoration_app.h"

#include "overlay_108_021E8850.h"
#include "system.h"
#include "unk_020210A0.h"

void ov108_021E9D30(SafariDecorationApp *);

u32 ov108_021E929C(SafariDecorationApp *param_1) {
    switch (param_1->initState) {
    case 0:
        ov108_021E9850(param_1);
        ov108_021E9A60(param_1);
        ov108_021E9C14(param_1);
        ov108_021E9C3C(param_1);
        ov108_021E9D30(param_1);
        ov108_021E9E10(param_1);
        ov108_021E9EB8(param_1);
        break;
    case 1:
        ov108_021EA50C(param_1);
        Main_SetVBlankIntrCB(ov108_021E979C, param_1);
        EnableTouchPad();
        InitializeTouchPad(4);
        param_1->initState = 0;
        return 1;
    }
    param_1->initState = param_1->initState + 1;
    return 0;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "bg_window.h"
#include "yes_no_prompt.h"

extern const WindowTemplate ov108_021EAC18[6];

void ov108_021E9D30(SafariDecorationApp *app) {
    int i;
    u16 baseTile;

    for (i = 0; i < 6; i++) {
        AddWindow(app->bgConfig, &app->windows[i], &ov108_021EAC18[i]);
        FillWindowPixelBuffer(&app->windows[i], 0);
    }
    baseTile = 0x2E2;
    for (i = 0; i < 6; i++) {
        AddWindowParameterized(app->bgConfig, &app->windows[6 + i], 5, (i % 2) * 16 + 1, (i / 2) * 5 + 6, 14, 2, 4, baseTile);
        baseTile -= 0x1C;
    }
    app->yesNoPrompt = YesNoPrompt_Create(app->heapID);
}
#endif
