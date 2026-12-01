#include "global.h"

#include "sprite.h"
#include "unk_02013534.h"
#include "overlay_96_name_plate.h"

void sub_02013728(TextOBJ *textObj);

void ov96_021F8CFC(s32 param_1, s32 param_2, Ov96NamePlate *param_3);

void ov96_021F8CFC(s32 param_1, s32 param_2, Ov96NamePlate *param_3) {
    VecFx32 *pVVar1;
    VecFx32 VStack_20;

    pVVar1 = Sprite_GetMatrixPtr(param_3->sprites[0]);
    VStack_20 = *pVVar1;
    VStack_20.x += param_1 * 0x1000;
    VStack_20.y += param_2 * 0x1000;
    Sprite_SetMatrix(param_3->sprites[0], &VStack_20);
    pVVar1 = Sprite_GetMatrixPtr(param_3->sprites[1]);
    VStack_20 = *pVVar1;
    VStack_20.x += param_1 * 0x1000;
    VStack_20.y += param_2 * 0x1000;
    Sprite_SetMatrix(param_3->sprites[1], &VStack_20);
    pVVar1 = Sprite_GetMatrixPtr(param_3->sprites[3]);
    VStack_20 = *pVVar1;
    VStack_20.x += param_1 * 0x1000;
    VStack_20.y += param_2 * 0x1000;
    Sprite_SetMatrix(param_3->sprites[3], &VStack_20);
    Sprite_SetMatrix(param_3->sprites[2], &VStack_20);
    sub_02013728(param_3->name.textObj);
    sub_02013728(param_3->label.textObj);
    return;
}
