/* EndCreditsApp_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/end_credits/strings.h"
#include "nitro/gx/gx.h"
#include "nitro/pad/common/pad.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "system.h"

void ov84_021D87B0(EndCreditsStringsManager *manager, int arg1);
void ov84_021D881C(EndCreditsStringsManager *manager);

#include "../notwin/ov84_end_credits.h"

BOOL EndCreditsApp_Main(ApplicationManager *appMan, int *state)
{
    DpEndCreditsApp *app = ApplicationManager_Data(appMan);

    EndCreditsStrings_ScrollCredits(app->stringsTop, 1);
    app->unk_10 = EndCreditsStrings_ScrollCredits(app->stringsBottom, 1);

    switch (*state) {
    case 0:
        if (app->unk_1C == 0 && (gSystem.pressedKeys & PAD_BUTTON_START) && app->args->canSkip != 0) {
            StartScreenFade(0, 0, 0, 0, 16, 1, 75);
            app->unk_1C = 1;
            *state = 7;
            break;
        }

        if (ov84_021DA6F4[app->sceneIndex].unk_08(app->scene, &app->sceneState)) {
            app->sceneState = 0;
            *state = 1;
        }
        break;
    case 1:
        if (ov84_021DA6F4[app->sceneIndex].unk_0C(app->scene, &app->sceneState)) {
            app->sceneIndex++;

            if (app->sceneIndex < 7) {
                app->sceneState = 0;
                *state = 2;
            } else {
                *state = 4;
            }
        }
        break;
    case 2:
        app->scene = ov84_021DA6F4[app->sceneIndex].create(app, app->bgConfig);
        app->sceneState = 0;
        *state = 3;
        break;
    case 3:
        if (ov84_021DA6F4[app->sceneIndex].unk_04(app->scene, &app->sceneState)) {
            app->sceneState = 0;
            *state = 0;
        }
        break;
    case 4:
        if (app->unk_10 != 0) {
            *state = 5;
        }
        break;
    case 5:
        if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_BUTTON_START)) {
            StartScreenFade(0, 0, 0, 0, 8, 1, 75);
            *state = 6;
        }
        break;
    case 6:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    case 7:
        if (IsScreenFadeDone()) {
            app->sceneState = 0;
            *state = 8;
        }
        break;
    case 8:
        if (ov84_021DA6F4[app->sceneIndex].unk_0C(app->scene, &app->sceneState)) {
            ov84_021D87B0(app->stringsBottom, 1);
            ov84_021D881C(app->stringsTop);
            GX_SetVisibleWnd(GX_WNDMASK_NONE);
            GXS_SetVisibleWnd(GX_WNDMASK_NONE);
            StartScreenFade(0, 1, 1, 0, 32, 1, 75);
            *state = 10;
        }
        break;
    case 10:
        if (IsScreenFadeDone()) {
            *state = 5;
        }
        break;
    }

    return FALSE;
}
