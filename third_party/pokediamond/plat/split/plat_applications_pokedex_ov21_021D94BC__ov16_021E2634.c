#include "applications/pokedex/ov21_021D94BC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_search.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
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

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    PokedexScreenManager *unk_08;
    PokedexScreenManager *unk_0C;
} UnkStruct_ov21_021D95B8;

typedef struct {
    PokedexGraphicData *unk_00;
    int unk_04;
    BOOL *unk_08;
} UnkStruct_ov21_021D95CC;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021D9D18;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    TouchScreenActions *unk_08;
    TouchScreenHitTable *unk_0C;
    UnkStruct_ov21_021D9D18 unk_10;
    PokedexPanelData *unk_18;
    PokedexCursorData *unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2C[6];
    int unk_44[15];
    int unk_80;
    int unk_84;
    int unk_88;
    BOOL unk_8C;
    BOOL unk_90;
    int unk_94;
    BOOL unk_98;
} UnkStruct_ov21_021D9B24;

typedef struct {
    Sprite *unk_00[6];
    PokedexTextData *unk_18[6];
    Sprite *unk_30[15];
    PokedexTextData *unk_6C[15];
    Sprite *unk_A8[15];
    SpriteResource *unk_E4[4];
    SpriteResource *unk_F4[4];
    int unk_104;
    int unk_108;
    SpriteTransformation unk_10C;
    int unk_12C;
    int unk_130;
    BOOL *unk_134;
} UnkStruct_ov21_021DC96C;

static UnkStruct_ov21_021D95B8 *ov21_021D9534(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D95CC *ov21_021D957C(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D4660 *ov21_021D95B4(enum HeapID heapID, PokedexApp *param1);
static void ov21_021D95B8(UnkStruct_ov21_021D95B8 *param0);
static void ov21_021D95CC(UnkStruct_ov21_021D95CC *param0);
static void ov21_021D95E0(UnkStruct_ov21_021D4660 *param0);
static int ov21_021D95E4(void);
static int ov21_021D95E8(PokedexDataManager *dataMan, void *data);
static int ov21_021D964C(PokedexDataManager *dataMan, void *data);
static int ov21_021D9780(PokedexDataManager *dataMan, void *data);
static int ov21_021D97A0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021D9830(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021D9960(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void ov21_021DC96C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2);
static void ov21_021D9A08(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2, const UnkStruct_ov21_021D9B24 *param3, enum HeapID heapID);
static void ov21_021D9A4C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
static void ov21_021D9A74(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021DB50C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
static void ov21_021DB5DC(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
static void ov21_021DB634(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
static void ov21_021DB6C8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
static void ov21_021DC7C0(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
static void ov21_021DC7F4(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DC8B4(UnkStruct_ov21_021DC96C *param0, int param1, int param2, int param3);
static void ov21_021DC8D0(UnkStruct_ov21_021DC96C *param0, int param1);
static void ov21_021DC90C(UnkStruct_ov21_021DC96C *param0, int param1);
static void ov21_021DC93C(UnkStruct_ov21_021DC96C *param0, int param1);
static void ov21_021DB708(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
static void ov21_021DB78C(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DB81C(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1, int param2, int param3);
static void ov21_021DB79C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);
static void ov21_021DB858(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DB90C(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DB924(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DB944(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DB9B4(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DBA24(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DBAB8(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DBB74(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);
static void ov21_021DBBE4(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
static void ov21_021DBDA0(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DBDC8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
static void ov21_021DBE2C(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DBE98(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan, int param3, int param4);
static void ov21_021DBE3C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);
static void ov21_021DBEC8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
static void ov21_021DC04C(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DC068(UnkStruct_ov21_021DC96C *param0);
static void ov21_021DC088(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC12C(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC1E8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC2A4(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
static void ov21_021D9ADC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021D9B24(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9B34(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021D9B58(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID, int param3, int param4);
static void ov21_021D9B98(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021D9BB0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);
static void ov21_021D9B04(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9BEC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021D9C90(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021D9D00(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9D18(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021D9CA8(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9CB8(UnkStruct_ov21_021D9B24 *param0, int param1);
static void ov21_021D9D50(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9D68(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021D9D78(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021D9E08(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021D9E90(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021D9EB4(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021D9F44(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021D9FF8(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021DA018(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021DA0BC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DA18C(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021DA0FC(UnkStruct_ov21_021D9B24 *param0, int param1);
static void ov21_021DA1C8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021DA280(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DA2C0(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021DA308(UnkStruct_ov21_021D9B24 *param0, int param1);
static void ov21_021DA38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
static void ov21_021DA41C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DA514(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021DB3C8(UnkStruct_ov21_021D9B24 *param0);
static void ov21_021DB3E0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DB3EC(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID, int param2, int param3);
static void ov21_021DB428(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DB2FC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DB38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);
static void ov21_021DB468(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DA534(PokedexCursorData *param0, int param1);
static void ov21_021DA5A8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DA6B0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DA7B0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DA888(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DA988(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DAAD4(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DAC08(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DAD74(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DAED8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DB02C(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
static void ov21_021DB12C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DB480(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);
static void ov21_021DB49C(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);
static void ov21_021DB4D4(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1);
static BOOL ov21_021DB4E4(UnkStruct_ov21_021D95CC *param0, BOOL param1);
static void ov21_021DC35C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC368(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC380(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);
static void ov21_021DC3BC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC48C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC4F8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC57C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC600(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
static void ov21_021DC67C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2);
static void ov21_021DC720(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021D94BC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021D951C(PokedexScreenManager *param0);

UnkStruct_ov21_021D95B8 *ov21_021D9534(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D95CC *ov21_021D957C(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021D95B4(enum HeapID heapID, PokedexApp *param1);

void ov21_021D95B8(UnkStruct_ov21_021D95B8 *param0);

void ov21_021D95CC(UnkStruct_ov21_021D95CC *param0);

void ov21_021D95E0(UnkStruct_ov21_021D4660 *param0);

int ov21_021D95E4(void);

int ov21_021D95E8(PokedexDataManager *dataMan, void *data);

int ov21_021D964C(PokedexDataManager *dataMan, void *data);

int ov21_021D9780(PokedexDataManager *dataMan, void *data);

int ov21_021D97A0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D9830(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D9960(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021D9A08(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2, const UnkStruct_ov21_021D9B24 *param3, enum HeapID heapID);

void ov21_021D9A4C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);

void ov21_021D9A74(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9ADC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9B04(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9B24(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9B34(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9B58(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID, int param3, int param4);

void ov21_021D9B98(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021D9BB0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);

void ov21_021D9BEC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9C90(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021D9CA8(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9CB8(UnkStruct_ov21_021D9B24 *param0, int param1);

void ov21_021D9D00(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9D18(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021D9D50(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9D68(UnkStruct_ov21_021D9B24 *param0);

void ov21_021D9D78(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9E08(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021D9E90(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021D9EB4(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021D9F44(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021D9FF8(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DA018(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021DA0BC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DA0FC(UnkStruct_ov21_021D9B24 *param0, int param1);

void ov21_021DA18C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DA1C8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021DA280(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DA2C0(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DA308(UnkStruct_ov21_021D9B24 *param0, int param1);

void ov21_021DA38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);

void ov21_021DA41C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DA514(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DA534(PokedexCursorData *param0, int param1);

void ov21_021DA5A8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DA6B0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DA7B0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DA888(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DA988(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DAAD4(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DAC08(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DAD74(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DAED8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DB02C(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DB12C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DB2FC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DB38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);

void ov21_021DB3C8(UnkStruct_ov21_021D9B24 *param0);

void ov21_021DB3E0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DB3EC(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID, int param2, int param3);

void ov21_021DB428(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DB468(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);

void ov21_021DB480(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);

void ov21_021DB49C(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);

void ov21_021DB4D4(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1);

BOOL ov21_021DB4E4(UnkStruct_ov21_021D95CC *param0, BOOL param1);

void ov21_021DB50C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);

void ov21_021DB5DC(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);

void ov21_021DB634(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);

void ov21_021DB6C8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);

void ov21_021DB708(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);

void ov21_021DB78C(UnkStruct_ov21_021DC96C *param0);

void ov21_021DB79C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);

void ov21_021DB81C(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1, int param2, int param3);

void ov21_021DB858(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DB90C(UnkStruct_ov21_021DC96C *param0);

void ov21_021DB924(UnkStruct_ov21_021DC96C *param0);

void ov21_021DB944(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DB9B4(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DBA24(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DBAB8(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DBB74(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1);

void ov21_021DBBE4(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);

void ov21_021DBDA0(UnkStruct_ov21_021DC96C *param0);

void ov21_021DBDC8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);

void ov21_021DBE2C(UnkStruct_ov21_021DC96C *param0);

void ov21_021DBE3C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);

void ov21_021DBE98(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan, int param3, int param4);

void ov21_021DBEC8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);

void ov21_021DC04C(UnkStruct_ov21_021DC96C *param0);

void ov21_021DC068(UnkStruct_ov21_021DC96C *param0);

void ov21_021DC088(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);

void ov21_021DC12C(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan)
{
    Window *v0;
    int v1;
    int v2, v3;
    int entryID;
    u32 v5;

    v1 = PlttTransfer_GetPlttOffset(displayBox->paletteProxy, NNS_G2D_VRAM_TYPE_2DSUB);

    for (v2 = 0; v2 < 10; v2++) {
        v0 = PokedexTextManager_NewWindow(textMan, 10, 2);

        switch (v2) {
        case 0:
            entryID = pl_msg_pokedex_abc;
            break;
        case 1:
            entryID = pl_msg_pokedex_def;
            break;
        case 2:
            entryID = pl_msg_pokedex_ghi;
            break;
        case 3:
            entryID = pl_msg_pokedex_jkl;
            break;
        case 4:
            entryID = pl_msg_pokedex_mno;
            break;
        case 5:
            entryID = pl_msg_pokedex_pqr;
            break;
        case 6:
            entryID = pl_msg_pokedex_stu;
            break;
        case 7:
            entryID = pl_msg_pokedex_vwx;
            break;
        case 8:
            entryID = pl_msg_pokedex_yz;
            break;
        case 9:
            entryID = 115;
            break;
        }

        v5 = PokedexTextManager_DisplayMessage(textMan, v0, 0x266, entryID, 0, 0);

        displayBox->x = -v5 / 2;
        displayBox->window = v0;
        displayBox->sprite = param0->unk_30[v2];
        displayBox->y = -6;
        param0->unk_6C[v2] = PokedexTextManager_NextTextData(displayBox);

        TextOBJ_SetSpritesDrawFlag(param0->unk_6C[v2]->fontOAM, v1 + 0xB);
        PokedexTextManager_FreeWindow(v0);
    }
}

void ov21_021DC1E8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan)
{
    Window *v0;
    int v1;
    int v2, v3;
    int entryID;
    u32 v5;

    v1 = PlttTransfer_GetPlttOffset(displayBox->paletteProxy, NNS_G2D_VRAM_TYPE_2DSUB);

    for (v2 = 0; v2 < 10; v2++) {
        v0 = PokedexTextManager_NewWindow(textMan, 10, 2);

        switch (v2) {
        case 0:
            entryID = pl_msg_pokedex_normal;
            break;
        case 1:
            entryID = pl_msg_pokedex_fight;
            break;
        case 2:
            entryID = pl_msg_pokedex_flying;
            break;
        case 3:
            entryID = pl_msg_pokedex_poison;
            break;
        case 4:
            entryID = pl_msg_pokedex_ground;
            break;
        case 5:
            entryID = pl_msg_pokedex_rock;
            break;
        case 6:
            entryID = pl_msg_pokedex_bug;
            break;
        case 7:
            entryID = pl_msg_pokedex_ghost;
            break;
        case 8:
            entryID = pl_msg_pokedex_steel;
            break;
        case 9:
            entryID = 116;
            break;
        }

        v5 = PokedexTextManager_DisplayMessage(textMan, v0, 0x266, entryID, 0, 0);

        displayBox->x = -v5 / 2;
        displayBox->window = v0;
        displayBox->sprite = param0->unk_30[v2];
        displayBox->y = -6;
        param0->unk_6C[v2] = PokedexTextManager_NextTextData(displayBox);

        TextOBJ_SetSpritesDrawFlag(param0->unk_6C[v2]->fontOAM, v1 + 0xB);
        PokedexTextManager_FreeWindow(v0);
    }
}

void ov21_021DC2A4(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan)
{
    Window *v0;
    int v1;
    int v2, v3;
    int entryID;
    u32 v5;

    v1 = PlttTransfer_GetPlttOffset(displayBox->paletteProxy, NNS_G2D_VRAM_TYPE_2DSUB);

    for (v2 = 0; v2 < 9; v2++) {
        v0 = PokedexTextManager_NewWindow(textMan, 10, 2);

        switch (v2) {
        case 0:
            entryID = pl_msg_pokedex_fire;
            break;
        case 1:
            entryID = pl_msg_pokedex_water;
            break;
        case 2:
            entryID = pl_msg_pokedex_grass;
            break;
        case 3:
            entryID = pl_msg_pokedex_electric;
            break;
        case 4:
            entryID = pl_msg_pokedex_psychic;
            break;
        case 5:
            entryID = pl_msg_pokedex_ice;
            break;
        case 6:
            entryID = pl_msg_pokedex_dragon;
            break;
        case 7:
            entryID = pl_msg_pokedex_dark;
            break;
        case 8:
            entryID = 116;
            break;
        }

        v5 = PokedexTextManager_DisplayMessage(textMan, v0, 0x266, entryID, 0, 0);

        displayBox->x = -v5 / 2;
        displayBox->window = v0;
        displayBox->sprite = param0->unk_30[v2];
        displayBox->y = -6;
        param0->unk_6C[v2] = PokedexTextManager_NextTextData(displayBox);

        TextOBJ_SetSpritesDrawFlag(param0->unk_6C[v2]->fontOAM, v1 + 0xB);
        PokedexTextManager_FreeWindow(v0);
    }
}

void ov21_021DC35C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC368(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC380(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);

void ov21_021DC3BC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC48C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC4F8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC57C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC600(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC67C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2);

void ov21_021DC720(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);

void ov21_021DC7C0(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);

void ov21_021DC7F4(UnkStruct_ov21_021DC96C *param0);

void ov21_021DC8B4(UnkStruct_ov21_021DC96C *param0, int param1, int param2, int param3);

void ov21_021DC8D0(UnkStruct_ov21_021DC96C *param0, int param1);

void ov21_021DC90C(UnkStruct_ov21_021DC96C *param0, int param1);

void ov21_021DC93C(UnkStruct_ov21_021DC96C *param0, int param1);

void ov21_021DC96C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2);
