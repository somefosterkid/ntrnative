#include "global.h"
#include "touchscreen.h"
#include "system.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "yes_no_prompt.h"
#include "g2d_renderer.h"
#include "sprite_resources_header.h"
#include "filesystem_files_def.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "string_util.h"
#include "msgdata.h"
#include "screen_fade.h"
#include "bg_window.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "overlay_74_gbamigrator.h"

struct BgConfig;

struct GBABoxPokemon;

struct GBAPokemonSubstruct0;

struct GBAPokemonSubstruct1;

struct GBAPokemonSubstruct2;

struct GBAPokemonSubstruct3;

struct MsgData;

struct Options;

struct SaveData;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct PlayerProfile;

struct Window;

struct YesNoPrompt;

typedef u16 charcode_t;

BOOL ConvertRSStringToDPStringInternational(const u8 *src, charcode_t *dst, u32 length, u32 language);

int TranslateAgbSpecies(int species);

u32 ov74_02234A0C(GBABoxPokemon *gbaBoxMon);

void CopyWindowToVram(Window *window);

enum CharsetMode {

    CHARSET_MODE_JP,

    CHARSET_MODE_EN,
};

void String_Delete(String *string);

typedef u32 TextColor;

void DestroyMsgData(MsgData *loader);

u16 UpConvertItemId_Gen3to4(u16 gbaID);

void GetItemNameIntoString(String *dst, u16 item, enum HeapID heapID);

BOOL PlayCry(u16 species, u8 form);

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void *ov74_02231E00(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

void ov74_02232700(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

void ov97_02234CC4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234CF4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov74_02232758(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

void ov74_02232758(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon) {
    int species, level;
    int gbaItemID, itemID;
    UnkStruct_ov97_02233DAC v4;
    MsgData *msgLoader;
    u8 gbaNickname[10 + 1];
    u16 dsNickname[10 + 1];
    String *string;

    memset(&v4, 0, sizeof(UnkStruct_ov97_02233DAC));

    v4.unk_00 = &migrator->unk_488;
    v4.unk_08 = 0;
    v4.unk_0C = 0;
    v4.unk_10 = 32;
    v4.unk_14 = 4;
    v4.bgLayer = GF_BG_LYR_MAIN_1;
    v4.unk_28 = 1;
    v4.unk_20 = (14 * 2 + 0xA0);
    v4.unk_2C = ((TextColor)(((15 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0)));
    v4.unk_38 = 0L;

    v4.messageEntryID = 44;
    v4.unk_18 = 18 * 8;
    v4.unk_1C = 0;

    ov74_02231A1C(migrator, &v4, 0x4);

    v4.messageEntryID = 43;
    v4.unk_18 = 10 * 8;
    v4.unk_1C = 8;

    ov74_02231A1C(migrator, &v4, 0x4 | 0x2);
    ov74_02232700(migrator, gbaBoxMon);

    if (gbaBoxMon == 0L) {
        CopyWindowToVram(v4.unk_00);
        return;
    }

    AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_NICKNAME, gbaNickname);
    ConvertRSStringToDPStringInternational(gbaNickname, dsNickname, 10 + 1, AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_LANGUAGE, 0L));

    v4.unk_38 = dsNickname;
    v4.messageEntryID = -1;
    v4.unk_18 = 1 * 8;
    v4.unk_1C = 0;

    ov74_02231A1C(migrator, &v4, 0x4 | 0x2);

    string = String_New(64, HEAP_ID_76);
    msgLoader = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, (enum NarcId)27, 237, HEAP_ID_76);
    species = TranslateAgbSpecies(AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_SPECIES, 0L));

    ReadMsgDataIntoString(msgLoader, species, string);

    v4.unk_3C = string;
    v4.messageEntryID = -1;
    v4.unk_18 = 2 * 8;
    v4.unk_1C = 2 * 8;

    ov74_02231A1C(migrator, &v4, 0x4 | 0x2);

    DestroyMsgData(msgLoader);
    String_Delete(string);

    gbaItemID = AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_HELD_ITEM, 0L);

    if (gbaItemID) {
        itemID = UpConvertItemId_Gen3to4(gbaItemID);
        string = String_New(64, HEAP_ID_76);

        GetItemNameIntoString(string, itemID, HEAP_ID_76);

        v4.unk_3C = string;
        v4.messageEntryID = -1;
        v4.unk_18 = 19 * 8;
        v4.unk_1C = 2 * 8;

        ov74_02231A1C(migrator, &v4, 0x4 | 0x2);
        String_Delete(string);
    }

    level = ov74_02234A0C(gbaBoxMon);
    string = String_New(10, HEAP_ID_76);

    String16_FormatInteger(string, level, 3, PRINTING_MODE_RIGHT_ALIGN, CHARSET_MODE_EN);

    v4.unk_3C = string;
    v4.messageEntryID = -1;
    v4.unk_18 = 12 * 8 + 4;
    v4.unk_1C = 1 * 8;

    ov74_02231A1C(migrator, &v4, 0x2);

    String_Delete(string);
    PlayCry(species, 0);
}
