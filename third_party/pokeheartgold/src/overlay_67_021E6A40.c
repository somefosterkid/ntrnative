#include "global.h"

#include "bg_window.h"
#include "overlay_67_app.h"
#include "sprite_system.h"

s32 ov67_021E6A40(Ov67App *app) {
    switch (app->unk_494.f2) {
    case 0:
        if (app->unk_494.f0_0 == 0) {
            ManagedSprite_SetPaletteOverride(app->sprites[app->unk_494.f0_1], app->unk_494.f1_0);
        } else {
            BgTilemapRectChangePalette(app->bgConfig, app->unk_494.f0_1, app->x, app->y, app->width, app->height, app->unk_494.f1_0);
            ScheduleBgTilemapBufferTransfer(app->bgConfig, app->unk_494.f0_1);
        }
        app->unk_494.f2++;
        break;
    case 1:
        app->unk_494.f3++;
        if (app->unk_494.f3 == 4) {
            if (app->unk_494.f0_0 == 0) {
                ManagedSprite_SetPaletteOverride(app->sprites[app->unk_494.f0_1], app->unk_494.f1_4);
            } else {
                BgTilemapRectChangePalette(app->bgConfig, app->unk_494.f0_1, app->x, app->y, app->width, app->height, app->unk_494.f1_4);
                ScheduleBgTilemapBufferTransfer(app->bgConfig, app->unk_494.f0_1);
            }
            app->unk_494.f3 = 0;
            app->unk_494.f2++;
        }
        break;
    case 2:
        app->unk_494.f3++;
        if (app->unk_494.f3 == 2) {
            return 0;
        }
        break;
    }
    return 1;
}
