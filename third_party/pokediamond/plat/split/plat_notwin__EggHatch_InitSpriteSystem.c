/* EggHatch_InitSpriteSystem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (platauto), matched to the D/P asm by tools/dp/dpmatch.py */
#include "char_transfer.h"
#include "constants/heap.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "global/assert.h"
#include "inlines.h"
#include "nitro/gx/gx.h"
#include "particle_system.h"
#include "render_oam.h"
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

void EggHatch_InitSpriteSystem(EggHatchGraphics *graphics)
{
    graphics->spriteSys = SpriteSystem_Alloc(HEAP_ID_EGG_HATCH);
    const RenderOamTemplate renderOamTemplate = {
        .mainOamStart = 0,
        .mainOamCount = 128,
        .mainAffineOamStart = 0,
        .mainAffineOamCount = 32,
        .subOamStart = 0,
        .subOamCount = 128,
        .subAffineOamStart = 0,
        .subAffineOamCount = 32,
    };
    const CharTransferTemplateWithModes charTransferTemplate = {
        .maxTasks = 96,
        .sizeMain = 1024 * 64,
        .sizeSub = 512 * 32,
        .modeMain = GX_OBJVRAMMODE_CHAR_1D_64K,
        .modeSub = GX_OBJVRAMMODE_CHAR_1D_32K
    };

    SpriteSystem_Init(graphics->spriteSys, &renderOamTemplate, &charTransferTemplate, 32);

    const SpriteResourceCapacities capacities = {
        .asStruct = {
            .charCapacity = 96,
            .plttCapacity = 32,
            .cellCapacity = 64,
            .animCapacity = 64,
            .mcellCapacity = 16,
            .manimCapacity = 16,
        }
    };

    graphics->spriteMan = SpriteManager_New(graphics->spriteSys);

    BOOL success = SpriteSystem_InitSprites(graphics->spriteSys, graphics->spriteMan, 255);
    GF_ASSERT(success);

    success = SpriteSystem_InitManagerWithCapacities(graphics->spriteSys, graphics->spriteMan, &capacities);
    GF_ASSERT(success);
}
