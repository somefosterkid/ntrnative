#include "applications/pokedex/ov21_021E1924.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    InfoMainState *unk_08;
    PokedexScreenManager *unk_0C;
    PokedexScreenManager *unk_10;
    const PokedexScreenManager *unk_14;
} UnkStruct_ov21_021E1A7C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E1E8C;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E1E8C unk_08;
    int unk_10;
    int unk_14[8];
    int unk_34;
    u32 unk_38;
} UnkStruct_ov21_021E1E74;

typedef struct {
    Sprite *unk_00[8];
    PokedexTextData *unk_20[8];
    SpriteResource *unk_40[4];
    Sprite *unk_50[8];
    SpriteResource *unk_70[4];
    int unk_80[8];
    void *unk_A0[8];
    u32 unk_C0;
} UnkStruct_ov21_021E2588;

static UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1);
static PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1);
static void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0);
static void ov21_021E1A90(PokedexGraphicData **param0);
static void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0);
static int ov21_021E1ACC(void);
static int ov21_021E1AD0(PokedexDataManager *dataMan, void *data);
static int ov21_021E1B14(PokedexDataManager *dataMan, void *data);
static int ov21_021E1B54(PokedexDataManager *dataMan, void *data);
static int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);
static void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);
static void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
static BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
static void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID);
static void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
static void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0);
static void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);
static void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
static void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);
static void ov21_021E29A4(Sprite *param0, int param1, int param2);
static void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
static void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
static void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
static void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID);
static void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
static void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E2458(UnkStruct_ov21_021E2588 *param0);
void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
static void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);
static void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);
static void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
static void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

extern u32 const Unk_ov21_021E9D80[(7 - 2 + 1)];

extern u32 const Unk_ov21_021E9D98[(7 - 2 + 1)];

void ov21_021E1924(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E1984(PokedexScreenManager *param0);

UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1);

void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0);

void ov21_021E1A90(PokedexGraphicData **param0);

void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0);

int ov21_021E1ACC(void);

int ov21_021E1AD0(PokedexDataManager *dataMan, void *data);

int ov21_021E1B14(PokedexDataManager *dataMan, void *data);

int ov21_021E1B54(PokedexDataManager *dataMan, void *data);

int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID);

void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0);

void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);

void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E2458(UnkStruct_ov21_021E2588 *param0);

void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2)
{
    Window *v0;
    PokedexDisplayBox displayBox;
    SpriteResource *v2;
    PokedexGraphicData *v3 = *param1;
    int v4;
    int v5;

    GF_ASSERT(param0->unk_00[0]);

    v2 = SpriteResourceCollection_Find(v3->spriteResourceCollection[1], info_NCLR + 2100);

    displayBox.textMan = v3->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(v2, NULL);
    displayBox.y = -6;
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    displayBox.heapID = param2;

    v4 = PlttTransfer_GetPlttOffset(displayBox.paletteProxy, NNS_G2D_VRAM_TYPE_2DSUB);
    v0 = PokedexTextManager_NewWindow(v3->textMan, 8, 4);

    PokedexTextManager_DisplayMessage(v3->textMan, v0, 0x266, pl_msg_pokedex_next, 0, 0);

    displayBox.window = v0;
    displayBox.sprite = param0->unk_00[0];
    displayBox.x = -32;

    param0->unk_20[0] = PokedexTextManager_NextTextData(&displayBox);

    TextOBJ_SetSpritesDrawFlag(param0->unk_20[0]->fontOAM, v4 + 4);
    PokedexTextManager_FreeWindow(v0);

    v0 = PokedexTextManager_NewWindow(v3->textMan, 8, 4);

    {
        u32 v6 = PokedexTextManager_DisplayMessage(v3->textMan, v0, 0x266, pl_msg_pokedex_back, 0, 0);
        displayBox.x = 32 - v6;
    }

    displayBox.window = v0;
    displayBox.sprite = param0->unk_00[1];

    param0->unk_20[1] = PokedexTextManager_NextTextData(&displayBox);

    TextOBJ_SetSpritesDrawFlag(param0->unk_20[1]->fontOAM, v4 + 4);
    PokedexTextManager_FreeWindow(v0);

    for (v5 = 2; v5 < 8; v5++) {
        param0->unk_20[v5] = NULL;
    }
}

void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);

void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);

void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);

void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);

void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);

void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E29A4(Sprite *param0, int param1, int param2);
