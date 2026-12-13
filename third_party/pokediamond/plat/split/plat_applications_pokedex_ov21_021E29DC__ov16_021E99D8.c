#include "applications/pokedex/ov21_021E29DC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/ov21_021E3FFC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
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

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    int unk_08;
    UnkStruct_ov21_021D5B68 *unk_0C;
    InfoMainState *unk_10;
    PokedexScreenManager *unk_14;
    PokedexScreenManager *unk_18;
    PokedexScreenManager *unk_1C;
    PokedexScreenManager *unk_20;
    PokedexScreenManager *unk_24;
    BOOL unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E2BA8;

typedef struct {
    int unk_00;
    PokedexTextData *unk_04[5];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E326C;

typedef struct {
    int *unk_00;
    UnkStruct_ov21_021E2BA8 *unk_04;
    PokedexSortData *unk_08;
    int unk_0C[6];
    BOOL unk_24;
    int unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E342C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E37CC;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E37CC unk_08;
    int unk_10;
    PokedexPanelData *unk_14;
    PokedexCursorData *unk_18;
} UnkStruct_ov21_021E37B4;

typedef struct {
    Sprite *unk_00[6];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E3900;

static UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1);
static PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1);
static void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0);
static void ov21_021E2BBC(PokedexGraphicData **param0);
static void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0);
static int ov21_021E2C20(void);
static int ov21_021E2C24(PokedexDataManager *dataMan, void *data);
static int ov21_021E2C2C(PokedexDataManager *dataMan, void *data);
static int ov21_021E2C5C(PokedexDataManager *dataMan, void *data);
static int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);
static BOOL ov21_021E2EC0(int param0);
static BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2);
static void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0);
static void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID);
static void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
static void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID);
static void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
static void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
static void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
static void ov21_021E326C(UnkStruct_ov21_021E326C *param0);
static void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);
static void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
static void ov21_021E3304(UnkStruct_ov21_021E326C *param0);
static void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);
static void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0);
static void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0);
static UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);
static PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);
static void ov21_021E342C(UnkStruct_ov21_021E342C *param0);
static void ov21_021E3440(PokedexGraphicData **param0);
static void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);
static int ov21_021E3458(void);
static int ov21_021E345C(PokedexDataManager *dataMan, void *data);
static int ov21_021E34AC(PokedexDataManager *dataMan, void *data);
static int ov21_021E3520(PokedexDataManager *dataMan, void *data);
static int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2);
static void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
static void ov21_021E3724(UnkStruct_ov21_021E342C *param0);
static void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
static void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
static void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
static void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
static void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
static void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
static void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
static void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);
static BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);
static void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0);
static void ov21_021E3C34(UnkStruct_ov21_021E342C *param0);
static void ov21_021E3C64(UnkStruct_ov21_021E342C *param0);
static void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID);
static void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
static void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
static void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
static void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0);
static void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
static void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0);

void ov21_021E29DC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E2A3C(PokedexScreenManager *param0);

BOOL ov21_021E2A54(const PokedexScreenManager *param0);

UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1);

void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E2BBC(PokedexGraphicData **param0);

void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0);

int ov21_021E2C20(void);

int ov21_021E2C24(PokedexDataManager *dataMan, void *data);

int ov21_021E2C2C(PokedexDataManager *dataMan, void *data);

int ov21_021E2C5C(PokedexDataManager *dataMan, void *data);

int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0);

BOOL ov21_021E2EC0(int param0);

BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2);

void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID);

void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);

void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID);

void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);

void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E326C(UnkStruct_ov21_021E326C *param0);

void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E3304(UnkStruct_ov21_021E326C *param0);

void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);

void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E332C(PokedexScreenManager *screenMan, PokedexApp *param1, enum HeapID heapID);

void ov21_021E338C(PokedexScreenManager *screenMan);

BOOL ov21_021E33A4(const PokedexScreenManager *screenMan);

BOOL ov21_021E33AC(const PokedexScreenManager *screenMan);

void ov21_021E33B4(PokedexScreenManager *screenMan, BOOL param1);

BOOL ov21_021E33BC(const PokedexScreenManager *screenMan);

UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);

void ov21_021E342C(UnkStruct_ov21_021E342C *param0);

void ov21_021E3440(PokedexGraphicData **param0);

void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);

int ov21_021E3458(void);

int ov21_021E345C(PokedexDataManager *dataMan, void *data);

int ov21_021E34AC(PokedexDataManager *dataMan, void *data);

int ov21_021E3520(PokedexDataManager *dataMan, void *data);

int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E3724(UnkStruct_ov21_021E342C *param0);

void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);

void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2)
{
    UnkStruct_ov21_021E37CC *v0 = param2;
    UnkStruct_ov21_021E342C *v1 = v0->unk_00;
    UnkStruct_ov21_021E37B4 *v2 = v0->unk_04;
    UnkStruct_ov21_021E2BA8 *v3 = v1->unk_04;

    v1->unk_0C[param0] = param1;

    switch (param1) {
    case TOUCH_BUTTON_PRESSED:
        v2->unk_10 = 0;
        break;
    case TOUCH_BUTTON_HELD:

        switch (param0) {
        case 5:
            ov21_021E2E00(v3);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            break;
        case 0:
            if (v3->unk_08 != 0) {
                ov21_021E3C18(v1, 0, v3->unk_08);
                ov21_021E3E8C(v2, v1);
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 1:
            if (v3->unk_08 != 1) {
                ov21_021E3C18(v1, 1, v3->unk_08);
                ov21_021E3E8C(v2, v1);
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 2:
            if (v3->unk_08 != 2) {
                ov21_021E3C18(v1, 2, v3->unk_08);
                ov21_021E3E8C(v2, v1);
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 3:
            if (v3->unk_08 != 3) {
                if (ov21_021E3C18(v1, 3, v3->unk_08)) {
                    ov21_021E3E8C(v2, v1);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                } else {
                    if (v2->unk_10 == 0) {
                        if (v3->unk_08 != 2) {
                            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                        }

                        v2->unk_10 = 1;
                    }
                }
            }
            break;
        case 4:
            if (v3->unk_08 != 4) {
                if (ov21_021E3C18(v1, 4, v3->unk_08)) {
                    ov21_021E3E8C(v2, v1);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                } else {
                    if (v2->unk_10 == 0) {
                        if (PokedexSort_CanDetectForms(v3->unk_04) == 1) {
                            if (v3->unk_08 != 2) {
                                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                            }
                        }

                        v2->unk_10 = 0;
                    }
                }
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID);

void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);

void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);

void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0);

void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0);

void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0);

void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0);

BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2);

void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C34(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C64(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0);

void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);

BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);

void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);

void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
