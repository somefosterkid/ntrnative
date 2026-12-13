/* ov63_021D99EC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov63_game_opening_dp.h"
#include "applications/scratch_off_cards/sprite_manager.h"
#include "brightness_controller.h"
#include "game_opening/struct_ov77_021D6734_decl.h"
#include "gx_layers.h"
#include "inlines.h"
#include "nitro/gx/g2.h"
#include "screen_fade.h"

void ov63_021DB38C(UnkStruct_ov77_021D6734 *);
void ov63_021DACA0(ScratchOffCardsAppSpriteManager *, int);
void ov63_021D9F38(UnkStruct_ov77_021D37C0 *, s32);
void ov63_021DAD6C(ScratchOffCardsAppSpriteManager *, s32);
void ov63_021DAC24(ScratchOffCardsAppSpriteManager *, int, int);
void ov63_021D8CC0(void);
void ov63_021D9EE0(UnkStruct_ov77_021D37C0 *);
void ov63_021DAD18(ScratchOffCardsAppSpriteManager *, int, int);
void ov63_021D9F20(UnkStruct_ov77_021D37C0 *);
BOOL ov63_021DB5CC(struct UnkStruct63_021DB450 *, u32, s32);
void ov63_021D9EA8(NNSG2dPaletteData *, int, int, int, u8);
BOOL ov63_021DACC0(ScratchOffCardsAppSpriteManager *);
void ov63_021DAC6C(ScratchOffCardsAppSpriteManager *);
void ov63_021DAC80(ScratchOffCardsAppSpriteManager *, u32);
void ov63_021D9F00(UnkStruct_ov77_021D37C0 *);

BOOL ov63_021D99EC(UnkStruct_ov77_021D37C0 *openingState, s32 frameCount)
{
    if (openingState->unk_06 == 0) {
        ov63_021DB38C(openingState->unk_14);
    }

    openingState->unk_06 = (openingState->unk_06 + 1) % openingState->unk_07;

    switch (openingState->unk_01) {
    case 0:
        if (frameCount >= 0x280) {
            GXLayers_EngineBToggleLayers(1, 1);
            BrightnessController_StartTransition(8, 0, 0x10, 1, 2);
            openingState->unk_01++;
        }
        break;
    case 1:
        ov63_021DACA0(openingState->unk_10, 1);
        openingState->unk_01++;
        break;
    case 2:
        if (frameCount == 0x2E9) {
            GXLayers_EngineBToggleLayers(0x10, 1);
        }

        if (frameCount >= 0x3C5) {
            GXLayers_EngineAToggleLayers(7, 1);
            StartScreenFade(3, 1, 1, 0x7FFF, 0x12, 1, 0x4c);
            openingState->unk_07 = 0x10;
            openingState->unk_01++;
        }
        break;
    case 3:
        ov63_021D9F38(openingState, frameCount);
        ov63_021DAD6C(openingState->unk_10, frameCount);

        if (frameCount >= 0x631) {
            StartScreenFade(3, 0, 0, 0x7FFF, 0x12, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 4:
        ov63_021D9F38(openingState, frameCount);
        ov63_021DAD6C(openingState->unk_10, frameCount);

        if (IsScreenFadeDone() && frameCount >= 0x64A) {
            ov63_021DAC24(openingState->unk_10, 0, 1);
            ov63_021D8CC0();
            openingState->unk_05 = 0;
            StartScreenFade(3, 1, 1, 0x7FFF, 0x12, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 5:
        ov63_021D9EE0(openingState);

        if (IsScreenFadeDone() && frameCount >= 0x6B3) {
            StartScreenFade(3, 0, 0, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 6:
        if (IsScreenFadeDone()) {
            G2x_SetBlendAlpha_(0x04000050U, 0, 0x38, 0, 0);
            GXLayers_EngineAToggleLayers(6, 0);
            GXLayers_EngineAToggleLayers(8, 1);
            GXLayers_EngineAToggleLayers(1, 1);
            ov63_021DAD18(openingState->unk_10, 0, 0);
            StartScreenFade(3, 1, 1, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 7:
        ov63_021D9F20(openingState);

        if (IsScreenFadeDone() && ov63_021DB5CC(openingState->unk_18, 0, frameCount)) {
            StartScreenFade(3, 0, 0, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 8:
        if (IsScreenFadeDone() && frameCount >= 0x721) {
            ov63_021DACA0(openingState->unk_10, 1);
            ov63_021DAC24(openingState->unk_10, 0, 0);
            ov63_021DAC24(openingState->unk_10, 1, 1);
            ov63_021DAD18(openingState->unk_10, 0, 1);
            ov63_021D9EA8(openingState->unk_2C[3], 0, 7, 0, 0);
            ov63_021DAC24(openingState->unk_10, 2, 1);
            StartScreenFade(3, 1, 1, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 9:
        ov63_021D9F20(openingState);

        if (IsScreenFadeDone() && frameCount >= 0x721 && ov63_021DACC0(openingState->unk_10) && frameCount >= 0x785) {
            StartScreenFade(3, 0, 0, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 10:
        if (IsScreenFadeDone()) {
            ov63_021DAD18(openingState->unk_10, 1, 0);
            ov63_021D9EA8(openingState->unk_2C[1], 0, 7, 0, 0);
            ov63_021DAC24(openingState->unk_10, 2, 0);
            StartScreenFade(3, 1, 1, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 11:
        ov63_021D9F20(openingState);

        if (IsScreenFadeDone() && ov63_021DB5CC(openingState->unk_18, 1, frameCount)) {
            StartScreenFade(3, 0, 0, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 12:
        if (IsScreenFadeDone() && frameCount > 0x7F8) {
            ov63_021DAD18(openingState->unk_10, 1, 1);
            GXLayers_EngineAToggleLayers(4, 1);
            ov63_021DAC24(openingState->unk_10, 0, 1);
            ov63_021DAC6C(openingState->unk_10);
            ov63_021DAC80(openingState->unk_10, 4);
            StartScreenFade(3, 1, 1, 0, 4, 1, 0x4c);
            openingState->unk_08 = 0;
            openingState->unk_01++;
        }
        break;
    case 13:
        ov63_021D9F00(openingState);

        if (IsScreenFadeDone() && frameCount > 0x861) {
            StartScreenFade(3, 0, 0, 0, 4, 1, 0x4c);
            openingState->unk_08 = 0;
            openingState->unk_01++;
        }
        break;
    case 14:
        if (IsScreenFadeDone()) {
            ov63_021DAD18(openingState->unk_10, 0, 0);
            ov63_021DAD18(openingState->unk_10, 1, 0);
            ov63_021D9EA8(openingState->unk_2C[2], 0, 7, 0, 0);
            GXLayers_EngineAToggleLayers(4, 0);
            StartScreenFade(3, 1, 1, 0, 4, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 15:
        ov63_021D9F20(openingState);

        if (IsScreenFadeDone() && ov63_021DB5CC(openingState->unk_18, 2, frameCount)) {
            StartScreenFade(0, 0, 0, 0, 0x12, 1, 0x4c);
            openingState->unk_01++;
        }
        break;
    case 16:
        ov63_021D9F20(openingState);

        if (IsScreenFadeDone()) {
            openingState->unk_01++;
        }
        break;
    case 17:
        return TRUE;
    }

    return FALSE;
}
