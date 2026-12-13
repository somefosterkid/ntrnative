#include "overlay017/ov17_02241270.h"

#include <nitro.h>
#include <string.h>

#include "narc.h"
#include "sprite_system.h"

extern const SpriteTemplate Unk_ov17_0225364C;

extern const SpriteTemplate Unk_ov17_02253618;

extern const SpriteTemplate Unk_ov17_02253680;

void ov17_02241270(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

ManagedSprite *ov17_022412C0(SpriteSystem *param0, SpriteManager *param1, int param2)
{
    ManagedSprite *v0 = SpriteSystem_NewSprite(param0, param1, &Unk_ov17_0225364C);
    ManagedSprite_SetPositionXYWithSubscreenOffset(v0, (5 * 8) + (11 * 8) * param2, (0xc * 8) + 0 * param2, ((192 + 80) << FX32_SHIFT));
    Sprite_TickFrame(v0->sprite);

    return v0;
}

void ov17_022412F0(SpriteManager *param0)
{
    SpriteManager_UnloadCharObjById(param0, 33019);
    SpriteManager_UnloadCellObjById(param0, 33014);
    SpriteManager_UnloadAnimObjById(param0, 33014);
}

void ov17_02241314(ManagedSprite *param0)
{
    Sprite_DeleteAndFreeResources(param0);
}

void ov17_0224131C(SpriteSystem *param0, SpriteManager *param1, NARC *param2);

ManagedSprite *ov17_0224136C(SpriteSystem *param0, SpriteManager *param1, int param2, int param3, int param4);

void ov17_022413AC(ManagedSprite *param0);

void ov17_022413B4(SpriteManager *param0);
