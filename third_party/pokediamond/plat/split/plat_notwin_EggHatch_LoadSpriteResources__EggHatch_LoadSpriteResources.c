#include "pch/global_pch.h"
/* EggHatch_LoadSpriteResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (platauto), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "inlines.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "particle_system.h"
#include "spl_emitter.h"
#include "sprite_system.h"

#include "cutscenes/egg_hatch/graphics.h"
#include <nitro.h>
#include "constants/heap.h"
#include "constants/narc.h"
#include "struct_defs/sprite_animation_frame.h"
#include "bg_window.h"
#include "camera.h"
#include "font.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"
#include "res/fonts/pl_font.naix"
#include "res/graphics/egg_hatch/egg_graphics.naix"
#include "res/graphics/poketch/poketch.naix"
#include "res/text/bank/egg_hatch.h"
#define ID_EGG_CHAR 20000
#define ID_EGG_PLTT 20001
#define ID_EGG_CELL 20002
#define ID_EGG_ANIM 20003
#define ID_BAR_CHAR 25000
#define ID_BAR_PLTT 25001
#define ID_BAR_CELL 25002
#define ID_BAR_ANIM 25003
void G3DPipelineCallback(void);
u32 AllocTexVram(u32 size, BOOL is4x4comp);
u32 AllocPaletteVram(u32 size, BOOL is4pltt);
ParticleSystem *NewParticleSystem(enum HeapID heapID);
ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);
void SetSPLEmitterPos(SPLEmitter *emitter);

void EggHatch_LoadSpriteResources(EggHatchCutscene *eggHatch)
{
    int narcIdx[][4] = {
        { egg_NCGR_lz, egg_NCLR, egg_cell_NCER_lz, egg_anim_NANR_lz },
        { egg_NCGR_lz, egg_NCLR, egg_cell_NCER_lz, egg_anim_NANR_lz }
    };
    int narcID = NARC_INDEX_DEMO__EGG__DATA__EGG_DATA;
    int vRamType = NNS_G2D_VRAM_TYPE_2DMAIN;

    SpriteSystem *spriteSys = eggHatch->graphics.spriteSys;
    SpriteManager *spriteMan = eggHatch->graphics.spriteMan;
    PaletteData *plttData = eggHatch->graphics.plttData;

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, narcID, narcIdx[0][0], TRUE, vRamType, ID_EGG_CHAR);
    SpriteSystem_LoadPaletteBuffer(plttData, PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, narcID, narcIdx[0][1], FALSE, 1, vRamType, ID_EGG_PLTT);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, narcID, narcIdx[0][2], TRUE, ID_EGG_CELL);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, narcID, narcIdx[0][3], TRUE, ID_EGG_ANIM);

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, narcID, black_bar_NCGR_lz, TRUE, vRamType, ID_BAR_CHAR);
    SpriteSystem_LoadPaletteBuffer(plttData, PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, narcID, 10, FALSE, 1, vRamType, ID_BAR_PLTT);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, narcID, black_bar_cell_NCER_lz, TRUE, ID_BAR_CELL);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, narcID, black_bar_anim_NANR_lz, TRUE, ID_BAR_ANIM);
}
