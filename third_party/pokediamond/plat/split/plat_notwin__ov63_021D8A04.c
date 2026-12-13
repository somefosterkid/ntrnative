/* ov63_021D8A04/ov63_021D8ADC: D/P game_opening BG setup of the two scenes (Platinum ov77_021D2610/ov77_021D2724 near twins) */
#include <nitro.h>

#include "notwin/ov63_game_opening_dp.h"

#include "bg_window.h"

extern const GraphicsModes sScene1GraphicsModes;

extern const BgTemplate sScene1BgTemplateMain3;

extern const BgTemplate sScene1BgTemplateMain1;

extern const BgTemplate sScene1BgTemplateMain2;

extern const BgTemplate sScene1BgTemplateSub0;

extern const GraphicsModes sScene2GraphicsModes;

extern const BgTemplate sScene2BgTemplateMain1;

extern const BgTemplate sScene2BgTemplateMain2;

extern const BgTemplate sScene2BgTemplateMain3;

extern const BgTemplate sScene2BgTemplateMain0;

extern const BgTemplate sScene2BgTemplateSub1;

void ov63_021D8A04(UnkStruct_ov77_021D2E9C *param0)
{
    GraphicsModes graphicsModes;
    BgTemplate bgTemplateMain3;
    BgTemplate bgTemplateMain1;
    BgTemplate bgTemplateMain2;
    BgTemplate bgTemplateSub0;

    param0->unk_0C = BgConfig_New(param0->heapID);
    graphicsModes = sScene1GraphicsModes;
    SetAllGraphicsModes(&graphicsModes);
    GX_SetBGScrOffset(GX_BGSCROFFSET_0x10000);

    bgTemplateMain3 = sScene1BgTemplateMain3;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_3, &bgTemplateMain3, BG_TYPE_STATIC);

    bgTemplateMain1 = sScene1BgTemplateMain1;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_1, &bgTemplateMain1, BG_TYPE_STATIC);

    bgTemplateMain2 = sScene1BgTemplateMain2;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_2, &bgTemplateMain2, BG_TYPE_STATIC);

    bgTemplateSub0 = sScene1BgTemplateSub0;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_SUB_0, &bgTemplateSub0, BG_TYPE_STATIC);

    Bg_MaskPalette(BG_LAYER_SUB_0, 0);
}

void ov63_021D8ADC(UnkStruct_ov77_021D2E9C *param0)
{
    GraphicsModes graphicsModes;
    BgTemplate bgTemplateMain1;
    BgTemplate bgTemplateMain2;
    BgTemplate bgTemplateMain3;
    BgTemplate bgTemplateMain0;
    BgTemplate bgTemplateSub1;

    param0->unk_0C = BgConfig_New(param0->heapID);
    graphicsModes = sScene2GraphicsModes;
    SetAllGraphicsModes(&graphicsModes);
    GX_SetBGScrOffset(GX_BGSCROFFSET_0x10000);

    bgTemplateMain1 = sScene2BgTemplateMain1;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_1, &bgTemplateMain1, BG_TYPE_STATIC);

    bgTemplateMain2 = sScene2BgTemplateMain2;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_2, &bgTemplateMain2, BG_TYPE_AFFINE);

    bgTemplateMain3 = sScene2BgTemplateMain3;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_3, &bgTemplateMain3, BG_TYPE_AFFINE);

    bgTemplateMain0 = sScene2BgTemplateMain0;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_MAIN_0, &bgTemplateMain0, BG_TYPE_STATIC);

    bgTemplateSub1 = sScene2BgTemplateSub1;
    Bg_InitFromTemplate(param0->unk_0C, BG_LAYER_SUB_1, &bgTemplateSub1, BG_TYPE_STATIC);

    Bg_MaskPalette(BG_LAYER_SUB_0, 0);
}
