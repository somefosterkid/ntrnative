/* ov63_021D96A0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "error_handling.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "nnsys/g2d/load/g2d_NCL_load.h"
#include "screen_fade.h"

#include "../notwin/ov63_021D93F0.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void NARC_Delete(NARC *narc);
void SetMasterBrightnessNeutral(enum DSScreen screen);

extern const UnkStruct_ov63_021DBB2C ov63_021DBB2C;
void ov63_021D9EA8(void *, s32, s32, u32, s32);
void ov63_021DA6E8(void *);
void ov63_021DAA5C(void *);
void ov63_021DABCC(void *, void *);

void ov63_021D96A0(UnkStruct_ov63_021D96A0 *arg0)
{
    NARC *narc;
    u8 i;
    UnkStruct_ov63_021DBB2C v1 = ov63_021DBB2C;

    narc = NARC_ctor(0x80, 0x4c);

    for (i = 0; i < 4; i++) {
        arg0->unk_1C[i] = NARC_AllocAndReadWholeMember(narc, v1.unk_00[i], 0x4c);

        if (arg0->unk_1C[i] != NULL) {
            if (NNS_G2dGetUnpackedPaletteData(arg0->unk_1C[i], &arg0->unk_2C[i]) == 0) {
                Heap_Free(arg0->unk_2C[i]);
                ErrorHandling_AssertFail();
            }
        } else {
            ErrorHandling_AssertFail();
        }
    }

    NARC_Delete(narc);

    GfGfxLoader_LoadCharData(0x80, 0x1c, arg0->unk_0C, 3, 0, 0, 0, 0x4c);
    GfGfxLoader_LoadScrnData(0x80, 0x1a, arg0->unk_0C, 3, 0, 0, 0, 0x4c);
    ov63_021D9EA8(arg0->unk_2C[0], 0, 10, 0, 0);
    GfGfxLoader_LoadCharData(0x80, 0x11, arg0->unk_0C, 4, 0, 0, 0, 0x4c);
    GfGfxLoader_LoadScrnData(0x80, 0xf, arg0->unk_0C, 4, 0, 0, 0, 0x4c);
    Graphics_LoadPalette(0x80, 0x10, 4, 0, 0x100, 0x4c);
    GfGfxLoader_LoadCharData(0x80, 0x1b, arg0->unk_0C, 1, 0, 0, 0, 0x4c);
    GfGfxLoader_LoadScrnData(0x80, 0x19, arg0->unk_0C, 1, 0, 0, 0, 0x4c);
    GfGfxLoader_LoadScrnData(0x80, 0x18, arg0->unk_0C, 2, 0, 0, 0, 0x4c);
    ov63_021DA6E8(arg0->unk_10);
    ov63_021DAA5C(arg0->unk_10);
    ov63_021DABCC(arg0->unk_10, arg0->unk_14);
    GXLayers_EngineAToggleLayers(0xE, 0);
    GXLayers_EngineBToggleLayers(1, 0);
    SetMasterBrightnessNeutral(0);
    SetMasterBrightnessNeutral(1);
    arg0->unk_03 = 1;
}
