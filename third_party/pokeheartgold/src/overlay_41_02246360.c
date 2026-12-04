#include "global.h"
#include "unk_0200A090.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "overlay_41_unk_struct_ov22_0225_a0_e4.h"

struct PokemonSpriteManager;
struct ResourceCollection;
struct SoftwareSpriteChars;
struct SoftwareSpriteManager;
struct SoftwareSpritePalette;
typedef struct ResourceCollection ResourceCollection;
typedef struct SoftwareSpriteChars SoftwareSpriteChars;
typedef struct SoftwareSpritePalette SoftwareSpritePalette;
typedef struct SoftwareSpriteManager SoftwareSpriteManager;
typedef struct PokemonSpriteManager PokemonSpriteManager;
void ov41_02246360(UnkStruct_ov22_0225A0E4 *param0, int param1);
void ov41_02246374(UnkStruct_ov22_0225A0E4 *param0, int param1);
void ov41_02246388(UnkStruct_ov22_0225A0E4 *param0, int param1);
void ov41_0224639C(UnkStruct_ov22_0225A0E4 *param0, int param1);

void ov41_02246360(UnkStruct_ov22_0225A0E4 *param0, int param1) {
    SpriteResource *v0 = SpriteResourceCollection_Find(param0->unk_48[0], param1);
    DestroySingle2DGfxResObj(param0->unk_48[0], v0);
}

void ov41_02246374(UnkStruct_ov22_0225A0E4 *param0, int param1) {
    SpriteResource *v0 = SpriteResourceCollection_Find(param0->unk_48[1], param1);
    DestroySingle2DGfxResObj(param0->unk_48[1], v0);
}

void ov41_02246388(UnkStruct_ov22_0225A0E4 *param0, int param1) {
    SpriteResource *v0 = SpriteResourceCollection_Find(param0->unk_48[2], param1);
    DestroySingle2DGfxResObj(param0->unk_48[2], v0);
}

void ov41_0224639C(UnkStruct_ov22_0225A0E4 *param0, int param1) {
    SpriteResource *v0 = SpriteResourceCollection_Find(param0->unk_48[3], param1);
    DestroySingle2DGfxResObj(param0->unk_48[3], v0);
}
