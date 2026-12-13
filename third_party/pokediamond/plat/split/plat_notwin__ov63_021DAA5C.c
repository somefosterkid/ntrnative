/* ov63_021DAA5C: D/P game_opening sprite creation of the opening scene (no Platinum/HGSS twin) */
#include <nitro.h>

#include "notwin/ov63_game_opening_dp.h"

#include "sprite.h"
#include "sprite_resource.h"

void ov63_021DA670(int param0, UnkStruct_ov63_021DA6E8 *param1, int param2, AffineSpriteListTemplate *param3, SpriteResourcesHeader *param4);
void ov63_021DAC80(UnkStruct_ov63_021DA6E8 *param0, u32 param1);


void ov63_021DAA5C(UnkStruct_ov63_021DA6E8 *param0)
{
    SpriteResourcesHeader resourceHeader;
    AffineSpriteListTemplate spriteTemplate;
    int indices[6] = { 3, 4, 5, 6, 7, 8 };
    int x[6] = { 264, 288, 288, 200, 224, 224 };
    int y[6] = { 128, 112, 144, 224, 208, 240 };
    int i;

    ov63_021DA670(0, param0, 1, &spriteTemplate, &resourceHeader);
    spriteTemplate.position.x = FX32_CONST(80);
    spriteTemplate.position.y = FX32_CONST(112);
    param0->unk_18C[0] = SpriteList_AddAffine(&spriteTemplate);
    Sprite_SetAnimateFlag(param0->unk_18C[0], FALSE);
    Sprite_SetDrawFlag(param0->unk_18C[0], FALSE);

    ov63_021DA670(1, param0, 1, &spriteTemplate, &resourceHeader);
    spriteTemplate.position.x = FX32_CONST(80);
    spriteTemplate.position.y = FX32_CONST(112);
    param0->unk_18C[1] = SpriteList_AddAffine(&spriteTemplate);
    Sprite_SetAnimateFlag(param0->unk_18C[1], FALSE);
    Sprite_SetDrawFlag(param0->unk_18C[1], FALSE);

    ov63_021DAC80(param0, 3);

    ov63_021DA670(2, param0, 1, &spriteTemplate, &resourceHeader);
    spriteTemplate.position.x = FX32_CONST(320);
    spriteTemplate.position.y = FX32_CONST(112);
    param0->unk_18C[2] = SpriteList_AddAffine(&spriteTemplate);
    Sprite_SetAnimateFlag(param0->unk_18C[2], TRUE);
    Sprite_SetDrawFlag(param0->unk_18C[2], FALSE);

    for (i = 0; i < 6; i++) {
        ov63_021DA670(3, param0, 0, &spriteTemplate, &resourceHeader);
        spriteTemplate.position.x = x[i] * FX32_ONE;
        spriteTemplate.position.y = y[i] * FX32_ONE;
        param0->unk_18C[indices[i]] = SpriteList_AddAffine(&spriteTemplate);
        Sprite_SetAnimateFlag(param0->unk_18C[indices[i]], TRUE);
        Sprite_SetDrawFlag(param0->unk_18C[indices[i]], TRUE);
    }
}
