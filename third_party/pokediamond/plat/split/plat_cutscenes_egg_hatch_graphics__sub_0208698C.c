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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void EggHatch_InitGraphicsPlane(void);

void EggHatch_SetBlendAlphas(void);

G3DPipelineBuffers *EggHatch_InitG3DPipeline(void);

void G3DPipelineCallback(void);

void EggHatch_ZeroParticleSystem(void);

void EggHatch_InitBackgrounds(BgConfig *bgConfig);

void EggHatch_VBlankCallback(void *arg);

void EggHatchParticleSystem_Update(void);

void EggHatch_FadeIn(void);

void EggHatch_FadeOut(void);

void EggHatch_LoadMessageBoxGraphics(BgConfig *bgConfig, PaletteData *plttData, int frame);

void EggHatch_CreateMessageWindow(BgConfig *bgConfig, Window *window, enum BgLayer bgLayer, int tilemapTop, int tilemapLeft, int width, int height, int baseTile, int palette);

int EggHatch_PrintMessage(Window *window, int entryID, Pokemon *mon, int renderDelay);

void EggHatch_CreateYesNoMenu(EggHatchCutscene *eggHatch, BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile, int palette);

void EggHatch_FreeMenu(EggHatchCutscene *eggHatch);

void EggHatch_FreeWindow(Window *window)
{
    Window_ClearAndCopyToVRAM(window);
    Window_Remove(window);
}

void EggHatch_LoadMainBackground(BgConfig *bgConfig, PaletteData *plttData)
{
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, background_NCGR_lz, bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, HEAP_ID_EGG_HATCH);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, background_NSCR_lz, bgConfig, BG_LAYER_MAIN_3, 0, 0, TRUE, HEAP_ID_EGG_HATCH);
    PaletteData_LoadBufferFromFileStart(plttData, NARC_INDEX_DEMO__EGG__DATA__EGG_DATA, background_NCLR, HEAP_ID_EGG_HATCH, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 2, PLTT_DEST(0));
}

void EggHatch_LoadSubScreenBackground(BgConfig *bgConfig, PaletteData *plttData)
{
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, unavailable_bg_tiles_NCGR_lz, bgConfig, BG_LAYER_SUB_0, 0, 0, TRUE, HEAP_ID_EGG_HATCH);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, unavailable_NSCR_lz, bgConfig, BG_LAYER_SUB_0, 0, 0, TRUE, HEAP_ID_EGG_HATCH);
    PaletteData_LoadBufferFromFileStart(plttData, NARC_INDEX_GRAPHIC__POKETCH, unavailable_bg_tiles_NCLR, HEAP_ID_EGG_HATCH, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES, PLTT_DEST(0));
}

u32 AllocTexVram(u32 size, BOOL is4x4Comp)
{
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(size, is4x4Comp, 0);
    ParticleSystem_RegisterTextureKey(texKey);

    return NNS_GfdGetTexKeyAddr(texKey);
}

u32 AllocPaletteVram(u32 size, BOOL is4Pltt)
{
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(size, is4Pltt, 0);
    ParticleSystem_RegisterPaletteKey(plttKey);

    return NNS_GfdGetPlttKeyAddr(plttKey);
}

ParticleSystem *NewParticleSystem(enum HeapID heapID)
{
    void *heap = Heap_Alloc(heapID, 0x4800);
    ParticleSystem *ps = ParticleSystem_New(AllocTexVram, AllocPaletteVram, heap, 0x4800, TRUE, heapID);
    Camera *camera = ParticleSystem_GetCamera(ps);

    if (camera != NULL) {
        Camera_SetClipping(FX32_ONE, FX32_CONST(900), camera);
    }

    return ps;
}

ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx)
{
    ParticleSystem *ps = NewParticleSystem(heapID);
    void *resource = ParticleSystem_LoadResourceFromNARC(narcID, narcMemberIdx, heapID);

    ParticleSystem_SetResource(ps, resource, VRAM_AUTO_RELEASE_TEXTURE_LNK | VRAM_AUTO_RELEASE_PALETTE_LNK, TRUE);

    return ps;
}

void EggHatchParticleSystem_FreeParticleSystem(ParticleSystem *ps)
{
    void *heap = ParticleSystem_GetHeapStart(ps);
    ParticleSystem_Free(ps);
    Heap_Free(heap);
}

void SetSPLEmitterPos(SPLEmitter *emitter)
{
    VecFx32 pos = { 0, 0, 0 };
    SPLEmitter_SetPos(emitter, &pos);
}

EggHatchParticleSystem *EggHatchParticleSystem_New(EggHatchParticleSystemArgs *args)
{
    EggHatchParticleSystem *eps = Heap_Alloc(args->heapID, sizeof(EggHatchParticleSystem));

    GF_ASSERT(eps != NULL);

    eps->args = *args;
    eps->ps = CreateParticleSystem(eps->args.heapID, NARC_INDEX_DEMO__EGG__DATA__PARTICLE__EGG_DEMO_PARTICLE, eps->args.narcIdx);

    ParticleSystem_SetCameraProjection(eps->ps, CAMERA_PROJECTION_ORTHOGRAPHIC);

    return eps;
}

void EggHatchParticleSystem_CreateEmitter(EggHatchParticleSystem *eps, int resourceID)
{
    ParticleSystem_CreateEmitterWithCallback(eps->ps, resourceID, SetSPLEmitterPos, eps);
    ParticleSystem_SetCameraProjection(eps->ps, CAMERA_PROJECTION_ORTHOGRAPHIC);
}

BOOL EggHatchParticleSystem_EmittersActive(EggHatchParticleSystem *eps)
{
    return !!ParticleSystem_GetActiveEmitterCount(eps->ps);
}

void EggHatchParticleSystem_Free(EggHatchParticleSystem *eps)
{
    Heap_Free(eps);
}

void EggHatch_LoadSpriteResources(EggHatchCutscene *eggHatch);

void EggHatch_CreateSprites(EggHatchCutscene *eggHatch);

extern const s16 sXOffsets[][10];
extern const s16 sYOffsets[][10];
extern const f32 sXScales[][10];
extern const f32 sYScales[][10];

BOOL IncrementShakeAnimation(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

int EggHatch_ShakeEgg(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

void EggHatch_DeleteSprites(EggHatchCutscene *eggHatch);

void EggHatch_InitSpriteSystem(EggHatchGraphics *graphics);

void EggHatch_FreeSpriteSystem(EggHatchGraphics *eggHatch);

void EggHatch_CreateMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_PlayMonAnim(EggHatchCutscene *eggHatch);

void EggHatch_DeleteMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_HideMonSprite(EggHatchCutscene *eggHatch, BOOL hide);
