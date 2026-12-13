#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "game_opening/ov77_021D6670.h"
#include "notwin/ov63_game_opening_dp.h"

#include "applications/scratch_off_cards/sprite_manager.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "g3d_pipeline.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "system.h"

void ov63_021D88B0(void);
void ov63_021D8A04(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D8BD8(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D8CB0(void *param0);
s32 ov63_021DA6E0(void);
u32 ov63_021DB498(void);
void Title_SetupMonAnimationSprites(struct UnkStruct63_021DB450 *param0);
void ov63_021DB580(struct UnkStruct63_021DB450 *param0);
void ov63_021DB5A8(struct UnkStruct63_021DB450 *param0);
void ov63_021DAC18(ScratchOffCardsAppSpriteManager *param0);
void ov63_021D96A0(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9810(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0);
BOOL ov63_021D99EC(UnkStruct_ov77_021D37C0 *param0, int param1);
void ov63_021DA11C(UnkStruct_ov77_021D2E9C *param0);
void ov63_021DA158(UnkStruct_ov77_021D5308 *param0);
BOOL ov63_021DA30C(UnkStruct_ov77_021D5308 *param0, int param1);
void ov63_021DA418(UnkStruct_ov77_021D2E9C *param0);

extern const VecFx32 Unk_ov77_021D776C[4];
extern const GXRgb ov63_021DBAD0[4];

void ov63_021D9498(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D95A8(UnkStruct_ov77_021D2E9C *param0);

BOOL ov63_021D93F0(UnkStruct_ov77_021D2E9C *param0);

void ov63_021D9498(UnkStruct_ov77_021D2E9C *param0);

void ov63_021D95A8(UnkStruct_ov77_021D2E9C *param0);

BOOL ov63_021DA0A8(UnkStruct_ov77_021D2E9C *param0)
{
    u8 *v0 = &(param0->unk_28C.unk_00);

    if (param0->unk_08) {
        (*v0) = 3;
    }

    switch (*v0) {
    case 0:
        ov63_021DA11C(param0);
        (*v0)++;
        break;
    case 1:
        ov63_021DA158(&param0->unk_28C);
        (*v0)++;
        break;
    case 2:
        if (ov63_021DA30C(&param0->unk_28C, param0->unk_04)) {
            (*v0)++;
        }
        break;
    case 3:
        ov63_021DA418(param0);
        return 1;
    }

    return 0;
}
