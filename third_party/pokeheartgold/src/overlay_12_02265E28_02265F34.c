#include "global.h"

#include "battle/battle.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "sprite_system.h"

struct BattleSystem;

struct ManagedSprite;

struct Sprite;

struct SpriteManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SpriteSystem;

struct ManagedSpriteTemplate;

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

ManagedSprite *SpriteSystem_NewSprite(SpriteSystem *spriteSys, SpriteManager *spriteMan, const ManagedSpriteTemplate *template);

void Sprite_TickFrame(Sprite *sprite);

SpriteSystem *BattleSystem_GetSpriteSystem(BattleSystem *battleSys);

SpriteManager *BattleSystem_GetSpriteManager(BattleSystem *battleSys);

extern const ManagedSpriteTemplate ov12_0226E100[2];

void ov12_02265F34(UnkBattleSystemSub17C *terrain);

void ov12_02265F34(UnkBattleSystemSub17C *terrain) {
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    const ManagedSpriteTemplate *spriteTemplate;

    spriteSys = BattleSystem_GetSpriteSystem(terrain->battleSystem);
    spriteMan = BattleSystem_GetSpriteManager(terrain->battleSystem);
    spriteTemplate = &ov12_0226E100[terrain->unk8];

    terrain->unk0 = SpriteSystem_NewSprite(spriteSys, spriteMan, spriteTemplate);
    Sprite_TickFrame(terrain->unk0->sprite);
}
