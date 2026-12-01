#include "global.h"

#include "constants/heap.h"
#include "bg_window.h"
#include "error_handling.h"
#include "filesystem.h"
#include "filesystem_files_def.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "msgdata.h"
#include "pm_string.h"
#include "pokemon.h"
#include "constants/species.h"
#include "overlay_112_pokewalker_app.h"

// ov112_021E8CB8 (asm-only on DS): PC form only. Fills the Pokewalker profile card buffer (Ov112Profile).
#if defined(SDK_PORT) || defined(NONMATCHING)
typedef struct Ov112CardSub {
    u16 a;
    u16 b;
    u16 c;
} Ov112CardSub;

typedef struct Ov112CardEntry {
    u32 unk_00;
    u32 unk_04; // index into ov112_021FF528
    u8 unk_08[0x78];
    Ov112CardSub unk_80[10];
    u8 unk_BC[4];
} Ov112CardEntry; // 0xC0

extern const u8 ov112_021F5578[];
extern const Ov112CardEntry ov112_021F4138[];
extern void *const ov112_021FF528[];
extern const u8 ov112_021FE498[];

void ov112_021E8B74(void *arg0, u16 *arg1, u8 *arg2, s32 arg3, u8 *arg4);
void ov112_021E8C5C(const u8 *arg0, BoxPokemon *boxMon, u16 *arg2);
void ov112_021E9148(Window *windows, Ov112PokewalkerApp *app, const u8 *entry, u8 *arg3);
s32 ov112_021E93BC(void *arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 ov112_021E9464(BoxPokemon *boxMon);
s32 ov112_021E9470(u32 species);
u32 ov112_021E9480(u32 species, s32 arg1, u16 form);
void ov112_021E9A30(u8 *arg0, const u8 *arg1, s32 arg2);
void ov112_021E8CB8(Ov112Profile *out, Ov112PokewalkerApp *data);

void ov112_021E8CB8(Ov112Profile *out, Ov112PokewalkerApp *data) {
    u32 i;
    int j;
    u32 idx;
    void *buf;
    BASE_STATS *personal;
    String *str;
    void *file;
    u32 entry;
    u8 tmp[4];
    Window windows[15];

    idx = (u8)data->unk_1D798;
    buf = Heap_Alloc(HEAP_ID_154, 0x180);
    for (i = 0; i < 15; i++) {
        AddWindowParameterized(data->bgConfig, &windows[i], 1, 0, 0, ov112_021F5578[i], 2, 0, 0);
        FillWindowPixelBuffer(&windows[i], 0);
    }
    out->mon.species = data->link.unk_18;
    AcquireBoxMonLock(data->unk_1E430);
    for (j = 0; j < 4; j++) {
        out->mon.moves[j] = GetBoxMonData(data->unk_1E430, MON_DATA_MOVE1 + j, NULL);
    }
    out->mon.unk_0C = GetBoxMonData(data->unk_1E430, MON_DATA_LEVEL, NULL);
    out->mon.form = GetBoxMonData(data->unk_1E430, MON_DATA_FORM, NULL);
    out->mon.unk_0D_7 = 0;
    out->mon.shiny = BoxMonIsShiny(data->unk_1E430);
    out->unk_26 = GetBoxMonData(data->unk_1E430, MON_DATA_FRIENDSHIP, NULL);
    GetBoxMonData(data->unk_1E430, MON_DATA_NICKNAME, out->unk_10);
    ReleaseBoxMonLock(data->unk_1E430, 1);
    personal = AllocAndLoadMonPersonal(out->mon.species, HEAP_ID_154);
    out->mon.unk_0E_0 = GetPersonalAttr(personal, BASE_FLIP);
    FreeMonPersonal(personal);
    out->mon.gender = GetBoxMonGender(data->unk_1E430);

    entry = ov112_021F4138[idx].unk_04;
    out->unk_27 = entry - 1;
    str = NewString_ReadMsgData(data->msgData, data->unk_1D798 + 0x5B);
    CopyStringToU16Array(str, out->unk_28, 0x15);
    String_Delete(str);
    ov112_021E8B74(out->mons, out->unk_82, out->unk_88, idx, tmp);
    ov112_021E8C5C(ov112_021F4138[idx].unk_BC, data->unk_1E430, out->unk_82);
    ov112_021E9148(windows, data, (const u8 *)&ov112_021F4138[idx], tmp);

    for (j = 0; j < 3; j++) {
        file = GfGfxLoader_LoadFromNarc(NARC_a_2_4_8, ov112_021E9470(out->mons[j].species), 1, HEAP_ID_154, 1);
        MI_CpuCopy8(file, out->unk_B7E[j], 0x180);
        Heap_Free(file);
    }
    file = GfGfxLoader_LoadFromNarc(NARC_a_2_5_6, ov112_021E9480(out->mons[2].species, out->mons[2].gender, 0), 1, HEAP_ID_154, 1);
    MI_CpuCopy8(file, out->unk_FFE, 0x600);
    Heap_Free(file);

    for (j = 0; j < 3; j++) {
        ov112_021E93BC(windows[10 + j].pixelBuffer, 0xA, 2, buf, 0, 0, 0x50, 0x10);
        MI_CpuCopy8(buf, out->unk_15FE[j], 0x140);
    }

    for (j = 0; j < 10; j++) {
        out->unk_8C[j] = ov112_021F4138[idx].unk_80[j].a;
        out->unk_A0[j] = ov112_021F4138[idx].unk_80[j].b;
        out->unk_B4[j] = ov112_021F4138[idx].unk_80[j].c;
    }
    MI_CpuCopy8(ov112_021FF528[entry], out->unk_BE, 0xC0);

    ov112_021E93BC(windows[13].pixelBuffer, 0xA, 2, buf, 0, 0, 0x50, 0x10);
    MI_CpuCopy8(buf, out->unk_17E, 0x140);

    file = GfGfxLoader_LoadFromNarc(NARC_a_2_4_8, ov112_021E9464(data->unk_1E430), 1, HEAP_ID_154, 1);
    MI_CpuCopy8(file, out->unk_2BE, 0x180);
    Heap_Free(file);

    if (data->link.unk_18 == 0) {
        GF_AssertFail();
    }
    file = GfGfxLoader_LoadFromNarc(NARC_a_2_5_6, ov112_021E9480(data->link.unk_18, data->link.unk_32, data->link.unk_30), 1, HEAP_ID_154, 1);
    if (data->link.unk_18 == SPECIES_SPINDA) {
        ov112_021E9A30(file, ov112_021FE498, GetBoxMonData(data->unk_1E430, MON_DATA_PERSONALITY, NULL));
    }
    MI_CpuCopy8(file, out->unk_43E, 0x600);
    Heap_Free(file);

    ov112_021E93BC(windows[14].pixelBuffer, 0xA, 2, buf, 0, 0, 0x50, 0x10);
    MI_CpuCopy8(buf, out->unk_A3E, 0x140);

    for (j = 0; j < 10; j++) {
        ov112_021E93BC(windows[j].pixelBuffer, 0xC, 2, buf, 0, 0, 0x60, 0x10);
        MI_CpuCopy8(buf, out->unk_19BE[j], 0x180);
    }
    for (i = 0; i < 15; i++) {
        RemoveWindow(&windows[i]);
    }
    Heap_Free(buf);
}
#endif
