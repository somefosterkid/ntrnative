#include "../notwin/ov84_end_credits.h"
#include "render_oam.h"

void ov84_021D7958(SysTask *task, void *data);

void ov84_021D7B54(DpEndCreditsApp *app)
{
    VecFx32 up;

    app->camera = Camera_Alloc(75);
    app->cameraTarget.x = 0;
    app->cameraTarget.y = 0;
    app->cameraTarget.z = 0;
    app->cameraAngle.x = 0;
    app->cameraAngle.y = 0;
    app->cameraAngle.z = 0;
    Camera_InitWithTarget(&app->cameraTarget, 0x12C000, &app->cameraAngle, 0xFA4, 0, TRUE, app->camera);
    up.x = 0;
    up.y = FX32_ONE;
    up.z = 0;
    Camera_SetUp(&up, app->camera);
    Camera_SetAsActive(app->camera);
    Camera_SetClipping(0, 0x3E8000, app->camera);
}

Sprite *ov84_021D8260(DpEndCreditsApp *app, const SpriteResourcesHeader *resources, int x, int y, u32 priority, enum NNS_G2D_VRAM_TYPE vramType, BOOL draw);
