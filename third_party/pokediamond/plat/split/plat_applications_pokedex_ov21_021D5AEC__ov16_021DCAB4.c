#include "applications/pokedex/ov21_021D5AEC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/species_caught_status.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    BOOL unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
} UnkStruct_ov21_021D7464;

typedef struct {
    Sprite *unk_00[9];
    int unk_24;
    PokedexTextData *unk_28[9];
    int unk_4C;
    Sprite *unk_50[9];
    Sprite *unk_74;
    fx32 unk_78;
    Sprite *unk_7C;
    SpriteResourceCollection *unk_80[4];
    SpriteResourcesHeader unk_90;
    SpriteResourcesHeader unk_B4;
    void *unk_D8;
    NNSG2dScreenData *unk_DC;
    PokedexLoadingScreen loadingScreen;
    SpriteTransformation unk_104;
    SpriteTransformation unk_124;
    int unk_144;
} UnkStruct_ov21_021D71A8;

UnkStruct_ov21_021D5B68 *ov21_021D5B90(enum HeapID heapID, PokedexApp *param1);
void ov21_021D5BCC(UnkStruct_ov21_021D5B68 *param0);
PokedexGraphicData **ov21_021D5BE0(enum HeapID heapID, PokedexApp *param1);
void ov21_021D5C08(PokedexGraphicData **param0);
UnkStruct_ov21_021D4660 *ov21_021D5C1C(enum HeapID heapID, PokedexScreenManager *param1, PokedexApp *param2);
void ov21_021D5C7C(UnkStruct_ov21_021D4660 *param0);
int ov21_021D5CB4(void);
int ov21_021D5CB8(PokedexDataManager *dataMan, void *data);
int ov21_021D5D04(PokedexDataManager *dataMan, void *data);
int ov21_021D5D34(PokedexDataManager *dataMan, void *data);
int ov21_021D5D48(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D5E2C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D5EA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021D71A8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D71E4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
void ov21_021D7248(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D72D4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
void ov21_021D6FB4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D7044(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D7094(PokedexGraphicData **param0, const UnkStruct_ov21_021D5B68 *param1, BOOL param2);
void ov21_021D7394(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
BOOL ov21_021D73C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D73F0(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
BOOL ov21_021D7424(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D5F7C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
BOOL ov21_021D601C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
void ov21_021D5FC4(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D5FD4(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D5F58(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D60A4(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D60FC(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
BOOL ov21_021D6108(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D5F6C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D744C(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D7464(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
BOOL ov21_021D747C(UnkStruct_ov21_021D5B68 *param0);
BOOL ov21_021D74B0(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D7538(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D7590(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
void ov21_021D75DC(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6C24(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6114(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);
void ov21_021D61D8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1);
void ov21_021D61F4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);
void ov21_021D62E4(PokedexGraphicData *param0, enum HeapID heapID);
void ov21_021D637C(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3);
void ov21_021D63C0(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D63DC(PokedexGraphicData *param0, enum HeapID heapID, int param2, int param3);
void ov21_021D64B0(PokedexGraphicData *param0, enum HeapID heapID, int param2);
void ov21_021D6538(UnkStruct_ov21_021D71A8 *param0, enum HeapID heapID);
void ov21_021D6580(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D65DC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);
void ov21_021D6744(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);
void ov21_021D695C(UnkStruct_ov21_021D71A8 *param0);
int ov21_021D70C0(PokedexGraphicData *param0, enum HeapID heapID);
void ov21_021D67EC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6940(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D68C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);
void ov21_021D70E8(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D7124(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D6994(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D69A0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6ED0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6A58(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6AE4(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6B94(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6BB0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6C44(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6CC8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6D78(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3, int param4, int dexIndex);
void ov21_021D6DF4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3, int param4);
void ov21_021D6CA4(Sprite *param0, int *param1, int *param2);
fx32 ov21_021D6BF8(fx32 param0, fx32 param1, int param2, int param3);
void ov21_021D6F20(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);
void ov21_021D6F74(const UnkStruct_ov21_021D5B68 *param0);
void ov21_021D6F64(PokedexGraphicData *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D7160(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

extern const int Unk_ov21_021E9D14[11];

extern const int Unk_ov21_021E9D40[11];

void ov21_021D5AEC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021D5B50(PokedexScreenManager *param0);

BOOL ov21_021D5B68(const UnkStruct_ov21_021D5B68 *param0);

UnkStruct_ov21_021D5B68 *ov21_021D5B90(enum HeapID heapID, PokedexApp *param1);

void ov21_021D5BCC(UnkStruct_ov21_021D5B68 *param0);

PokedexGraphicData **ov21_021D5BE0(enum HeapID heapID, PokedexApp *param1);

void ov21_021D5C08(PokedexGraphicData **param0);

UnkStruct_ov21_021D4660 *ov21_021D5C1C(enum HeapID heapID, PokedexScreenManager *param1, PokedexApp *param2);

void ov21_021D5C7C(UnkStruct_ov21_021D4660 *param0);

int ov21_021D5CB4(void);

int ov21_021D5CB8(PokedexDataManager *dataMan, void *data);

int ov21_021D5D04(PokedexDataManager *dataMan, void *data);

int ov21_021D5D34(PokedexDataManager *dataMan, void *data);

int ov21_021D5D48(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D5E2C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D5EA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021D5F58(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D5F6C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D5F7C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

void ov21_021D5FC4(UnkStruct_ov21_021D5B68 *param0);

void ov21_021D5FD4(UnkStruct_ov21_021D5B68 *param0);

BOOL ov21_021D601C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

void ov21_021D60A4(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D60FC(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

BOOL ov21_021D6108(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D6114(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);

void ov21_021D61D8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1);

void ov21_021D61F4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);

void ov21_021D62E4(PokedexGraphicData *param0, enum HeapID heapID);

void ov21_021D637C(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3);

void ov21_021D63C0(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D63DC(PokedexGraphicData *param0, enum HeapID heapID, int param2, int param3);

void ov21_021D64B0(PokedexGraphicData *param0, enum HeapID heapID, int param2);

void ov21_021D6538(UnkStruct_ov21_021D71A8 *param0, enum HeapID heapID)
{
    param0->unk_80[0] = SpriteResourceCollection_New(2, 0, heapID);
    param0->unk_80[1] = SpriteResourceCollection_New(2, 1, heapID);
    param0->unk_80[2] = SpriteResourceCollection_New(2, 2, heapID);
    param0->unk_80[3] = SpriteResourceCollection_New(2, 3, heapID);
}

void ov21_021D6580(UnkStruct_ov21_021D71A8 *param0)
{
    SpriteResource *v0 = SpriteResourceCollection_Find(param0->unk_80[0], search_body_shapes_NCGR_lz);
    SpriteTransfer_ResetCharTransfer(v0);

    v0 = SpriteResourceCollection_Find(param0->unk_80[1], buttons_NCLR);
    SpriteTransfer_ResetPlttTransfer(v0);

    v0 = SpriteResourceCollection_Find(param0->unk_80[0], unseen_icon_NCGR_lz);
    SpriteTransfer_ResetCharTransfer(v0);

    SpriteResourceCollection_Delete(param0->unk_80[0]);
    SpriteResourceCollection_Delete(param0->unk_80[1]);
    SpriteResourceCollection_Delete(param0->unk_80[2]);
    SpriteResourceCollection_Delete(param0->unk_80[3]);
}

void ov21_021D65DC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2)
{
    SpriteResource *v0;
    NARC *v1 = PokedexGraphics_GetNARC(param1);

    v0 = SpriteResourceCollection_AddTilesFrom(param0->unk_80[0], v1, search_body_shapes_NCGR_lz, TRUE, search_body_shapes_NCGR_lz, NNS_G2D_VRAM_TYPE_2DMAIN, param2);

    SpriteTransfer_RequestCharAtEnd(v0);
    SpriteResource_ReleaseData(v0);

    v0 = SpriteResourceCollection_AddPaletteFrom(param0->unk_80[1], v1, buttons_NCLR, FALSE, buttons_NCLR, NNS_G2D_VRAM_TYPE_2DMAIN, 12, param2);

    SpriteTransfer_RequestPlttFreeSpace(v0);
    SpriteResource_ReleaseData(v0);
    SpriteResourceCollection_AddFrom(param0->unk_80[2], v1, search_body_shapes_cell_NCER_lz, TRUE, search_body_shapes_cell_NCER_lz, 2, param2);
    SpriteResourceCollection_AddFrom(param0->unk_80[3], v1, search_body_shapes_anim_NANR_lz, TRUE, search_body_shapes_anim_NANR_lz, 3, param2);
    SpriteResourcesHeader_Init(&param0->unk_90, search_body_shapes_NCGR_lz, buttons_NCLR, search_body_shapes_cell_NCER_lz, search_body_shapes_anim_NANR_lz, 0xffffffff, 0xffffffff, FALSE, 2, param0->unk_80[0], param0->unk_80[1], param0->unk_80[2], param0->unk_80[3], NULL, NULL);

    v0 = SpriteResourceCollection_AddTilesFrom(param0->unk_80[0], v1, unseen_icon_NCGR_lz, TRUE, unseen_icon_NCGR_lz, NNS_G2D_VRAM_TYPE_2DMAIN, param2);

    SpriteTransfer_RequestCharAtEnd(v0);
    SpriteResource_ReleaseData(v0);
    SpriteResourceCollection_AddFrom(param0->unk_80[2], v1, unseen_icon_cell_NCER_lz, TRUE, unseen_icon_cell_NCER_lz, 2, param2);
    SpriteResourceCollection_AddFrom(param0->unk_80[3], v1, unseen_icon_anim_NANR_lz, TRUE, unseen_icon_anim_NANR_lz, 3, param2);
    SpriteResourcesHeader_Init(&param0->unk_B4, unseen_icon_NCGR_lz, buttons_NCLR, unseen_icon_cell_NCER_lz, unseen_icon_anim_NANR_lz, 0xffffffff, 0xffffffff, FALSE, 2, param0->unk_80[0], param0->unk_80[1], param0->unk_80[2], param0->unk_80[3], NULL, NULL);
}

void ov21_021D6744(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2)
{
    SpriteListTemplate v0;
    int v1;

    memset(&v0, 0, sizeof(SpriteListTemplate));
    v0.list = param1->spriteList;
    v0.resourceData = &param0->unk_90;
    v0.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v0.heapID = param2;
    v0.priority = 32;

    for (v1 = 0; v1 < 9; v1++) {
        param0->unk_00[v1] = SpriteList_Add(&v0);
        Sprite_SetAnim(param0->unk_00[v1], 0);
    }

    v0.priority = 0;

    for (v1 = 0; v1 < 9; v1++) {
        param0->unk_50[v1] = SpriteList_Add(&v0);
        Sprite_SetAnim(param0->unk_50[v1], 1);
    }

    v0.priority = 0;
    param0->unk_74 = SpriteList_Add(&v0);

    Sprite_SetAnim(param0->unk_74, 2);

    v0.priority = 0;
    v0.position.x = 56 << FX32_SHIFT;
    v0.position.y = 80 << FX32_SHIFT;
    v0.resourceData = &param0->unk_B4;

    param0->unk_7C = SpriteList_Add(&v0);

    Sprite_SetDrawFlag(param0->unk_7C, FALSE);
    Sprite_SetExplicitOAMMode(param0->unk_7C, GX_OAM_MODE_XLU);
}

void ov21_021D67EC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3)
{
    int v0;
    int v1;
    int v2;
    int v3;
    PokedexDisplayBox displayBox;
    Window *v5;
    const SpeciesCaughtStatus *pokeCaughtStatus;
    int dexIndex;

    displayBox.textMan = param1->textMan;
    displayBox.paletteProxy = param0->unk_90.paletteProxy;
    displayBox.sprite = NULL;
    displayBox.x = 0;
    displayBox.y = 0;
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = param3;

    v1 = PokedexSort_CurrentDisplayIndex(param2->unk_04) - 4;
    v2 = param0->unk_24;
    v3 = PokedexSort_NumDisplayed(param2->unk_04);

    for (v0 = 0; v0 < 9; v0++) {
        if (param0->unk_28[v2]) {
            PokedexTextManager_FreeTextData(param0->unk_28[v2]);
            param0->unk_28[v2] = NULL;
        }

        if ((v1 >= 0) && (v1 < v3)) {
            dexIndex = PokedexSort_DisplayIndexToStatusIndex(param2->unk_04, v1);

            if (dexIndex != (NATIONAL_DEX_COUNT + 1)) {
                pokeCaughtStatus = PokedexSort_StatusIndexToCaughtStatus(param2->unk_04, dexIndex);
                v5 = PokedexMain_DisplayNameNumber(param1, param2->unk_04, param3, pokeCaughtStatus->species);
                displayBox.window = v5;
                param0->unk_28[v2] = PokedexTextManager_NextTextDataNew(&displayBox, param0->unk_4C);
                PokedexTextManager_FreeWindow(v5);
            } else {
                ov21_021D6DF4(param0, param1, param3, v2, v1 + 1);
            }
        } else {
            param0->unk_28[v2] = NULL;
        }

        v2 = (v2 + 1) % 9;
        v1++;
    }
}

void ov21_021D68C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2)
{
    int dexIndex;
    int v1;
    const SpeciesCaughtStatus *pokeCaughtStatus;

    v1 = PokedexSort_CurrentDisplayIndex(param2->unk_04);
    dexIndex = PokedexSort_CurrentStatusIndex(param2->unk_04);
    pokeCaughtStatus = PokedexSort_StatusIndexToCaughtStatus(param2->unk_04, dexIndex);

    if (PokedexSort_DisplayIndexToStatusIndex(param2->unk_04, v1) == (NATIONAL_DEX_COUNT + 1)) {
        PokedexGraphics_SetPokemonCharHide(param1, 0);

        if (param0->unk_7C) {
            Sprite_SetDrawFlag(param0->unk_7C, TRUE);
        }
    } else {
        PokedexMain_DisplayPokemonSprite(param1, param2->unk_04, pokeCaughtStatus->species, 2, 56, 80);
        PokedexGraphics_SetPokemonCharHide(param1, 1);

        if (param0->unk_7C) {
            Sprite_SetDrawFlag(param0->unk_7C, FALSE);
        }
    }
}

void ov21_021D6940(UnkStruct_ov21_021D71A8 *param0)
{
    int v0;

    for (v0 = 0; v0 < 9; v0++) {
        if (param0->unk_28[v0]) {
            PokedexTextManager_FreeTextData(param0->unk_28[v0]);
        }
    }
}

void ov21_021D695C(UnkStruct_ov21_021D71A8 *param0)
{
    int v0;

    for (v0 = 0; v0 < 9; v0++) {
        Sprite_Delete(param0->unk_00[v0]);
    }

    for (v0 = 0; v0 < 9; v0++) {
        Sprite_Delete(param0->unk_50[v0]);
    }

    Sprite_Delete(param0->unk_74);
    Sprite_Delete(param0->unk_7C);
}

void ov21_021D6994(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    param0->unk_24 = 0;
    ov21_021D6ED0(param0, param1);
}

void ov21_021D69A0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    int v0;
    VecFx32 v1;
    int v2;
    int v3, v4;
    int v5;
    int v6;
    int v7;

    v0 = param0->unk_24;

    for (v2 = 0; v2 < 9; v2++) {
        if (param1->unk_08 == 1) {
            v3 = v2 + 2;
            v4 = v2 + 1;
        } else {
            v3 = v2;
            v4 = v2 + 1;
        }

        v1.x = ov21_021D6BF8(Unk_ov21_021E9D14[v3], Unk_ov21_021E9D14[v4], (64 * 10), (64 * 10) - param1->unk_0C);
        v1.y = ov21_021D6BF8(Unk_ov21_021E9D40[v3], Unk_ov21_021E9D40[v4], (64 * 10), (64 * 10) - param1->unk_0C);

        Sprite_SetPosition(param0->unk_00[v0], &v1);

        v5 = 4 - v2;

        if (v5 < 0) {
            v5 = -v5;
        }

        v6 = v5 * 2;

        if (v6 < 0) {
            v6 = -v6;
        }

        v6 += 32;

        Sprite_SetPriority(param0->unk_00[v0], v6);

        if (v2 == 4) {
            Sprite_SetExplicitPaletteOffsetAutoAdjust(param0->unk_00[v0], 0);
        } else {
            if (7 + (v5 - 1) < 9) {
                Sprite_SetExplicitPaletteOffsetAutoAdjust(param0->unk_00[v0], 7 + (v5 - 1));
            } else {
                Sprite_SetExplicitPaletteOffsetAutoAdjust(param0->unk_00[v0], 9);
            }
        }

        v0 = (v0 + 1) % 9;
    }
}

void ov21_021D6A58(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    int v0;
    int v1;
    int v2;

    v1 = PokedexSort_CurrentDisplayIndex(param1->unk_04);
    v2 = PokedexSort_NumDisplayed(param1->unk_04);

    if (param1->unk_08 == 1) {
        if ((param0->unk_24 + 1) < 9) {
            param0->unk_24++;
        } else {
            param0->unk_24 = 0;
        }

        v0 = param0->unk_24 + (9 - 1);
        v0 %= 9;

        if ((v1 + 4) >= v2) {
            Sprite_SetDrawFlag(param0->unk_00[v0], FALSE);
        } else {
            Sprite_SetDrawFlag(param0->unk_00[v0], TRUE);
        }
    } else {
        if (param1->unk_08 == 2) {
            if ((param0->unk_24 - 1) >= 0) {
                param0->unk_24--;
            } else {
                param0->unk_24 = 9 - 1;
            }

            v0 = param0->unk_24;

            if ((v1 - 4) < 0) {
                Sprite_SetDrawFlag(param0->unk_00[v0], FALSE);
            } else {
                Sprite_SetDrawFlag(param0->unk_00[v0], TRUE);
            }
        } else {
            ov21_021D6ED0(param0, param1);
        }
    }
}

void ov21_021D6AE4(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    const VecFx32 *v0;
    VecFx32 v1;
    int v2;
    int v3;
    BOOL isCaught;
    int v5;
    int v6;
    int v7;
    const SpeciesCaughtStatus *pokeCaughtStatus;
    int v9;
    int v10;
    int dexIndex;

    v6 = PokedexSort_CurrentDisplayIndex(param1->unk_04);
    v7 = PokedexSort_NumDisplayed(param1->unk_04);

    for (v2 = 0; v2 < 9; v2++) {
        v3 = (param0->unk_24 + v2) % 9;

        isCaught = 0;
        v5 = ((v6 - 4) + v2);

        if ((v5 >= 0) && (v5 < v7)) {
            dexIndex = PokedexSort_DisplayIndexToStatusIndex(param1->unk_04, v5);

            if (dexIndex != (NATIONAL_DEX_COUNT + 1)) {
                pokeCaughtStatus = PokedexSort_StatusIndexToCaughtStatus(param1->unk_04, dexIndex);

                if (pokeCaughtStatus->caughtStatus == CS_CAUGHT) {
                    isCaught = 1;
                }
            }
        }

        Sprite_SetDrawFlag(param0->unk_50[v3], isCaught);

        if (isCaught) {
            v0 = Sprite_GetPosition(param0->unk_00[v3]);

            v1.x = v0->x + (-54 * FX32_ONE);
            v1.y = v0->y;

            Sprite_SetPosition(param0->unk_50[v3], &v1);

            v10 = Sprite_GetExplicitPaletteOffset(param0->unk_00[v3]);
            Sprite_SetExplicitPaletteOffset(param0->unk_50[v3], v10);

            v9 = Sprite_GetPriority(param0->unk_00[v3]);
            v9--;
            Sprite_SetPriority(param0->unk_50[v3], v9);
        }
    }
}

void ov21_021D6B94(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    int v0 = PokedexSort_NumDisplayed(param1->unk_04);
    param0->unk_78 = FX_Div((54 * FX32_ONE), v0 << FX32_SHIFT);
}

void ov21_021D6BB0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    VecFx32 v0;
    int v1 = PokedexSort_CurrentDisplayIndex(param1->unk_04);

    v0.y = FX_Mul(param0->unk_78, v1 << FX32_SHIFT);
    v0.y += (58 * FX32_ONE);
    v0.x = (248 * FX32_ONE);

    Sprite_SetPosition(param0->unk_74, &v0);
}

fx32 ov21_021D6BF8(fx32 param0, fx32 param1, int param2, int param3)
{
    fx32 v0;

    v0 = (param1 - param0);
    v0 = FX_Mul(v0, param3 << FX32_SHIFT);
    v0 = FX_Div(v0, param2 << FX32_SHIFT);

    return v0 + param0;
}

void ov21_021D6C24(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    memset(param0, 0, sizeof(UnkStruct_ov21_021D71A8));
    param0->unk_144 = PokedexSort_CurrentDisplayIndex(param1->unk_04);
}

void ov21_021D6C44(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D6CA4(Sprite *param0, int *param1, int *param2);

void ov21_021D6CC8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D6D78(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3, int param4, int dexIndex);

void ov21_021D6DF4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3, int param4);

void ov21_021D6ED0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6F20(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);

void ov21_021D6F64(PokedexGraphicData *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6F74(const UnkStruct_ov21_021D5B68 *param0);

void ov21_021D6FB4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D7044(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D7094(PokedexGraphicData **param0, const UnkStruct_ov21_021D5B68 *param1, BOOL param2);

int ov21_021D70C0(PokedexGraphicData *param0, enum HeapID heapID);

void ov21_021D70E8(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D7124(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D7160(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D71A8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D71E4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

void ov21_021D7248(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D72D4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

void ov21_021D7394(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

BOOL ov21_021D73C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D73F0(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

BOOL ov21_021D7424(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D744C(UnkStruct_ov21_021D5B68 *param0);

void ov21_021D7464(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);

BOOL ov21_021D747C(UnkStruct_ov21_021D5B68 *param0);

BOOL ov21_021D74B0(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D7538(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D7590(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);

void ov21_021D75DC(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
