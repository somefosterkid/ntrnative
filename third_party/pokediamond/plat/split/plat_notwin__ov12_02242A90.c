#include <nitro.h>
#include "../notwin/ov12_02242A90.h"

extern const SpriteTemplate ov12_0224669C;
extern const UnkStruct_ov12_02242A90_2 ov12_02246614[4];
void ov12_02242C1C(SysTask *param0, void *param1);
u32 sub_0206B6C8(struct Pokemon *mon);
SysTask *SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority);
u32 sub_0206B87C(struct Pokemon *mon);
u32 PokeIconPalettesFileIndex(void);
u32 PokeIcon64KCellsFileIndex(void);
u32 PokeIcon64KAnimationFileIndex(void);

/* Platinum ov17_02250DB0 (D/P: resources loaded by NARC id, no open NARC handle) */
void ov12_02242A90(UnkStruct_ov12_02242A90 *param0)
{
    SpriteTemplate v0;
    int v1, v2;

    SpriteSystem_LoadPaletteBuffer(param0->unk_D0, PLTTBUF_MAIN_OBJ, param0->unk_28, param0->unk_2C, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, 33003);
    SpriteSystem_LoadCellResObj(param0->unk_28, param0->unk_2C, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIcon64KCellsFileIndex(), FALSE, 33002);
    SpriteSystem_LoadAnimResObj(param0->unk_28, param0->unk_2C, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIcon64KAnimationFileIndex(), FALSE, 33002);

    v0 = ov12_0224669C;

    for (v2 = 0; v2 < 4; v2++) {
        SpriteSystem_LoadCharResObjAtEndWithHardwareMappingType(param0->unk_28, param0->unk_2C, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, sub_0206B6C8(param0->unk_00->unk_00[v2]), FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 33002 + v2);

        v0.resources[0] = 33002 + v2;
        param0->unk_138[v2] = SpriteSystem_NewSprite(param0->unk_28, param0->unk_2C, &v0);

        ManagedSprite_SetAnim(param0->unk_138[v2], 1);
        Sprite_SetExplicitPaletteOffsetAutoAdjust(param0->unk_138[v2]->sprite, sub_0206B87C(param0->unk_00->unk_00[v2]));
        ManagedSprite_TickFrame(param0->unk_138[v2]);
    }

    for (v2 = 0; v2 < 4; v2++) {
        v1 = param0->unk_3CC[v2];
        ManagedSprite_SetPositionXY(param0->unk_138[v1], ov12_02246614[v2].unk_00, ov12_02246614[v2].unk_02);
    }

    param0->unk_134 = SysTask_CreateOnMainQueue(ov12_02242C1C, param0, (50000 + 1000));
}
