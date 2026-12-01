#include "global.h"

#include "battle/battle.h"
#include "library/spl_emitter.h"

#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sprite_transfer.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_07_ball_rotation.h"
#include "particle_system.h"
#include "overlay_07_battle_anim_common.h"
#include "overlay_108_ov108sprite_manager.h"
#include "overlay_108_safari_area_customizer.h"
#include "overlay_07_value_lerp_context.h"
#include "overlay_07_palette_fade.h"

void ov108_021E8490(SafariAreaCustomizer *arg0);

void ov108_021E8490(SafariAreaCustomizer *arg0) {
    if (arg0->spriteSystem != NULL) {
        SpriteSystem_TransferOam();
    }
}

void ov108_021E867C(Ov108SpriteManager *spriteMan);

Ov108SpriteManager *ov108_021E84A4(enum HeapID arg0, s16 arg1, s16 arg2, s32 arg3);

Ov108SpriteManager *ov108_021E84A4(enum HeapID arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 v0;
    Ov108SpriteManager *dest;

    v0 = arg3;
    dest = Heap_Alloc(arg0, sizeof(Ov108SpriteManager));
    MI_CpuFill8(dest, 0U, sizeof(Ov108SpriteManager));
    dest->heapID = arg0;
    dest->numPalettes = 4;
    dest->maxSprites = arg1;
    dest->vramType = arg2;
    dest->transferType = v0;
    ov108_021E867C(dest);
    return dest;
}

void ov108_021E8718(Ov108SpriteManager *spriteMan);

void ov108_021E84DC(Ov108SpriteManager *spriteMan);

void ov108_021E84DC(Ov108SpriteManager *spriteMan) {
    ov108_021E8718(spriteMan);
    MI_CpuClear8(spriteMan, sizeof(Ov108SpriteManager));
    Heap_Free(spriteMan);
}

void ov108_021E84F8(Ov108SpriteManager *arg0, s32 arg1, s32 arg2);

void ov108_021E84F8(Ov108SpriteManager *arg0, s32 arg1, s32 arg2) {
    SpriteResource *spriteResource;

    spriteResource = arg0->resList[0]->obj[arg1];
    ReplaceCharResObjFromNarc(arg0->resMan[0], spriteResource, NARC_a_1_6_6, arg2 + 0x12, 0, arg0->heapID);
    SpriteTransfer_ReplaceCharData(spriteResource);
}

void ov108_021E852C(Ov108SpriteManager *arg0);

void ov108_021E852C(Ov108SpriteManager *arg0) {
    SpriteList *v0;

    v0 = arg0->spriteList;
    if (v0 != NULL) {
        SpriteList_RenderAndAnimateSprites(v0);
    }
}

struct BallRotation;

struct BattleMonOBJData;

struct PaletteFadeContext;

struct ParticleSystem;

struct UnkStruct_ov12_02236648_t;

typedef struct UnkStruct_ov12_02236648_t UnkStruct_ov12_02236648;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    enum HeapID heapID;
    int unk_0C;
    int unk_10;
} UnkStruct_ov12_02236690;

typedef struct BattleMonOBJData BattleMonOBJData;

struct UnkStruct_ov12_02236648_t {
    UnkStruct_ov12_02236690 unk_00;
    SPLEmitter *unk_14;
    ParticleSystem *unk_18;
    int unk_1C;
    int unk_20;
};

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov12_02237C54_sub1;

void ov108_021E853C(Ov108SpriteManager *param0, SpriteList *param1);

void ov108_021E853C(Ov108SpriteManager *param0, SpriteList *param1) {
    param0->altSpriteList = param1;
}
