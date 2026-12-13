/* ov56_02211FD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "gx_layers.h"
#include "message.h"
#include "string_template.h"
#include "system.h"

#include "../notwin/ov56_02211F10.h"

void GfGfx_DisableEngineBPlanes(void);

void ov56_0221228C(void *);
s32 ov56_022122B4(void);
s32 ov56_022122D4(BgConfig *);
s32 ov56_0221257C(void *);
s32 ov56_0221269C(void);
s32 ov56_022126E0(void *);
s32 ov56_022127D4(void *);

void ov56_02211FD4(UnkStruct_ov56_02211FD4 *arg0) {
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GfGfx_DisableEngineBPlanes();
    *(s32 *)0x04000000 &= 0xFFFFE0FF;
    *(s32 *)0x04001000 &= 0xFFFFE0FF;
    SetAutorepeat(4, 8);
    arg0->unk_C0 = BgConfig_New(HEAP_ID_54);
    arg0->unk_C8 = StringTemplate_Default(0x36U);
    arg0->unk_CC = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x250U, 0x36U);
    arg0->unk_D0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x265U, 0x36U);
    ov56_022122B4();
    ov56_022122D4(arg0->unk_C0);
    ov56_0221257C(arg0);
    SetVBlankCallback(ov56_0221228C, arg0);
    ov56_0221269C();
    ov56_022126E0(arg0);
    ov56_022127D4(arg0);
}
