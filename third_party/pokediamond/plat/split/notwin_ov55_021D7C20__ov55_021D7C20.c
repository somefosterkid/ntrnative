/* ov55_021D7C20: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>
#include <nnsys.h>

#include "bg_window.h"
#include "gx_layers.h"
#include "message.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"
#include "trainer_info.h"

#include "../notwin/ov55_021D868C.h"

/* string_template.h pulls pokemon.h (species.h ALIGN_4 fails under these flags) */
void StringTemplate_SetPlayerName(struct StringTemplate *template, u32 idx, const TrainerInfo *playerInfo);
void StringTemplate_Format(const struct StringTemplate *template, String *dst, const String *fmtString);
TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData);

void ov55_021D80F0(Window *window, String *string, u32 param2, s32 param3, u32 color);

void ov55_021D7C20(UnkStruct_ov55_021D868C *param0)
{
    int i;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 126, 0, 32, 0, 126, 0, 32, 52);
    param0->spriteList = SpriteList_InitRendering(30, &param0->renderer, 52);
    SetSubScreenViewRect(&param0->renderer, 0, FX32_CONST(256));

    for (i = 0; i < 4; i++) {
        param0->spriteResourceCollections[i] = SpriteResourceCollection_New(2, i, 52);
    }

    param0->spriteResources[1][0] = SpriteResourceCollection_AddTiles(param0->spriteResourceCollections[0], 86, 9, TRUE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 52);
    param0->spriteResources[0][0] = SpriteResourceCollection_AddTiles(param0->spriteResourceCollections[0], 89, 9, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 52);
    param0->spriteResources[1][1] = SpriteResourceCollection_AddPalette(param0->spriteResourceCollections[1], 86, 7, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 5, 52);
    param0->spriteResources[0][1] = SpriteResourceCollection_AddPalette(param0->spriteResourceCollections[1], 89, 3, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 5, 52);
    param0->spriteResources[1][2] = SpriteResourceCollection_Add(param0->spriteResourceCollections[2], 86, 10, TRUE, 1, 2, 52);
    param0->spriteResources[0][2] = SpriteResourceCollection_Add(param0->spriteResourceCollections[2], 89, 1, FALSE, 0, 2, 52);
    param0->spriteResources[1][3] = SpriteResourceCollection_Add(param0->spriteResourceCollections[3], 86, 11, TRUE, 1, 3, 52);
    param0->spriteResources[0][3] = SpriteResourceCollection_Add(param0->spriteResourceCollections[3], 89, 0, FALSE, 0, 3, 52);

    SpriteTransfer_RequestChar(param0->spriteResources[1][0]);
    SpriteTransfer_RequestChar(param0->spriteResources[0][0]);
    SpriteTransfer_RequestPlttWholeRange(param0->spriteResources[1][1]);
    SpriteTransfer_RequestPlttWholeRange(param0->spriteResources[0][1]);
}

void ov55_021D7DA0(UnkStruct_ov55_021D868C *param0)
{
    AffineSpriteListTemplate template;
    int i;

    SpriteResourcesHeader_Init(&param0->resourceHeaders[0], 0, 0, 0, 0, -1, -1, FALSE, 0, param0->spriteResourceCollections[0], param0->spriteResourceCollections[1], param0->spriteResourceCollections[2], param0->spriteResourceCollections[3], NULL, NULL);
    SpriteResourcesHeader_Init(&param0->resourceHeaders[1], 1, 1, 1, 1, -1, -1, FALSE, 0, param0->spriteResourceCollections[0], param0->spriteResourceCollections[1], param0->spriteResourceCollections[2], param0->spriteResourceCollections[3], NULL, NULL);

    template.list = param0->spriteList;
    template.resourceData = &param0->resourceHeaders[1];
    template.position.z = 0;
    template.affineScale.x = FX32_ONE;
    template.affineScale.y = FX32_ONE;
    template.affineScale.z = FX32_ONE;
    template.affineZRotation = 0;
    template.priority = 1;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.heapID = 52;

    for (i = 0; i < 10; i++) {
        template.position.x = ((i / 4) * 120 + 22) << FX32_SHIFT;
        template.position.y = ((i % 4) * 32 + 43) << FX32_SHIFT;

        if (i == 8) {
            template.position.x = FX32_CONST(6);
            template.position.y = FX32_CONST(98);
            template.resourceData = &param0->resourceHeaders[0];
        } else if (i == 9) {
            template.position.x = FX32_CONST(249);
            template.position.y = FX32_CONST(98);
            template.resourceData = &param0->resourceHeaders[0];
        }

        param0->sprites[i] = SpriteList_AddAffine(&template);

        if (i == 8 || i == 9) {
            Sprite_SetAnimateFlag(param0->sprites[i], TRUE);
        }

        Sprite_SetExplicitPriority(param0->sprites[i], 2);
        Sprite_SetDrawFlag(param0->sprites[i], FALSE);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
}

void ov55_021D8044(UnkStruct_ov55_021D868C *param0);
