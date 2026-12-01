#include "global.h"

#include "error_handling.h"
#include "sprite.h"
#include "sprite_transfer.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "overlay_96_scene.h"

void ov96_021F8E94(Ov96PlateText *param_1);

void ov96_021F8918(Ov96NamePlate *param_1);

void ov96_021F8918(Ov96NamePlate *param_1) {
    if (param_1->active == 0) {
        GF_AssertFail();
    }
    param_1->active = 0;
    ov96_021F8E94(&param_1->name);
    ov96_021F8E94(&param_1->label);
    return;
}

void ov96_021F893C(Ov96NamePlate *param_1, s32 *param_2, s32 *param_3);

void ov96_021F893C(Ov96NamePlate *param_1, s32 *param_2, s32 *param_3) {
    *param_2 = param_1->x;
    *param_3 = param_1->y;
    return;
}

void ov96_021F8C88(s32 param_1, s32 param_2, Ov96NamePlate *param_3);

void ov96_021F8948(Ov96NamePlate *param_1, s32 param_2, s32 param_3);

void ov96_021F8948(Ov96NamePlate *param_1, s32 param_2, s32 param_3) {
    param_1->x = param_2;
    param_1->y = param_3;
    ov96_021F8C88(param_2, param_3, param_1);
    return;
}

void ov96_021F8CFC(s32 param_1, s32 param_2, Ov96NamePlate *param_3);

void ov96_021F895C(Ov96NamePlate *param_1, s32 param_2, s32 param_3);

void ov96_021F895C(Ov96NamePlate *param_1, s32 param_2, s32 param_3) {
    param_1->x = param_1->x + param_2;
    param_1->y = param_1->y + param_3;
    ov96_021F8CFC(param_2, param_3, param_1);
    return;
}

u16 ov96_021F8978(Ov96NamePlate *param_1);

u16 ov96_021F8978(Ov96NamePlate *param_1) {
    return param_1->pose;
}

void ov96_021F8980(Ov96Scene *scene);

void ov96_021F8980(Ov96Scene *scene) {
    GfGfxResType type;
#if !defined(SDK_PORT) && !defined(NONMATCHING)
    Ov96Scene *v0;
#endif

    scene->spriteList = G2dRenderer_Init(0x37, &scene->renderer, scene->heapID);
    type = GF_GFX_RES_TYPE_CHAR;
#if defined(SDK_PORT) || defined(NONMATCHING)
    do {
        scene->resMan[type] = Create2DGfxResObjMan(1, type, scene->heapID);
        type += 1;
    } while (type < 6);
#else
    v0 = scene;
    do {
        *(GF_2DGfxResMan **)((u8 *)v0 + 0x2A8) = Create2DGfxResObjMan(1, type, scene->heapID);
        v0 = (Ov96Scene *)((u8 *)v0 + 4);
        type += 1;
    } while (type < 6);
#endif
    scene->charRes = AddCharResObjFromNarc(scene->resMan[0], NARC_a_1_6_0, 9, 0, 0x67, 1, scene->heapID);
    scene->plttRes = AddPlttResObjFromNarc(scene->resMan[1], NARC_a_1_6_0, 6, 0, 0x67, 1, 6, scene->heapID);
    scene->cellRes = AddCellOrAnimResObjFromNarc(scene->resMan[2], NARC_a_1_6_0, 8, 0, 0x67, GF_GFX_RES_TYPE_CELL, scene->heapID);
    scene->animRes = AddCellOrAnimResObjFromNarc(scene->resMan[3], NARC_a_1_6_0, 7, 0, 0x67, GF_GFX_RES_TYPE_ANIM, scene->heapID);
    SpriteTransfer_CreateCharTransferTask_AllocAtEnd(scene->charRes);
    SpriteTransfer_CreateExtPlttTransferTask(scene->plttRes);
}

void ov96_021F8A50(Ov96Scene *scene);

void ov96_021F8A50(Ov96Scene *scene) {
    CreateSpriteResourcesHeader(&scene->header, 0x67, 0x67, 0x67, 0x67, -1, -1, 0, 0, scene->resMan[0], scene->resMan[1], scene->resMan[2], scene->resMan[3], NULL, NULL);
    return;
}

void ov96_021F8A98(SpriteTemplate *param_1, Ov96Scene *scene, u32 param_3, NNS_G2D_VRAM_TYPE param_4);

void ov96_021F8A98(SpriteTemplate *param_1, Ov96Scene *scene, u32 param_3, NNS_G2D_VRAM_TYPE param_4) {
    param_1->spriteList = scene->spriteList;
    param_1->header = &scene->header;
    param_1->position.x = 0;
    param_1->position.y = 0;
    param_1->position.z = 0;
    param_1->scale.x = 0x1000;
    param_1->scale.y = 0x1000;
    param_1->scale.z = 0x1000;
    param_1->rotation = 0;
    param_1->drawPriority = 2;
    param_1->whichScreen = param_4;
    param_1->heapID = scene->heapID;
    return;
}

Sprite *ov96_021F8ACC(SpriteTemplate *param_1, s32 param_2, u32 param_3);

Sprite *ov96_021F8ACC(SpriteTemplate *param_1, s32 param_2, u32 param_3) {
    Sprite *sprite;

    sprite = Sprite_CreateAffine(param_1);
    Sprite_SetAnimActiveFlag(sprite, 1);
    Sprite_SetAnimCtrlSeq(sprite, param_2);
    Sprite_SetDrawFlag(sprite, 0);
    Sprite_SetDrawPriority(sprite, param_3);
    return sprite;
}
