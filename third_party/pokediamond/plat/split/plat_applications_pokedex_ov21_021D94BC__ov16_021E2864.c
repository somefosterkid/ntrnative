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

void ov21_021DC35C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0 = param0->unk_24;
    param0->unk_84 = 0xffff;
}

void ov21_021DC368(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    ov21_021DC3BC(param0, param1);
    ov21_021DC380(param0, param1, param0->unk_24, param0->unk_28);
}

void ov21_021DC380(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2, int param3)
{
    switch (param2) {
    case 0:
        ov21_021DC48C(param0, param1);
        break;
    case 1:
        ov21_021DC4F8(param0, param1);
        break;
    case 2:
        if (param3 == 0) {
            ov21_021DC57C(param0, param1);
        } else {
            ov21_021DC600(param0, param1);
        }
        break;
    case 3:
        ov21_021DC720(param0, param1);
        break;
    default:
        break;
    }
}

void ov21_021DC3BC(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    switch (param0->unk_80) {
    case 0:
        PokedexSearch_SetFilteredState(param1->unk_08, FALSE);
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        break;
    case 1:
        if (PokedexSearch_GetFilterMethod(param1->unk_08) != FM_ORDER) {
            PokedexSearch_SetFilterMethod(param1->unk_08, FM_ORDER);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }
        break;
    case 2:
        if (PokedexSearch_GetFilterMethod(param1->unk_08) != FM_NAME) {
            PokedexSearch_SetFilterMethod(param1->unk_08, FM_NAME);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }
        break;
    case 3:
        if (PokedexSearch_GetFilterMethod(param1->unk_08) != FM_TYPE) {
            PokedexSearch_SetFilterMethod(param1->unk_08, FM_TYPE);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            param0->unk_88 = 0;
        }
        break;
    case 4:
        if (PokedexSearch_GetFilterMethod(param1->unk_08) != FM_FORM) {
            PokedexSearch_SetFilterMethod(param1->unk_08, FM_FORM);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }
        break;
    case 5:
        if (param0->unk_94 <= 1) {
            PokedexSearch_SetFilteredState(param1->unk_08, TRUE);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }
        break;
    default:
        break;
    }

    param0->unk_80 = 0xffff;
}

void ov21_021DC48C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int sortOrder = 100;

    switch (param0->unk_84) {
    case 0:
        sortOrder = SO_NUMERICAL;
        break;
    case 1:
        sortOrder = SO_ALPHABETICAL;
        break;
    case 2:
        sortOrder = SO_HEAVIEST;
        break;
    case 3:
        sortOrder = SO_LIGHTEST;
        break;
    case 4:
        sortOrder = SO_TALLEST;
        break;
    case 5:
        sortOrder = SO_SMALLEST;
        break;
    default:
        break;
    }

    if (sortOrder != 100) {
        if (PokedexSearch_GetSortOrder(param1->unk_08) != sortOrder) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            PokedexSearch_SetSortOrder(param1->unk_08, sortOrder);
        }
    }

    param0->unk_84 = 0xffff;
}

void ov21_021DC4F8(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0 = 100;

    switch (param0->unk_84) {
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
    case 4:
        v0 = 5;
        break;
    case 5:
        v0 = 6;
        break;
    case 6:
        v0 = 7;
        break;
    case 7:
        v0 = 8;
        break;
    case 8:
        v0 = 9;
        break;
    case 9:
        v0 = 0;
        break;
    default:
        break;
    }

    if (v0 != 100) {
        if (PokedexSearch_GetFilterName(param1->unk_08) != v0) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);

            PokedexSearch_SetFilterName(param1->unk_08, v0);
        }
    }

    param0->unk_84 = 0xffff;
}

void ov21_021DC57C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0 = 100;

    switch (param0->unk_84) {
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
    case 4:
        v0 = 5;
        break;
    case 5:
        v0 = 6;
        break;
    case 6:
        v0 = 7;
        break;
    case 7:
        v0 = 8;
        break;
    case 8:
        v0 = 9;
        break;
    case 9:
        v0 = 0;
        break;
    case 10:
        param0->unk_20 = 1;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        break;
    default:
        break;
    }

    if (v0 != 100) {
        ov21_021DC67C(param0, param1, v0);
    }

    param0->unk_84 = 0xffff;
}

void ov21_021DC600(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0 = 100;

    switch (param0->unk_84) {
    case 0:
        v0 = 10;
        break;
    case 1:
        v0 = 11;
        break;
    case 2:
        v0 = 12;
        break;
    case 3:
        v0 = 13;
        break;
    case 4:
        v0 = 14;
        break;
    case 5:
        v0 = 15;
        break;
    case 6:
        v0 = 16;
        break;
    case 7:
        v0 = 17;
        break;
    case 8:
        v0 = 0;
        break;
    case 9:
        param0->unk_20 = 0;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        break;
    default:
        break;
    }

    if (v0 != 100) {
        ov21_021DC67C(param0, param1, v0);
    }

    param0->unk_84 = 0xffff;
}

void ov21_021DC67C(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1, int param2)
{
    if (param2 != 0) {
        if ((PokedexSearch_GetFilterType(param1->unk_08, 0) != param2) && (PokedexSearch_GetFilterType(param1->unk_08, 1) != param2)) {
            if (PokedexSearch_GetFilterType(param1->unk_08, param0->unk_88) != param2) {
                PokedexSearch_SetFilterType(param1->unk_08, param2, param0->unk_88);
                param0->unk_88 = (param0->unk_88 + 1) % 2;
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }
        }
    } else {
        if (PokedexSearch_GetFilterType(param1->unk_08, 0) != 0) {
            PokedexSearch_SetFilterType(param1->unk_08, param2, 0);

            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        } else {
            if (PokedexSearch_GetFilterType(param1->unk_08, 1) != 0) {
                PokedexSearch_SetFilterType(param1->unk_08, param2, 1);
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }
        }

        param0->unk_88 = 0;
    }
}

void ov21_021DC720(UnkStruct_ov21_021D9B24 *param0, UnkStruct_ov21_021D95B8 *param1)
{
    int v0 = 100;

    switch (param0->unk_84) {
    case 0:
        v0 = 13;
        break;
    case 1:
        v0 = 4;
        break;
    case 2:
        v0 = 12;
        break;
    case 3:
        v0 = 9;
        break;
    case 4:
        v0 = 8;
        break;
    case 5:
        v0 = 3;
        break;
    case 6:
        v0 = 10;
        break;
    case 7:
        v0 = 1;
        break;
    case 8:
        v0 = 6;
        break;
    case 9:
        v0 = 11;
        break;
    case 10:
        v0 = 14;
        break;
    case 11:
        v0 = 2;
        break;
    case 12:
        v0 = 5;
        break;
    case 13:
        v0 = 7;
        break;
    case 14:
        v0 = 0;
        break;
    default:
        break;
    }

    if (v0 != 100) {
        if (PokedexSearch_GetFilterForm(param1->unk_08) != v0) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            PokedexSearch_SetFilterForm(param1->unk_08, v0);
        }
    }

    param0->unk_84 = 0xffff;
}

void ov21_021DC7C0(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1)
{
    if (param0->unk_12C == 0) {
        if (param1->unk_04 > 0) {
            param0->unk_12C = param1->unk_04;
            param0->unk_130 = 0;
            param0->unk_134 = param1->unk_08;
            *param0->unk_134 = 0;
            param1->unk_04 = 0;
        }
    } else {
        ov21_021DC7F4(param0);
    }
}

void ov21_021DC7F4(UnkStruct_ov21_021DC96C *param0)
{
    BOOL v0;

    if (param0->unk_12C == 0) {
        return;
    }

    switch (param0->unk_130) {
    case 0:

        if (param0->unk_12C == 1) {
            PokedexGraphics_InitTransformation(&param0->unk_10C, 0, 16, 0, 0, 2);
        } else {
            PokedexGraphics_InitTransformation(&param0->unk_10C, 16, 0, 0, 0, 2);
        }

        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2, param0->unk_10C.currentX, 16 - param0->unk_10C.currentX);
        param0->unk_130++;
        break;
    case 1:
        v0 = PokedexGraphics_TakeTransformStep(&param0->unk_10C);
        G2S_ChangeBlendAlpha(param0->unk_10C.currentX, 16 - param0->unk_10C.currentX);

        if (v0 == 1) {
            if (param0->unk_12C == 1) {
                G2S_BlendNone();
            }

            *param0->unk_134 = 1;
            param0->unk_130 = 0;
            param0->unk_12C = 0;
        }
        break;
    }
}

void ov21_021DC8B4(UnkStruct_ov21_021DC96C *param0, int param1, int param2, int param3)
{
    if (param2 == 2) {
        if (param3 == 0) {
            ov21_021DC90C(param0, param1);
        } else {
            ov21_021DC93C(param0, param1);
        }
    } else {
        ov21_021DC8D0(param0, param1);
    }
}

void ov21_021DC8D0(UnkStruct_ov21_021DC96C *param0, int param1)
{
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        if (param0->unk_30[v0]) {
            Sprite_SetExplicitOAMMode(param0->unk_30[v0], param1);
        }

        if (param0->unk_6C[v0]) {
            sub_02012AF0(param0->unk_6C[v0]->fontOAM, param1);
        }

        if (param0->unk_A8[v0]) {
            Sprite_SetExplicitOAMMode(param0->unk_A8[v0], param1);
        }
    }
}

void ov21_021DC90C(UnkStruct_ov21_021DC96C *param0, int param1)
{
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        if (v0 != 10) {
            if (param0->unk_30[v0]) {
                Sprite_SetExplicitOAMMode(param0->unk_30[v0], param1);
            }

            if (param0->unk_6C[v0]) {
                sub_02012AF0(param0->unk_6C[v0]->fontOAM, param1);
            }
        }
    }
}

void ov21_021DC93C(UnkStruct_ov21_021DC96C *param0, int param1)
{
    int v0;

    for (v0 = 0; v0 < 15; v0++) {
        if (v0 != 9) {
            if (param0->unk_30[v0]) {
                Sprite_SetExplicitOAMMode(param0->unk_30[v0], param1);
            }

            if (param0->unk_6C[v0]) {
                sub_02012AF0(param0->unk_6C[v0]->fontOAM, param1);
            }
        }
    }
}

void ov21_021DC96C(UnkStruct_ov21_021DC96C *param0, UnkStruct_ov21_021D95CC *param1, const UnkStruct_ov21_021D95B8 *param2)
{
    if (PokedexSearch_GetScreenTimer(param2->unk_08) == 4) {
        if (PokedexSearch_GetScreenState(param2->unk_08) == 3) {
            BrightnessController_StartTransition(4, 0, -16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_SUB_SCREEN);
        } else if (PokedexSearch_GetScreenState(param2->unk_08) == 1) {
            BrightnessController_StartTransition(4, -16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_SUB_SCREEN);
        }
    }
}
