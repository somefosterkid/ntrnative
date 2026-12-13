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

void ov21_021E9828(SysTask *param0, void *param1);
void ov21_021E98D8(PaletteData *param0, PokemonSprite *param1);
void ov21_021E98F8(PaletteData *param0, PokemonSprite *param1, int param2, int param3, int param4, int param5, int param6);
BOOL ov21_021E9948(PaletteData *param0, PokemonSprite *param1);
void ov21_021E8E0C(UnkStruct_ov21_021E8D48 *param0, const PokedexEntryScreenParams *dexEntryScreenParams);
void ov21_021E900C(UnkStruct_ov21_021E8D48 *param0);
void ov21_021E90B0(BgConfig *param0, enum HeapID heapID);
void ov21_021E9194(BgConfig *param0);
Window *ov21_021E91B0(BgConfig *param0, enum HeapID heapID);
void ov21_021E91F0(Window *param0);
void ov21_021E9208(SpriteResourceCollection **param0, enum HeapID heapID);
void ov21_021E9228(SpriteResourceCollection **param0);
void ov21_021E9240(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexTextManager *textMan, enum HeapID heapID, int species, int isNatDex);
void ov21_021E92B0(PokedexSpeciesLabel *param0);
PokemonSprite *ov21_021E99E0(PokemonSpriteManager *param0, Pokemon *param1, int param2, int param3, int param4);
void ov21_021E92C4(SpriteResource **param0, SpriteResourceCollection **param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9);
static void ov21_021E9344(SpriteResource **param0, SpriteResourceCollection **param1, int param2, NARC *param3, int param4, int param5, int param6, int param7, int param8, int param9);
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
void ov21_021E9968(Window *param0, int param1, int param2);
void ov21_021E998C(Window *param0, enum HeapID heapID);
void ov21_021E9A0C(int param0);
void ov21_021E9A38(void);
void ov21_021E9A40(UnkStruct_ov21_021E9A9C *param0, enum HeapID heapID, int param2, NARC *param3);
void ov21_021E9A9C(UnkStruct_ov21_021E9A9C *param0);
void ov21_021E9AC8(UnkStruct_ov21_021E9A9C *param0);
void ov21_021E9AE8(UnkStruct_ov21_021E9A9C *param0, int param1);
void ov21_021E9B08(UnkStruct_ov21_021E9A9C *param0, int param1);

UnkStruct_ov21_021E8D48 *ov21_021E8D48(const PokedexEntryScreenParams *dexEntryScreenParams);

void ov21_021E8DD0(UnkStruct_ov21_021E8D48 *param0);

BOOL ov21_021E8DEC(const UnkStruct_ov21_021E8D48 *param0);

PokemonSprite *ov21_021E8E00(UnkStruct_ov21_021E8D48 *param0);

void ov21_021E8E04(UnkStruct_ov21_021E8D48 *param0, BOOL param1);

void ov21_021E8E0C(UnkStruct_ov21_021E8D48 *param0, const PokedexEntryScreenParams *dexEntryScreenParams);

void ov21_021E900C(UnkStruct_ov21_021E8D48 *param0);

void ov21_021E90B0(BgConfig *param0, enum HeapID heapID);

void ov21_021E9194(BgConfig *param0)
{
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(param0, BG_LAYER_MAIN_3);
}

Window *ov21_021E91B0(BgConfig *param0, enum HeapID heapID)
{
    Window *v0 = Window_New(heapID, 1);

    Window_Add(param0, v0, 1, 0, 0, 32, 32, 0xc, 0);
    Window_FillTilemap(v0, 0);
    Window_CopyToVRAM(v0);

    return v0;
}

void ov21_021E91F0(Window *param0)
{
    Window_ClearAndCopyToVRAM(param0);
    Window_Remove(param0);
    Windows_Delete(param0, 1);
}

void ov21_021E9208(SpriteResourceCollection **param0, enum HeapID heapID)
{
    int i;

    for (i = 0; i < 4; i++) {
        param0[i] = SpriteResourceCollection_New(8, i, heapID);
    }
}

void ov21_021E9228(SpriteResourceCollection **param0)
{
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        SpriteResourceCollection_Delete(param0[v0]);
        param0[v0] = NULL;
    }
}

void ov21_021E9240(PokedexSpeciesLabel *pokedexSpeciesLabel, PokedexTextManager *textMan, enum HeapID heapID, int species, int isNatDex)
{
    PokedexDisplayBox displayBox;
    Window *window;
    SpriteResource *spriteResource = pokedexSpeciesLabel->spriteResource[1];

    displayBox.textMan = textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(spriteResource, NULL);
    displayBox.sprite = pokedexSpeciesLabel->nameTag;
    displayBox.x = -(128 / 2);
    displayBox.y = -(16 / 2);
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = heapID;

    if (isNatDex == FALSE) {
        window = PokedexMain_DisplayNameNumberLocal(textMan, heapID, species);
    } else {
        window = PokedexMain_DisplayNameNumberNational(textMan, heapID, species);
    }

    displayBox.window = window;

    PokedexGraphics_UpdateSpeciesLabel(pokedexSpeciesLabel, &displayBox, 0, species, isNatDex);
    PokedexTextManager_FreeWindow(window);
}

void ov21_021E92B0(PokedexSpeciesLabel *pokedexSpeciesLabel)
{
    if (pokedexSpeciesLabel->textData) {
        PokedexTextManager_FreeTextData(pokedexSpeciesLabel->textData);
        pokedexSpeciesLabel->textData = NULL;
    }
}

void ov21_021E92C4(SpriteResource **param0, SpriteResourceCollection **param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9)
{
    param0[0] = SpriteResourceCollection_AddTiles(param1[0], param3, param4, TRUE, param9, NNS_G2D_VRAM_TYPE_2DMAIN, param2);

    SpriteTransfer_RequestCharAtEnd(param0[0]);
    SpriteResource_ReleaseData(param0[0]);

    param0[1] = SpriteResourceCollection_AddPalette(param1[1], param3, param5, FALSE, param9, NNS_G2D_VRAM_TYPE_2DMAIN, param8, param2);

    SpriteTransfer_RequestPlttFreeSpace(param0[1]);
    SpriteResource_ReleaseData(param0[1]);

    param0[2] = SpriteResourceCollection_Add(param1[2], param3, param6, TRUE, param9, 2, param2);
    param0[3] = SpriteResourceCollection_Add(param1[3], param3, param7, TRUE, param9, 3, param2);
}

void ov21_021E9344(SpriteResource **param0, SpriteResourceCollection **param1, int param2, NARC *param3, int param4, int param5, int param6, int param7, int param8, int param9);

void ov21_021E93C4(SpriteResource **param0, SpriteResourceCollection **param1)
{
    SpriteTransfer_ResetCharTransfer(param0[0]);
    SpriteTransfer_ResetPlttTransfer(param0[1]);

    SpriteResourceCollection_Remove(param1[0], param0[0]);
    SpriteResourceCollection_Remove(param1[1], param0[1]);
    SpriteResourceCollection_Remove(param1[2], param0[2]);
    SpriteResourceCollection_Remove(param1[3], param0[3]);
}

void ov21_021E93F8(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3)
{
    SpriteResourcesHeader_Init(param2, SpriteResource_GetID(param0[0]), SpriteResource_GetID(param0[1]), SpriteResource_GetID(param0[2]), SpriteResource_GetID(param0[3]), 0xffffffff, 0xffffffff, FALSE, param3, param1[0], param1[1], param1[2], param1[3], NULL, NULL);
}

void ov21_021E9458(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1, int param2, int param3)
{
    int v0 = GetPokedexFootprintsNarcID();
    int v1 = GetSpeciesFootprintTiles(param2);
    int v2 = GetSharedFootprintPalette();
    int v3 = GetSharedFootprintCells();
    int v4 = GetSharedFootprintAnims();

    ov21_021E92C4(param0->unk_04, param1, param3, v0, v1, v2, v3, v4, 1, 4000);
}

void ov21_021E94A4(UnkStruct_ov21_021E94F8 *param0, SpriteResourceCollection **param1)
{
    ov21_021E93C4(param0->unk_04, param1);
}

void ov21_021E94B0(UnkStruct_ov21_021E94F8 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3)
{
    SpriteListTemplate v0;
    SpriteResourcesHeader v1;

    ov21_021E93F8(param0->unk_04, param2, &v1, 2);

    v0.list = param1;
    v0.resourceData = &v1;
    v0.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v0.priority = 32;
    v0.heapID = param3;
    v0.position.x = (120 * FX32_ONE);
    v0.position.y = (88 * FX32_ONE);

    param0->unk_00 = SpriteList_Add(&v0);
    GF_ASSERT(param0->unk_00);
}

void ov21_021E94F8(UnkStruct_ov21_021E94F8 *param0)
{
    Sprite_Delete(param0->unk_00);
}

void ov21_021E9504(UnkStruct_ov21_021E95B0 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, SpriteResource **param4)
{
    SpriteListTemplate v0;
    SpriteResourcesHeader v1;

    ov21_021E93F8(param4, param2, &v1, 2);

    v0.list = param1;
    v0.resourceData = &v1;
    v0.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v0.priority = 32;
    v0.heapID = param3;
    v0.position.x = (192 * FX32_ONE);
    v0.position.y = (52 * FX32_ONE);

    param0->unk_00 = SpriteList_Add(&v0);

    GF_ASSERT(param0->unk_00);
    Sprite_SetAnim(param0->unk_00, 0x11);
}

void ov21_021E9554(UnkStruct_ov21_021E95B0 *param0)
{
    Sprite_Delete(param0->unk_00);
}

void ov21_021E9560(UnkStruct_ov21_021E95B0 *param0, PokedexTextManager *textMan, int param2, int param3, SpriteResource *param4)
{
    Window *v0;
    PokedexDisplayBox displayBox;

    v0 = InfoMain_CreateCategoryWindow(textMan, param3, param2);

    displayBox.textMan = textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(param4, NULL);
    displayBox.sprite = param0->unk_00;
    displayBox.x = -78;
    displayBox.y = -8;
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 32 - 1;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = param2;
    displayBox.window = v0;

    param0->unk_04 = PokedexTextManager_NextTextData(&displayBox);

    PokedexTextManager_FreeWindow(v0);
}

void ov21_021E95B0(UnkStruct_ov21_021E95B0 *param0)
{
    PokedexTextManager_FreeTextData(param0->unk_04);
}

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
