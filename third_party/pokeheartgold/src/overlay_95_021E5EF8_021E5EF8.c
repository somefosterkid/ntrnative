#include "global.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "seal_case.h"
#include "pm_string.h"
#include "mail_message_types.h"
#include "pokemon_types_def.h"
#include "options.h"
#include "pokepic.h"
#include "transform_data.h"
#include "pokemon_anim.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "player_data.h"
#include "overlay_95_egg_hatch_app.h"
#include "list_menu_items.h"
#include "camera.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "particle_system.h"
#include "gf_gfx_planes.h"
#include "filesystem_files_def.h"
#include "palette.h"
#include "struct_defs/resdat_narc_structs.h"
#include "sprite_system.h"
#include "egg_hatch_particle_system.h"

typedef u16 charcode_t;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

BOOL SpriteSystem_LoadCellResObj(SpriteSystem *spriteSys, SpriteManager *spriteMan, enum NarcId narcID, int memberIdx, BOOL compressed, int resourceID);

BOOL SpriteSystem_LoadAnimResObj(SpriteSystem *spriteSys, SpriteManager *spriteMan, enum NarcId narcID, int memberIdx, BOOL compressed, int resourceID);

enum NamingScreenType {
    NAMING_SCREEN_TYPE_PLAYER,
    NAMING_SCREEN_TYPE_POKEMON,
    NAMING_SCREEN_TYPE_BOX,
    NAMING_SCREEN_TYPE_RIVAL,
    NAMING_SCREEN_TYPE_UNK4,
    NAMING_SCREEN_TYPE_GROUP,
    NAMING_SCREEN_TYPE_SHAYMIN_TABLET,
    NAMING_SCREEN_TYPE_PAL_PAD,
};

typedef u32 TextColor;

enum EggHatchShakeAnimID {
    EGG_MINOR_SHAKE = 0,
    EGG_BIG_SHAKE,
    EGG_BIGGER_SHAKE,
    EGG_EXPLOSIVE_SHAKE,
};

void ov95_021E5C44(BgConfig *bgConfig, Window *window, enum GFBgLayer bgLayer, int tilemapTop, int tilemapLeft, int width, int height, int baseTile, int palette);

ParticleSystem *NewParticleSystem(enum HeapID heapID);

ParticleSystem *CreateParticleSystem(enum HeapID heapID, int narcID, int narcMemberIdx);

BOOL ov95_021E60A4(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

int EggHatch_ShakeEgg(EggHatchCutscene *eggHatch, enum EggHatchShakeAnimID idx);

void ov95_021E5EF8(EggHatchCutscene *eggHatch);

typedef struct {
    int a[2][4];
} ov95_021E7594_Array;

extern const ov95_021E7594_Array ov95_021E7594;

void ov95_021E5EF8(EggHatchCutscene *eggHatch) {
    ov95_021E7594_Array narcIdx = ov95_021E7594;
    int narcID = (enum NarcId)115;
    int vRamType = NNS_G2D_VRAM_TYPE_2DMAIN;

    SpriteSystem *spriteSys = eggHatch->graphics.spriteSys;
    SpriteManager *spriteMan = eggHatch->graphics.spriteMan;
    PaletteData *plttData = eggHatch->graphics.plttData;

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, (enum NarcId)(narcID), narcIdx.a[0][0], 1, (enum NNS_G2D_VRAM_TYPE)(vRamType), 20000);
    SpriteSystem_LoadPaletteBuffer((struct PaletteData *)((plttData)), PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, (enum NarcId)(narcID), narcIdx.a[0][1], 0, 1, (enum NNS_G2D_VRAM_TYPE)(vRamType), 20001);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, (enum NarcId)(narcID), narcIdx.a[0][2], 1, 20002);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, (enum NarcId)(narcID), narcIdx.a[0][3], 1, 20003);

    SpriteSystem_LoadCharResObj(spriteSys, spriteMan, (enum NarcId)(narcID), 7, 1, (enum NNS_G2D_VRAM_TYPE)(vRamType), 25000);
    SpriteSystem_LoadPaletteBuffer(plttData, PLTTBUF_MAIN_OBJ, spriteSys, spriteMan, (enum NarcId)(narcID), 10, 0, 1, (enum NNS_G2D_VRAM_TYPE)(vRamType), 25001);
    SpriteSystem_LoadCellResObj(spriteSys, spriteMan, (enum NarcId)(narcID), 6, 1, 25002);
    SpriteSystem_LoadAnimResObj(spriteSys, spriteMan, (enum NarcId)(narcID), 5, 1, 25003);
}
