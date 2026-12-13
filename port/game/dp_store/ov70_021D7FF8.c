/* ov70_021D7FF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define Graphics_GetCharData GfGfxLoader_GetCharData
#define Graphics_GetPlttData GfGfxLoader_GetPlttData

#include "applications/pc_hall_of_fame/manager.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "nitro/fx/fx.h"
#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pc_hall_of_fame_screen_def.h"
#include "struct_defs/pokemon.h"

typedef struct PCHallOfFameApp {
    PCHallOfFameMan *pcHallOfFameMan;
    const PCHallOfFameScreen *pcHallOfFameScreen;
    int state;
    int transition;
    BgConfig *bgConfig;
    Window windows[2];
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    Sprite *sprites[MAX_PARTY_SIZE];
    void *cellBank;
    void *animBank;
    MessageLoader *msgLoaderHallOfFame;
    MessageLoader *msgLoaderSpeciesNames;
    MessageLoader *msgLoaderMoveNames;
    StringTemplate *strTemplate;
    String *unk_1F4;
    String *unk_1F8;
    Pokemon *mon;
    u8 unk_200[3200];
} PCHallOfFameApp;
typedef struct {
    int x;
    int y;
} Ov70HofSlotPos;

extern const Ov70HofSlotPos ov70_021D82AC[MAX_PARTY_SIZE];

void ov70_021D7FF8(PCHallOfFameApp *app, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank)
{
    SpriteResourcesHeader resources;
    SpriteListTemplate template;
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy paletteProxy;
    NNSG2dCharacterData *charData;
    NNSG2dPaletteData *plttData;
    void *charRes;
    void *plttRes;
    int i;
    int imageOffset;
    int plttOffset;

    resources.cellBank = cellBank;
    resources.cellAnimBank = animBank;
    resources.charData = NULL;
    resources.multiCellBank = NULL;
    resources.multiCellAnimBank = NULL;
    resources.isVRamTransfer = FALSE;
    resources.priority = 0;
    resources.imageProxy = &imageProxy;
    resources.paletteProxy = &paletteProxy;

    template.list = app->spriteList;
    template.resourceData = &resources;
    template.position.z = 0;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.heapID = HEAP_ID_61;

    charRes = Graphics_GetCharData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x28, FALSE, &charData, HEAP_ID_61);
    plttRes = Graphics_GetPlttData(NARC_INDEX_BATTLE__GRAPHIC__PL_BATT_OBJ, 0x27, &plttData, HEAP_ID_61);

    imageOffset = 0;
    plttOffset = 0;

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        NNS_G2dInitImageProxy(&imageProxy);
        NNS_G2dInitImagePaletteProxy(&paletteProxy);
        NNS_G2dLoadImage1DMapping(charData, imageOffset, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);
        NNS_G2dLoadPalette(plttData, plttOffset, NNS_G2D_VRAM_TYPE_2DMAIN, &paletteProxy);

        template.position.x = ov70_021D82AC[i].x << FX32_SHIFT;
        template.position.y = ov70_021D82AC[i].y << FX32_SHIFT;
        template.priority = i + 1;
        app->sprites[i] = SpriteList_Add(&template);
        Sprite_SetDrawFlag(app->sprites[i], FALSE);

        imageOffset += 0xC80;
        plttOffset += 0x20;
    }

    Heap_Free(plttRes);
    Heap_Free(charRes);
}
