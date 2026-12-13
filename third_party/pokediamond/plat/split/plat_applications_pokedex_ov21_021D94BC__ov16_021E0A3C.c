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
void ov21_021DC96C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2);
void ov21_021D9A08(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2, const UnkStruct_ov21_021D9B24 *param3, enum HeapID heapID);
void ov21_021D9A4C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
void ov21_021D9A74(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021DB50C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
void ov21_021DB5DC(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
void ov21_021DB634(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
void ov21_021DB6C8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
void ov21_021DC7C0(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1);
void ov21_021DC7F4(UnkStruct_ov21_021DC96C *param0);
void ov21_021DC8B4(UnkStruct_ov21_021DC96C *param0, int param1, int param2, int param3);
void ov21_021DC8D0(UnkStruct_ov21_021DC96C *param0, int param1);
void ov21_021DC90C(UnkStruct_ov21_021DC96C *param0, int param1);
void ov21_021DC93C(UnkStruct_ov21_021DC96C *param0, int param1);
void ov21_021DB708(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID);
void ov21_021DB78C(UnkStruct_ov21_021DC96C *param0);
void ov21_021DB81C(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1, int param2, int param3);
void ov21_021DB79C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);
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
void ov21_021DBE98(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan, int param3, int param4);
void ov21_021DBE3C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2);
void ov21_021DBEC8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC04C(UnkStruct_ov21_021DC96C *param0);
void ov21_021DC068(UnkStruct_ov21_021DC96C *param0);
void ov21_021DC088(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC12C(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC1E8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021DC2A4(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);
void ov21_021D9ADC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021D9B24(UnkStruct_ov21_021D9B24 *param0);
void ov21_021D9B34(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021D9B58(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID, int param3, int param4);
void ov21_021D9B98(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021D9BB0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);
void ov21_021D9B04(UnkStruct_ov21_021D9B24 *param0);
void ov21_021D9BEC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021D9C90(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021D9D00(UnkStruct_ov21_021D9B24 *param0);
void ov21_021D9D18(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021D9CA8(UnkStruct_ov21_021D9B24 *param0);
void ov21_021D9CB8(UnkStruct_ov21_021D9B24 *param0, int param1);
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
void ov21_021DA18C(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021DA0FC(UnkStruct_ov21_021D9B24 *param0, int param1);
void ov21_021DA1C8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021DA280(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021DA2C0(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021DA308(UnkStruct_ov21_021D9B24 *param0, int param1);
void ov21_021DA38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, enum HeapID heapID);
void ov21_021DA41C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021DA514(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021DB3C8(UnkStruct_ov21_021D9B24 *param0);
void ov21_021DB3E0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
void ov21_021DB3EC(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID, int param2, int param3);
void ov21_021DB428(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021DB2FC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1);
void ov21_021DB38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3);
void ov21_021DB468(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID);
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
void ov21_021DB480(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);
void ov21_021DB49C(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2);
void ov21_021DB4D4(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1);
BOOL ov21_021DB4E4(UnkStruct_ov21_021D95CC *param0, BOOL param1);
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

void ov21_021DA534(PokedexCursorData *param0, int param1)
{
    int v0, v1;
    int v2, v3;

    switch (param1) {
    case 0:
        v0 = 212;
        v1 = 16;
        v2 = 28;
        v3 = 16;
        break;
    case 1:
        v0 = 224;
        v1 = 48;
        v2 = 44;
        v3 = 16;
        break;
    case 2:
        v0 = 224;
        v1 = 80;
        v2 = 44;
        v3 = 16;
        break;
    case 3:
        v0 = 224;
        v1 = 112;
        v2 = 44;
        v3 = 16;
        break;
    case 4:
        v0 = 224;
        v1 = 144;
        v2 = 44;
        v3 = 16;
        break;
    case 5:
        v0 = 212;
        v1 = 176;
        v2 = 60;
        v3 = 16;
        break;
    }

    PokedexPanel_InitCursorData(param0, v0, v1, v2, v3, 0, 0, param1);
}

void ov21_021DA5A8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 1:
                param0->unk_80 = 1;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            case 2:
                param0->unk_80 = 2;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            case 3:
                param0->unk_80 = 3;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            case 4:
                param0->unk_80 = 4;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            case 5:
                param0->unk_80 = 5;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            case 0:
                param0->unk_80 = 0;
                param0->unk_2C[param0->unk_80] = 2;
                break;
            default:
                break;
            }

            param0->unk_94++;
        }
    } else {
        param0->unk_94 = 0;
        param0->unk_8C = 0;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        param0->unk_80 = 0;
        param0->unk_2C[param0->unk_80] = 2;
    }
}

void ov21_021DA6B0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    int v0, v1;
    int v2, v3;
    int v4;
    int v5;

    param0->unk_1C = Heap_Alloc(heapID, sizeof(PokedexCursorData) * (3 * 6));

    for (v0 = 0; v0 < 6; v0++) {
        v3 = 16 + (v0 * (48 - 16));

        for (v1 = 0; v1 < 3; v1++) {
            v2 = 48 + (v1 * (128 - 48));
            v5 = 6 + (v0 * (3 - 1)) + v1;

            switch (v0) {
            case 0:
                if (v1 == (3 - 1)) {
                    v5 = 0;
                } else {
                    v4 = 1;
                }
                break;
            case 1:
                if (v1 == (3 - 1)) {
                    v5 = 1;
                } else {
                    v4 = 0;
                }
                break;
            case 2:
                if (v1 == (3 - 1)) {
                    v5 = 2;
                } else {
                    v4 = 0;
                }
                break;
            case 3:
                if (v1 == (3 - 1)) {
                    v5 = 3;
                } else {
                    v4 = 0;
                }
                break;
            case 4:
                if (v1 == (3 - 1)) {
                    v5 = 4;
                } else {
                    v4 = 1;
                }
                break;
            case 5:
                if (v1 == (3 - 1)) {
                    v5 = 5;
                } else {
                    v4 = 1;
                }
                break;
            }

            if (v1 < (3 - 1)) {
                PokedexPanel_InitCursorData(&param0->unk_1C[(v0 * 3) + v1], v2, v3, 60, 16, v4, v4, v5);
            } else {
                ov21_021DA534(&param0->unk_1C[(v0 * 3) + v1], v5);
            }
        }
    }

    param0->unk_18 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_18, param0->unk_1C, 3, 6);
}

void ov21_021DA7B0(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 8:
                param0->unk_84 = 0;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 9:
                param0->unk_84 = 1;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 10:
                param0->unk_84 = 2;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 11:
                param0->unk_84 = 3;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 12:
                param0->unk_84 = 4;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 13:
                param0->unk_84 = 5;
                param0->unk_44[param0->unk_84] = 2;
                break;
            default:
                break;
            }
        }
    } else {
        param0->unk_8C = 0;
    }
}

void ov21_021DA888(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    int v0, v1;
    int v2, v3;
    int v4;
    int v5;

    param0->unk_1C = Heap_Alloc(heapID, sizeof(PokedexCursorData) * (3 * 6));

    for (v0 = 0; v0 < 6; v0++) {
        v3 = 16 + (v0 * (48 - 16));

        for (v1 = 0; v1 < 3; v1++) {
            v2 = 48 + (v1 * (128 - 48));
            v5 = 6 + (v0 * 2) + v1;

            switch (v0) {
            case 0:
                if (v1 == (3 - 1)) {
                    v5 = 0;
                } else {
                    v4 = 0;
                }
                break;
            case 1:
                if (v1 == (3 - 1)) {
                    v5 = 1;
                } else {
                    v4 = 0;
                }
                break;
            case 2:
                if (v1 == (3 - 1)) {
                    v5 = 2;
                } else {
                    v4 = 0;
                }
                break;
            case 3:
                if (v1 == (3 - 1)) {
                    v5 = 3;
                } else {
                    v4 = 0;
                }
                break;
            case 4:
                if (v1 == (3 - 1)) {
                    v5 = 4;
                } else {
                    v4 = 0;
                }
                break;
            case 5:
                if (v1 == (3 - 1)) {
                    v5 = 5;
                } else {
                    v4 = 1;
                }
                break;
            }

            if (v1 < (3 - 1)) {
                PokedexPanel_InitCursorData(&param0->unk_1C[(v0 * 3) + v1], v2, v3, 60, 16, v4, v4, v5);
            } else {
                ov21_021DA534(&param0->unk_1C[(v0 * 3) + v1], v5);
            }
        }
    }

    param0->unk_18 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_18, param0->unk_1C, 3, 6);
}

void ov21_021DA988(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 6:
                param0->unk_84 = 0;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 7:
                param0->unk_84 = 1;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 8:
                param0->unk_84 = 2;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 9:
                param0->unk_84 = 3;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 10:
                param0->unk_84 = 4;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 11:
                param0->unk_84 = 5;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 12:
                param0->unk_84 = 6;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 13:
                param0->unk_84 = 7;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 14:
                param0->unk_84 = 8;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 15:
                param0->unk_84 = 9;
                param0->unk_44[param0->unk_84] = 2;
                break;
            default:
                break;
            }
        }
    } else {
        param0->unk_8C = 0;
    }
}

void ov21_021DAAD4(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    int v0, v1;
    int v2, v3;
    int v4, v5;
    int v6;
    int v7;

    param0->unk_1C = Heap_Alloc(heapID, sizeof(PokedexCursorData) * (3 * 6));

    for (v0 = 0; v0 < 6; v0++) {
        v3 = 16 + (v0 * (48 - 16));

        for (v1 = 0; v1 < 3; v1++) {
            v2 = 48 + (v1 * (128 - 48));
            v7 = 6 + (v0 * 2) + v1;

            switch (v0) {
            case 0:
                if (v1 == (3 - 1)) {
                    v7 = 0;
                } else {
                    v6 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 1:
                if (v1 == (3 - 1)) {
                    v7 = 1;
                } else {
                    v6 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 2:
                if (v1 == (3 - 1)) {
                    v7 = 2;
                } else {
                    v6 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 3:
                if (v1 == (3 - 1)) {
                    v7 = 3;
                } else {
                    v6 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 4:
                if (v1 == (3 - 1)) {
                    v7 = 4;
                } else {
                    v6 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 5:
                if (v1 == (3 - 1)) {
                    v7 = 5;
                } else {
                    if (v1 == 0) {
                        v6 = 0;
                        v4 = 16;
                        v5 = 16;
                        v2 = (48 - 24);
                    } else {
                        v6 = 1;
                        v4 = 60;
                        v5 = 16;
                    }
                }
                break;
            }

            if (v1 < (3 - 1)) {
                PokedexPanel_InitCursorData(&param0->unk_1C[(v0 * 3) + v1], v2, v3, v4, v5, v6, v6, v7);
            } else {
                ov21_021DA534(&param0->unk_1C[(v0 * 3) + v1], v7);
            }
        }
    }

    param0->unk_18 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_18, param0->unk_1C, 3, 6);
}

void ov21_021DAC08(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 6:
                param0->unk_84 = 0;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 7:
                param0->unk_84 = 1;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 8:
                param0->unk_84 = 2;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 9:
                param0->unk_84 = 3;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 10:
                param0->unk_84 = 4;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 11:
                param0->unk_84 = 5;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 12:
                param0->unk_84 = 6;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 13:
                param0->unk_84 = 7;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 14:
                param0->unk_84 = 8;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 15:
                param0->unk_84 = 9;
                param0->unk_44[param0->unk_84] = 2;
                param0->unk_8C = 1;
                break;
            case 16:
                param0->unk_84 = 10;
                param0->unk_44[param0->unk_84] = 2;
                break;
            default:
                break;
            }
        }
    } else {
        param0->unk_8C = 0;
    }
}

void ov21_021DAD74(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    int v0, v1;
    int v2, v3;
    int v4, v5;
    int v6, v7;
    int v8;

    param0->unk_1C = Heap_Alloc(heapID, sizeof(PokedexCursorData) * (3 * 6));

    for (v0 = 0; v0 < 6; v0++) {
        v3 = 16 + (v0 * (48 - 16));

        for (v1 = 0; v1 < 3; v1++) {
            v2 = 48 + (v1 * (128 - 48));
            v8 = 6 + (v0 * 2) + v1;

            switch (v0) {
            case 0:
                if (v1 == (3 - 1)) {
                    v8 = 0;
                } else {
                    v6 = 0;
                    v7 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 1:
                if (v1 == (3 - 1)) {
                    v8 = 1;
                } else {
                    v6 = 0;
                    v7 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 2:
                if (v1 == (3 - 1)) {
                    v8 = 2;
                } else {
                    v6 = 0;
                    v7 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 3:
                if (v1 == (3 - 1)) {
                    v8 = 3;
                } else {
                    v6 = 0;
                    v7 = 0;
                    v4 = 60;
                    v5 = 16;
                }
                break;
            case 4:
                if (v1 == (3 - 1)) {
                    v8 = 4;
                } else {
                    if (v1 == 0) {
                        v6 = 1;
                        v7 = 2;
                        v4 = 60;
                        v5 = 16;
                    } else {
                        v6 = 0;
                        v7 = 0;
                        v4 = 60;
                        v5 = 16;
                    }
                }
                break;
            case 5:
                if (v1 == (3 - 1)) {
                    v8 = 5;
                } else {
                    if (v1 == 0) {
                        v6 = 0;
                        v7 = 0;
                        v4 = 16;
                        v5 = 16;
                        v2 = (48 - 24);
                    } else {
                        v6 = 1;
                        v7 = 1;
                        v4 = 60;
                        v5 = 16;
                    }
                }
                break;
            }

            if (v1 < (3 - 1)) {
                PokedexPanel_InitCursorData(&param0->unk_1C[(v0 * 3) + v1], v2, v3, v4, v5, v6, v7, v8);
            } else {
                ov21_021DA534(&param0->unk_1C[(v0 * 3) + v1], v8);
            }
        }
    }

    param0->unk_18 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_18, param0->unk_1C, 3, 6);
}

void ov21_021DAED8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 6:
                param0->unk_84 = 0;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 7:
                param0->unk_84 = 1;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 8:
                param0->unk_84 = 2;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 9:
                param0->unk_84 = 3;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 10:
                param0->unk_84 = 4;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 11:
                param0->unk_84 = 5;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 12:
                param0->unk_84 = 6;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 13:
                param0->unk_84 = 7;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 15:
                param0->unk_84 = 8;
                param0->unk_44[param0->unk_84] = 2;
                param0->unk_8C = 1;
                break;
            case 16:
                param0->unk_84 = 9;
                param0->unk_44[param0->unk_84] = 2;
                break;
            default:
                break;
            }
        }
    } else {
        param0->unk_8C = 0;
    }
}

void ov21_021DB02C(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    int v0, v1;
    int v2, v3;
    int v4;
    int v5;

    param0->unk_1C = Heap_Alloc(heapID, sizeof(PokedexCursorData) * (4 * 6));

    for (v0 = 0; v0 < 6; v0++) {
        v3 = 16 + (v0 * (48 - 16));

        for (v1 = 0; v1 < 4; v1++) {
            v2 = 28 + (v1 * 56);
            v5 = 6 + (v0 * (4 - 1)) + v1;

            switch (v0) {
            case 0:
                if (v1 == (4 - 1)) {
                    v5 = 0;
                } else {
                    v4 = 0;
                }
                break;
            case 1:
                if (v1 == (4 - 1)) {
                    v5 = 1;
                } else {
                    v4 = 0;
                }
                break;
            case 2:
                if (v1 == (4 - 1)) {
                    v5 = 2;
                } else {
                    v4 = 0;
                }
                break;
            case 3:
                if (v1 == (4 - 1)) {
                    v5 = 3;
                } else {
                    v4 = 0;
                }
                break;
            case 4:
                if (v1 == (4 - 1)) {
                    v5 = 4;
                } else {
                    v4 = 0;
                }
                break;
            case 5:
                if (v1 == (4 - 1)) {
                    v5 = 5;
                } else {
                    v4 = 1;
                }
                break;
            }

            if (v1 < (4 - 1)) {
                PokedexPanel_InitCursorData(&param0->unk_1C[(v0 * 4) + v1], v2, v3, 32, 20, v4, v4, v5);
            } else {
                ov21_021DA534(&param0->unk_1C[(v0 * 4) + v1], v5);
            }
        }
    }

    param0->unk_18 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_18, param0->unk_1C, 4, 6);
}

void ov21_021DB12C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.heldKeys & PAD_BUTTON_A) {
        if (param0->unk_8C == 0) {
            switch (PokedexPanel_GetCurrentButton(param0->unk_18)) {
            case 6:
                param0->unk_84 = 0;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 7:
                param0->unk_84 = 1;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 8:
                param0->unk_84 = 2;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 9:
                param0->unk_84 = 3;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 10:
                param0->unk_84 = 4;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 11:
                param0->unk_84 = 5;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 12:
                param0->unk_84 = 6;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 13:
                param0->unk_84 = 7;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 14:
                param0->unk_84 = 8;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 15:
                param0->unk_84 = 9;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 16:
                param0->unk_84 = 10;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 17:
                param0->unk_84 = 11;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 18:
                param0->unk_84 = 12;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 19:
                param0->unk_84 = 13;
                param0->unk_44[param0->unk_84] = 2;
                break;
            case 20:
                param0->unk_84 = 14;
                param0->unk_44[param0->unk_84] = 2;
                break;
            default:
                break;
            }
        }
    } else {
        param0->unk_8C = 0;
    }
}

void ov21_021DB2FC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    if (gSystem.pressedKeys & PAD_KEY_RIGHT) {
        PokedexPanel_Move(param0->unk_18, 0, 1);
        param0->unk_8C = 1;
    }

    if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        PokedexPanel_Move(param0->unk_18, 0, -1);
        param0->unk_8C = 1;
    }

    if (gSystem.pressedKeys & PAD_KEY_UP) {
        PokedexPanel_Move(param0->unk_18, 1, -1);
        param0->unk_8C = 1;
    }

    if (gSystem.pressedKeys & PAD_KEY_DOWN) {
        PokedexPanel_Move(param0->unk_18, 1, 1);
        param0->unk_8C = 1;
    }

    ov21_021DA5A8(param0, param1);
    ov21_021DB38C(param0, param1, param0->unk_24, param0->unk_28);
}

void ov21_021DB38C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3)
{
    switch (param2) {
    case 0:
        ov21_021DA7B0(param0, param1);
        break;
    case 1:
        ov21_021DA988(param0, param1);
        break;
    case 2:
        if (param3 == 0) {
            ov21_021DAC08(param0, param1);
        } else {
            ov21_021DAED8(param0, param1);
        }
        break;
    case 3:
        ov21_021DB12C(param0, param1);
        break;
    default:
        break;
    }
}

void ov21_021DB3C8(UnkStruct_ov21_021D9B24 *param0)
{
    Heap_Free(param0->unk_1C);
    PokedexPanel_Free(param0->unk_18);
    param0->unk_18 = NULL;
    param0->unk_1C = NULL;
}

void ov21_021DB3E0(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    ov21_021DB3EC(param0, heapID, param0->unk_24, param0->unk_28);
}

void ov21_021DB3EC(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID, int param2, int param3)
{
    switch (param2) {
    case 0:
        ov21_021DA6B0(param0, heapID);
        break;
    case 1:
        ov21_021DA888(param0, heapID);
        break;
    case 2:
        if (param3 == 0) {
            ov21_021DAAD4(param0, heapID);
        } else {
            ov21_021DAD74(param0, heapID);
        }
        break;
    case 3:
        ov21_021DB02C(param0, heapID);
        break;
    default:
        break;
    }
}

void ov21_021DB428(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0;

    switch (param0->unk_24) {
    case 0:
        v0 = 1;
        break;
    case 1:
        v0 = 2;
        break;
    case 2:
        v0 = 3;
        break;
    case 3:
        v0 = 4;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    PokedexPanel_Move(param0->unk_18, 4, v0);
}

void ov21_021DB468(UnkStruct_ov21_021D9B24 *param0, enum HeapID heapID)
{
    ov21_021DB3C8(param0);
    ov21_021DB3EC(param0, heapID, param0->unk_24, param0->unk_28);
}

void ov21_021DB480(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1, const UnkStruct_ov21_021D95B8 *param2)
{
    PokedexGraphics_GoToCurrentButton(param1->unk_18, param0->unk_00);
    ov21_021DB49C(param0, param1, param2);
}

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

void ov21_021DC12C(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);

void ov21_021DC1E8(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);

void ov21_021DC2A4(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan);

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
