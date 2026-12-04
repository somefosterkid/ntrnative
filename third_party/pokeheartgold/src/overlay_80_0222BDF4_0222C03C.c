#include "global.h"
#include "frontier/frontier_script_context.h"
#include "overlay_41_unk_struct_ov22_02259560.h"
#include "bg_window.h"
#include "filesystem.h"
#include "overlay_74_main_menu_util.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_41_unk_struct_ov22_0225_a0_e4.h"
#include "pokemon_types_def.h"
#include "overlay_41_unk_struct_ov22_02257964.h"
#include "pokepic.h"
#include "overlay_41_unk_struct_ov22_0225b1bc.h"
#include "filesystem_files_def.h"
#include "touchscreen.h"
#include "constants/heap.h"
#include "overlay_41_unk_struct_ov22_022597BC.h"

struct Pokepic;
struct PokepicDrawParam;
struct SoftwareSprite;
struct SoftwareSpriteChars;
struct SoftwareSpriteManager;
struct SoftwareSpritePalette;
typedef struct SoftwareSpriteChars SoftwareSpriteChars;
typedef struct SoftwareSpritePalette SoftwareSpritePalette;
typedef struct SoftwareSprite SoftwareSprite;
typedef struct SoftwareSpriteManager SoftwareSpriteManager;
typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

void ov80_0222C03C(FrontierScriptContext *ctx, const u8 *ptr);

void ov80_0222C03C(FrontierScriptContext *ctx, const u8 *ptr) {
    ctx->scriptPtr = ptr;
}
