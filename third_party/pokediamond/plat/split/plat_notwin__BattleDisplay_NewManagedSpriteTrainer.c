/* BattleDisplay_NewManagedSpriteTrainer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"

extern const s16 ov08_0222D550[][3];
extern const s16 ov08_0222D552[][3];
extern const SpriteTemplate ov11_0225E89C;

ManagedSprite *BattleDisplay_NewManagedSpriteTrainer(BattleSystem *battleSys, int side, int trainerIdx, int battlerType) {
    SpriteSystem *spriteSys = BattleSystem_GetSpriteSystem(battleSys);
    SpriteManager *spriteMan = BattleSystem_GetSpriteManager(battleSys);
    PaletteData *paletteData = BattleSystem_GetPaletteData(battleSys);
    SpriteTemplate spriteTemplate;
    ManagedSprite *managedSprite;

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, 0x1B, trainerIdx + 0xC3, TRUE, NNS_G2D_VRAM_TYPE_2DMAIN, battlerType + 0x4E2F);
    SpriteSystem_LoadPaletteBuffer(paletteData, PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, 0x1B, trainerIdx + 0x2F, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, battlerType + 0x4E2A);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, 0x1B, trainerIdx + 0xCB, TRUE, battlerType + 0x4E27);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, 0x1B, trainerIdx + 0xD3, TRUE, battlerType + 0x4E27);

    spriteTemplate = ov11_0225E89C;
    spriteTemplate.resources[0] = battlerType + 0x4E2F;
    spriteTemplate.resources[1] = battlerType + 0x4E2A;
    spriteTemplate.resources[2] = battlerType + 0x4E27;
    spriteTemplate.resources[3] = battlerType + 0x4E27;

    managedSprite = SpriteSystem_NewSprite(spriteSys, spriteMan, &spriteTemplate);
    ManagedSprite_SetPositionXY(managedSprite, ov08_0222D550[side][0], ov08_0222D552[side][0]);
    ManagedSprite_TickFrame(managedSprite);
    return managedSprite;
}
