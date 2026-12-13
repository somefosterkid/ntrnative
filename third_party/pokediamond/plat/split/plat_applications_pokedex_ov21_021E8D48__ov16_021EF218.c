#include "applications/pokedex/ov21_021E8D48.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/footprint.h"
#include "applications/pokedex/infomain.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021E8E0C.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "pokedex_data_index.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    Sprite *unk_00;
    SpriteResource *unk_04[4];
} UnkStruct_ov21_021E94F8;

typedef struct {
    Sprite *unk_00;
    PokedexTextData *unk_04;
} UnkStruct_ov21_021E95B0;

typedef struct {
    Sprite *unk_00[2];
    SpriteResource *unk_08[4];
} UnkStruct_ov21_021E968C;

typedef struct {
    void *paletteBuffers[2];
    NNSG2dPaletteData *paletteData[2];
    int unk_10;
    int unk_14[2];
    int unk_1C;
} UnkStruct_ov21_021E9A9C;

typedef struct UnkStruct_ov21_021E8D48_t {
    BgConfig *unk_00;
    Window *unk_04;
    PaletteData *unk_08;
    PokemonSprite *unk_0C;
    G2dRenderer unk_10;
    SpriteList *unk_19C;
    SpriteResourceCollection *unk_1A0[4];
    PokedexTextManager *unk_1B0;
    PokedexSpeciesLabel unk_1B4;
    UnkStruct_ov21_021E94F8 unk_1E4;
    UnkStruct_ov21_021E95B0 unk_1F8;
    UnkStruct_ov21_021E968C unk_200;
    u32 unk_218;
    u32 unk_21C;
    u32 unk_220;
    SysTask *unk_224;
    UnkStruct_ov21_021E9A9C unk_228;
    BOOL unk_248;
} UnkStruct_ov21_021E8D48;

static void ov21_021E9828(SysTask *param0, void *param1);
static void ov21_021E98D8(PaletteData *param0, PokemonSprite *param1);
static void ov21_021E98F8(PaletteData *param0, PokemonSprite *param1, int param2, int param3, int param4, int param5, int param6);
static BOOL ov21_021E9948(PaletteData *param0, PokemonSprite *param1);
static void ov21_021E8E0C(UnkStruct_ov21_021E8D48 *param0, const PokedexEntryScreenParams *dexEntryScreenParams);
static void ov21_021E900C(UnkStruct_ov21_021E8D48 *param0);
void ov21_021E90B0(BgConfig *param0, enum HeapID heapID);
static void ov21_021E9194(BgConfig *param0);
static Window *ov21_021E91B0(BgConfig *param0, enum HeapID heapID);
static void ov21_021E91F0(Window *param0);
static void ov21_021E9208(SpriteResourceCollection **param0, enum HeapID heapID);
static void ov21_021E9228(SpriteResourceCollection **param0);
static void ov21_021E9240(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexTextManager *textMan, enum HeapID heapID, int species, int isNatDex);
static void ov21_021E92B0(PokedexSpeciesLabel *param0);
static PokemonSprite *ov21_021E99E0(PokemonSpriteManager *param0, Pokemon *param1, int param2, int param3, int param4);
static void ov21_021E92C4(SpriteResource **param0, SpriteResourceCollection **param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9);
static void ov21_021E9344(SpriteResource **param0, SpriteResourceCollection **param1, int param2, NARC *param3, int param4, int param5, int param6, int param7, int param8, int param9);
static void ov21_021E93C4(SpriteResource **param0, SpriteResourceCollection **param1);
static void ov21_021E93F8(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);
static void ov21_021E9458(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1, int param2, int param3);
static void ov21_021E94A4(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1);
static void ov21_021E94B0(UnkStruct_ov21_021E94F8 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);
static void ov21_021E94F8(UnkStruct_ov21_021E94F8 *param0);
static void ov21_021E9504(UnkStruct_ov21_021E95B0 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, SpriteResource **param4);
static void ov21_021E9554(UnkStruct_ov21_021E95B0 *param0);
static void ov21_021E9560(UnkStruct_ov21_021E95B0 *param0, PokedexTextManager *textMan, int param2, int param3, SpriteResource *param4);
static void ov21_021E95B0(UnkStruct_ov21_021E95B0 *param0);
static void ov21_021E95BC(UnkStruct_ov21_021E968C *param0, SpriteResourceCollection **param1, int param2, int param3);
static void ov21_021E95EC(UnkStruct_ov21_021E968C *param0, SpriteResourceCollection **param1);
static void ov21_021E95F8(UnkStruct_ov21_021E968C *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, int param4);
static void ov21_021E968C(UnkStruct_ov21_021E968C *param0);
static void ov21_021E96A8(BgConfig *param0, int param1, NARC *param2);
static void ov21_021E97C4(BgConfig *param0, int param1, NARC *param2);
static void ov21_021E9968(Window *param0, int param1, int param2);
static void ov21_021E998C(Window *param0, enum HeapID heapID);
static void ov21_021E9A0C(int param0);
static void ov21_021E9A38(void);
static void ov21_021E9A40(UnkStruct_ov21_021E9A9C *param0, enum HeapID heapID, int param2, NARC *param3);
static void ov21_021E9A9C(UnkStruct_ov21_021E9A9C *param0);
static void ov21_021E9AC8(UnkStruct_ov21_021E9A9C *param0);
static void ov21_021E9AE8(UnkStruct_ov21_021E9A9C *param0, int param1);
static void ov21_021E9B08(UnkStruct_ov21_021E9A9C *param0, int param1);

UnkStruct_ov21_021E8D48 *ov21_021E8D48(const PokedexEntryScreenParams *dexEntryScreenParams);

void ov21_021E8DD0(UnkStruct_ov21_021E8D48 *param0);

BOOL ov21_021E8DEC(const UnkStruct_ov21_021E8D48 *param0);

PokemonSprite *ov21_021E8E00(UnkStruct_ov21_021E8D48 *param0);

void ov21_021E8E04(UnkStruct_ov21_021E8D48 *param0, BOOL param1);

void ov21_021E8E0C(UnkStruct_ov21_021E8D48 *param0, const PokedexEntryScreenParams *dexEntryScreenParams);

void ov21_021E900C(UnkStruct_ov21_021E8D48 *param0);

void ov21_021E90B0(BgConfig *param0, enum HeapID heapID)
{
    {
        BgTemplate v0 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x04000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_1);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_1, &v0, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, heapID);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_1);
    }

    {
        BgTemplate v1 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0800,
            .charBase = GX_BG_CHARBASE_0x0c000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_2);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_2, &v1, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_2, 32, 0, heapID);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_2);
    }

    Bg_SetPriority(BG_LAYER_MAIN_0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_0);

    {
        BgTemplate v2 = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x1000,
            .charBase = GX_BG_CHARBASE_0x14000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        };

        Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_3);
        Bg_InitFromTemplate(param0, BG_LAYER_MAIN_3, &v2, 0);
        Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, heapID);
        Bg_ClearTilemap(param0, BG_LAYER_MAIN_3);
    }
}

void ov21_021E9194(BgConfig *param0);

Window *ov21_021E91B0(BgConfig *param0, enum HeapID heapID);

void ov21_021E91F0(Window *param0);

void ov21_021E9208(SpriteResourceCollection **param0, enum HeapID heapID);

void ov21_021E9228(SpriteResourceCollection **param0);

void ov21_021E9240(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexTextManager *textMan, enum HeapID heapID, int species, int isNatDex);

void ov21_021E92B0(PokedexSpeciesLabel *pokedexSpeciesLabel);

void ov21_021E92C4(SpriteResource **param0, SpriteResourceCollection **param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9);

void ov21_021E9344(SpriteResource **param0, SpriteResourceCollection **param1, int param2, NARC *param3, int param4, int param5, int param6, int param7, int param8, int param9);

void ov21_021E93C4(SpriteResource **param0, SpriteResourceCollection **param1);

void ov21_021E93F8(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);

void ov21_021E9458(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1, int param2, int param3);

void ov21_021E94A4(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1);

void ov21_021E94B0(UnkStruct_ov21_021E94F8 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);

void ov21_021E94F8(UnkStruct_ov21_021E94F8 *param0);

void ov21_021E9504(UnkStruct_ov21_021E95B0 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, SpriteResource **param4);

void ov21_021E9554(UnkStruct_ov21_021E95B0 *param0);

void ov21_021E9560(UnkStruct_ov21_021E95B0 *param0, PokedexTextManager *textMan, int param2, int param3, SpriteResource *param4);

void ov21_021E95B0(UnkStruct_ov21_021E95B0 *param0);

void ov21_021E95BC(UnkStruct_ov21_021E968C *param0, SpriteResourceCollection **param1, int param2, int param3);

void ov21_021E95EC(UnkStruct_ov21_021E968C *param0, SpriteResourceCollection **param1);

void ov21_021E95F8(UnkStruct_ov21_021E968C *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, int param4);

void ov21_021E968C(UnkStruct_ov21_021E968C *param0);

void ov21_021E96A8(BgConfig *param0, int param1, NARC *param2);

void ov21_021E97C4(BgConfig *param0, int param1, NARC *param2);

void ov21_021E9828(SysTask *param0, void *param1);

void ov21_021E98D8(PaletteData *param0, PokemonSprite *param1);

void ov21_021E98F8(PaletteData *param0, PokemonSprite *param1, int param2, int param3, int param4, int param5, int param6);

BOOL ov21_021E9948(PaletteData *param0, PokemonSprite *param1);

void ov21_021E9968(Window *param0, int param1, int param2);

void ov21_021E998C(Window *param0, enum HeapID heapID);

PokemonSprite *ov21_021E99E0(PokemonSpriteManager *param0, Pokemon *param1, int param2, int param3, int param4);

void ov21_021E9A0C(int param0);

void ov21_021E9A38(void);

void ov21_021E9A40(UnkStruct_ov21_021E9A9C *param0, enum HeapID heapID, int param2, NARC *param3);

void ov21_021E9A9C(UnkStruct_ov21_021E9A9C *param0);

void ov21_021E9AC8(UnkStruct_ov21_021E9A9C *param0);

void ov21_021E9AE8(UnkStruct_ov21_021E9A9C *param0, int param1);

void ov21_021E9B08(UnkStruct_ov21_021E9A9C *param0, int param1);
