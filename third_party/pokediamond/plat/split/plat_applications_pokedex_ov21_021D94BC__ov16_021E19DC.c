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

void ov21_021DB4D4(UnkStruct_ov21_021D95CC *param0, const UnkStruct_ov21_021D9B24 *param1)
{
    PokedexGraphicData *v0 = param0->unk_00;
    PokedexGraphics_CurrentButtonTransformation(param1->unk_18, v0);
}

BOOL ov21_021DB4E4(UnkStruct_ov21_021D95CC *param0, BOOL param1)
{
    PokedexGraphicData *v0 = param0->unk_00;

    if (PokedexGraphics_GetDrawCursor(&v0->cursorGraphics) != param1) {
        PokedexGraphics_SetDrawCursor(&v0->cursorGraphics, param1);
        return 1;
    }

    return 0;
}

void ov21_021DB50C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID)
{
    PokedexGraphicData *v0 = param1->unk_00;
    NARC *v1 = PokedexGraphics_GetNARC(param1->unk_00);

    param0->unk_E4[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, search_buttons_NCGR_lz, TRUE, search_buttons_NCGR_lz + 16000, NNS_G2D_VRAM_TYPE_2DSUB, heapID);

    SpriteTransfer_RequestCharAtEnd(param0->unk_E4[0]);
    SpriteResource_ReleaseData(param0->unk_E4[0]);

    param0->unk_E4[1] = SpriteResourceCollection_AddPaletteFrom(v0->spriteResourceCollection[1], v1, buttons_NCLR, FALSE, buttons_NCLR + 16000, NNS_G2D_VRAM_TYPE_2DSUB, 6, heapID);

    SpriteTransfer_RequestPlttFreeSpace(param0->unk_E4[1]);
    SpriteResource_ReleaseData(param0->unk_E4[1]);

    param0->unk_E4[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, search_buttons_cell_NCER_lz, TRUE, search_buttons_cell_NCER_lz + 16000, 2, heapID);
    param0->unk_E4[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, search_buttons_anim_NANR_lz, TRUE, search_buttons_anim_NANR_lz + 16000, 3, heapID);
}

void ov21_021DB5DC(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1)
{
    PokedexGraphicData *v0 = param1->unk_00;

    SpriteTransfer_ResetCharTransfer(param0->unk_E4[0]);
    SpriteTransfer_ResetPlttTransfer(param0->unk_E4[1]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_E4[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[1], param0->unk_E4[1]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_E4[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_E4[3]);
}

void ov21_021DB634(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID)
{
    PokedexGraphicData *v0 = param1->unk_00;
    NARC *v1 = PokedexGraphics_GetNARC(param1->unk_00);

    param0->unk_F4[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, search_button_forms_NCGR_lz, TRUE, search_button_forms_NCGR_lz + 16000, NNS_G2D_VRAM_TYPE_2DSUB, heapID);

    SpriteTransfer_RequestCharAtEnd(param0->unk_F4[0]);
    SpriteResource_ReleaseData(param0->unk_F4[0]);

    param0->unk_F4[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, search_button_forms_cell_NCER_lz, TRUE, search_button_forms_cell_NCER_lz + 16000, 2, heapID);
    param0->unk_F4[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, search_button_forms_anim_NANR_lz, TRUE, search_button_forms_anim_NANR_lz + 16000, 3, heapID);
}

void ov21_021DB6C8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1)
{
    PokedexGraphicData *v0 = param1->unk_00;

    SpriteTransfer_ResetCharTransfer(param0->unk_F4[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_F4[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_F4[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_F4[3]);
}

void ov21_021DB708(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = param1->unk_00;
    int v3;

    SpriteResourcesHeader_Init(&v0, search_buttons_NCGR_lz + 16000, buttons_NCLR + 16000, search_buttons_cell_NCER_lz + 16000, search_buttons_anim_NANR_lz + 16000, 0xffffffff, 0xffffffff, FALSE, 0, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 32;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = heapID;

    ov21_021DB858(param0, &v1);
    ov21_021DB81C(param0, &v1, param0->unk_104, param0->unk_108);
}

void ov21_021DB78C(UnkStruct_ov21_021DC96C *param0)
{
    ov21_021DB90C(param0);
    ov21_021DB924(param0);
}

void ov21_021DB79C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = param1->unk_00;
    int v3;

    SpriteResourcesHeader_Init(&v0, search_buttons_NCGR_lz + 16000, buttons_NCLR + 16000, search_buttons_cell_NCER_lz + 16000, search_buttons_anim_NANR_lz + 16000, 0xffffffff, 0xffffffff, FALSE, 0, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 32;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = param2;

    ov21_021DB924(param0);
    ov21_021DB81C(param0, &v1, param0->unk_104, param0->unk_108);
}

void ov21_021DB81C(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1, int param2, int param3)
{
    switch (param2) {
    case 0:
        ov21_021DB944(param0, param1);
        break;
    case 1:
        ov21_021DB9B4(param0, param1);
        break;
    case 2:
        if (param3 == 0) {
            ov21_021DBA24(param0, param1);
        } else {
            ov21_021DBAB8(param0, param1);
        }
        break;
    case 3:
        ov21_021DBB74(param0, param1);
        break;
    default:
        break;
    }
}

void ov21_021DB858(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        switch (v0) {
        case 0:
            param1->position.y = (16 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 212 * FX32_ONE;
            break;
        case 1:
            param1->position.y = (48 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 224 * FX32_ONE;
            break;
        case 2:
            param1->position.y = (80 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 224 * FX32_ONE;
            break;
        case 3:
            param1->position.y = (112 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 224 * FX32_ONE;
            break;
        case 4:
            param1->position.y = (144 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 224 * FX32_ONE;
            break;
        case 5:
            param1->position.y = (176 * FX32_ONE) + (192 << FX32_SHIFT);
            param1->position.x = 212 * FX32_ONE;
            break;
        }

        param0->unk_00[v0] = SpriteList_Add(param1);

        switch (v0) {
        case 0:
            Sprite_SetAnim(param0->unk_00[v0], 3);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            Sprite_SetAnim(param0->unk_00[v0], 2);
            break;
        case 5:
            Sprite_SetAnim(param0->unk_00[v0], 1);
            break;
        }
    }
}

void ov21_021DB90C(UnkStruct_ov21_021DC96C *param0)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        Sprite_Delete(param0->unk_00[v0]);
    }
}

void ov21_021DB924(UnkStruct_ov21_021DC96C *param0)
{
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        if (param0->unk_30[v0]) {
            Sprite_Delete(param0->unk_30[v0]);
            param0->unk_30[v0] = NULL;
        }
    }
}

void ov21_021DB944(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0, v1;

    for (v0 = 0; v0 < 3; v0++) {
        param1->position.y = 48 + (v0 * (48 - 16));
        param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v1 = 0; v1 < 2; v1++) {
            param1->position.x = 48 + (v1 * (128 - 48));
            param1->position.x <<= FX32_SHIFT;
            param0->unk_30[(v0 * 2) + v1] = SpriteList_Add(param1);
            Sprite_SetAnim(param0->unk_30[(v0 * 2) + v1], 0);
        }
    }
}

void ov21_021DB9B4(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0, v1;

    for (v0 = 0; v0 < 5; v0++) {
        param1->position.y = 16 + (v0 * (48 - 16));
        param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v1 = 0; v1 < 2; v1++) {
            param1->position.x = 48 + (v1 * (128 - 48));
            param1->position.x <<= FX32_SHIFT;
            param0->unk_30[(v0 * 2) + v1] = SpriteList_Add(param1);
            Sprite_SetAnim(param0->unk_30[(v0 * 2) + v1], 0);
        }
    }
}

void ov21_021DBA24(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0, v1;

    for (v0 = 0; v0 < 5; v0++) {
        param1->position.y = 16 + (v0 * (48 - 16));
        param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v1 = 0; v1 < 2; v1++) {
            param1->position.x = 48 + (v1 * (128 - 48));
            param1->position.x <<= FX32_SHIFT;
            param0->unk_30[(v0 * 2) + v1] = SpriteList_Add(param1);
            Sprite_SetAnim(param0->unk_30[(v0 * 2) + v1], 0);
        }
    }

    param1->position.y = 176;
    param1->position.x = (48 - 24);
    param1->position.x <<= FX32_SHIFT;
    param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);
    param0->unk_30[10] = SpriteList_Add(param1);

    Sprite_SetAnim(param0->unk_30[10], 5);
}

void ov21_021DBAB8(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0, v1;

    for (v0 = 0; v0 < 4; v0++) {
        param1->position.y = 16 + (v0 * (48 - 16));
        param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v1 = 0; v1 < 2; v1++) {
            param1->position.x = 48 + (v1 * (128 - 48));
            param1->position.x <<= FX32_SHIFT;
            param0->unk_30[(v0 * 2) + v1] = SpriteList_Add(param1);
            Sprite_SetAnim(param0->unk_30[(v0 * 2) + v1], 0);
        }
    }

    param1->position.y = 144;
    param1->position.x = 128;
    param1->position.x <<= FX32_SHIFT;
    param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);
    param0->unk_30[8] = SpriteList_Add(param1);

    Sprite_SetAnim(param0->unk_30[8], 0);

    param1->position.y = 176;
    param1->position.x = (48 - 24);
    param1->position.x <<= FX32_SHIFT;
    param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);
    param0->unk_30[9] = SpriteList_Add(param1);

    Sprite_SetAnim(param0->unk_30[9], 4);
}

void ov21_021DBB74(UnkStruct_ov21_021DC96C *param0, SpriteListTemplate *param1)
{
    int v0, v1;

    for (v0 = 0; v0 < 5; v0++) {
        param1->position.y = 16 + (v0 * (48 - 16));
        param1->position.y = (param1->position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v1 = 0; v1 < 3; v1++) {
            param1->position.x = 28 + (v1 * 56);
            param1->position.x <<= FX32_SHIFT;
            param0->unk_30[(v0 * 3) + v1] = SpriteList_Add(param1);

            Sprite_SetAnim(param0->unk_30[(v0 * 3) + v1], 6);
        }
    }
}

void ov21_021DBBE4(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = param1->unk_00;
    int v3, v4;

    SpriteResourcesHeader_Init(&v0, search_button_forms_NCGR_lz + 16000, buttons_NCLR + 16000, search_button_forms_cell_NCER_lz + 16000, search_button_forms_anim_NANR_lz + 16000, 0xffffffff, 0xffffffff, FALSE, 0, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 15;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = heapID;

    for (v3 = 0; v3 < 5; v3++) {
        v1.position.y = 16 + (v3 * (48 - 16));
        v1.position.y = (v1.position.y << FX32_SHIFT) + (192 << FX32_SHIFT);

        for (v4 = 0; v4 < 3; v4++) {
            v1.position.x = 28 + (v4 * 56);
            v1.position.x <<= FX32_SHIFT;
            param0->unk_A8[(v3 * 3) + v4] = SpriteList_Add(&v1);

            switch ((v3 * 3) + v4) {
            case 0:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 0);
                break;
            case 1:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 5);
                break;
            case 2:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 10);
                break;
            case 3:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 1);
                break;
            case 4:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 6);
                break;
            case 5:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 11);
                break;
            case 6:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 2);
                break;
            case 7:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 9);
                break;
            case 8:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 12);
                break;
            case 9:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 3);
                break;
            case 10:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 8);
                break;
            case 11:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 13);
                break;
            case 12:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 4);
                break;
            case 13:
                Sprite_SetAnim(param0->unk_A8[(v3 * 3) + v4], 7);
                break;
            case 14:
                Sprite_SetDrawFlag(param0->unk_A8[(v3 * 3) + v4], FALSE);
                break;
            }
        }
    }
}

void ov21_021DBDA0(UnkStruct_ov21_021DC96C *param0)
{
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        if (param0->unk_A8[v0]) {
            Sprite_Delete(param0->unk_A8[v0]);
            param0->unk_A8[v0] = NULL;
        }
    }
}

void ov21_021DBDC8(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, enum HeapID heapID)
{
    PokedexDisplayBox displayBox;
    SpriteResource *v1;
    PokedexGraphicData *v2 = param1->unk_00;

    v1 = SpriteResourceCollection_Find(v2->spriteResourceCollection[1], buttons_NCLR + 16000);

    displayBox.textMan = v2->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(v1, NULL);
    displayBox.spriteResourcePriority = 0;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    displayBox.heapID = heapID;

    ov21_021DBEC8(param0, &displayBox, v2->textMan);
    ov21_021DBE98(param0, &displayBox, v2->textMan, param0->unk_104, param0->unk_108);
}

void ov21_021DBE2C(UnkStruct_ov21_021DC96C *param0)
{
    ov21_021DC04C(param0);
    ov21_021DC068(param0);
}

void ov21_021DBE3C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, int param2)
{
    PokedexDisplayBox displayBox;
    SpriteResource *v1;
    PokedexGraphicData *v2 = param1->unk_00;

    v1 = SpriteResourceCollection_Find(v2->spriteResourceCollection[1], buttons_NCLR + 16000);

    displayBox.textMan = v2->textMan;
    displayBox.paletteProxy = SpriteTransfer_GetPaletteProxy(v1, NULL);
    displayBox.spriteResourcePriority = 0;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    displayBox.heapID = param2;

    ov21_021DC068(param0);
    ov21_021DBE98(param0, &displayBox, v2->textMan, param0->unk_104, param0->unk_108);
}

void ov21_021DBE98(UnkStruct_ov21_021DC96C *param0, PokedexDisplayBox *displayBox, PokedexTextManager *textMan, int param3, int param4)
{
    switch (param3) {
    case 0:
        ov21_021DC088(param0, displayBox, textMan);
        break;
    case 1:
        ov21_021DC12C(param0, displayBox, textMan);
        break;
    case 2:
        if (param4 == 0) {
            ov21_021DC1E8(param0, displayBox, textMan);
        } else {
            ov21_021DC2A4(param0, displayBox, textMan);
        }
        break;
    default:
        break;
    }
}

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
