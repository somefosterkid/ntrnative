#include "global.h"

#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "yes_no_prompt.h"

struct YesNoPrompt;

void YesNoPrompt_InitFromTemplate(YesNoPrompt *menu, const YesNoPromptTemplate *params);

void ov52_021E8D64(BgConfig *bgConfig, YesNoPrompt *menu);

void ov52_021E8D64(BgConfig *bgConfig, YesNoPrompt *menu) {
    YesNoPromptTemplate params;

    params.bgConfig = bgConfig;
    params.bgId = GF_BG_LYR_MAIN_0;
    params.tileStart = ((1 + ((6 * 3) + ((2 * 2) * 3))) + (3 * 3)) + (27 * 4) + 32;
    params.plttSlot = 8;
    params.x = 25;
    params.y = 6;

    YesNoPrompt_InitFromTemplate(menu, &params);
}
