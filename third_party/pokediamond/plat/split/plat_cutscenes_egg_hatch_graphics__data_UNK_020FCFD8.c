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

void EggHatch_FreeWindow(Window *window);

void EggHatch_LoadMainBackground(BgConfig *bgConfig, PaletteData *plttData);

void EggHatch_LoadSubScreenBackground(BgConfig *bgConfig, PaletteData *plttData);

u32 AllocTexVram(u32 size, BOOL is4x4Comp);

u32 AllocPaletteVram(u32 size, BOOL is4Pltt);

ParticleSystem *NewParticleSystem(enum HeapID heapID);

ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);

void EggHatchParticleSystem_FreeParticleSystem(ParticleSystem *ps);

void SetSPLEmitterPos(SPLEmitter *emitter);

EggHatchParticleSystem *EggHatchParticleSystem_New(EggHatchParticleSystemArgs *args);

void EggHatchParticleSystem_CreateEmitter(EggHatchParticleSystem *eps, int resourceID);

BOOL EggHatchParticleSystem_EmittersActive(EggHatchParticleSystem *eps);

void EggHatchParticleSystem_Free(EggHatchParticleSystem *eps);

void EggHatch_LoadSpriteResources(EggHatchCutscene *eggHatch);

void EggHatch_CreateSprites(EggHatchCutscene *eggHatch);

extern const s16 sXOffsets[4096][10];
extern const s16 sYOffsets[4096][10];
const f32 sXScales[][10] = {
    [EGG_MINOR_SHAKE] = { 1.0f, 0 },
    [EGG_BIG_SHAKE] = { 1.0f, 1.0f, 1.1f, 1.1f, 1.1f, 1.1f, 1.1f, 1.0f, 1.0f, 0 },
    [EGG_BIGGER_SHAKE] = { 1.0f, 1.1f, 1.1f, 1.2f, 1.2f, 1.2f, 1.1f, 1.1f, 1.0f, 0 },
    [EGG_EXPLOSIVE_SHAKE] = { 1.0f, 1.1f, 1.1f, 1.2f, 1.2f, 1.2f, 1.1f, 1.1f, 1.0f, 0 }
};
const f32 sYScales[][10] = {
    [EGG_MINOR_SHAKE] = { 1.0f, 0 },
    [EGG_BIG_SHAKE] = { 1.0f, 1.0f, 0.9f, 0.9f, 0.9f, 0.9f, 0.9f, 1.0f, 1.0f, 0 },
    [EGG_BIGGER_SHAKE] = { 1.0f, 1.0f, 0.9f, 0.8f, 0.7f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f },
    [EGG_EXPLOSIVE_SHAKE] = { 1.0f, 1.0f, 0.9f, 0.8f, 0.7f, 0.7f, 0.8f, 0.9f, 1.0f, 1.0f }
};

BOOL IncrementShakeAnimation(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

int EggHatch_ShakeEgg(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

void EggHatch_DeleteSprites(EggHatchCutscene *eggHatch);

void EggHatch_InitSpriteSystem(EggHatchGraphics *graphics);

void EggHatch_FreeSpriteSystem(EggHatchGraphics *eggHatch);

void EggHatch_CreateMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_PlayMonAnim(EggHatchCutscene *eggHatch);

void EggHatch_DeleteMonSprite(EggHatchCutscene *eggHatch);

void EggHatch_HideMonSprite(EggHatchCutscene *eggHatch, BOOL hide);
