#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "gf_gfx_planes.h"
#include "overlay_41_sprite_resource_collection.h"
#include "player_data.h"
#include "message_format.h"
#include "yes_no_prompt.h"

struct SpriteList;
struct GF_2DGfxResMan;
struct MessageFormat;
struct PlayerProfile;
struct YesNoPrompt;
typedef u16 charcode_t;
typedef u32 TextColor;
typedef struct SpriteList SpriteList;
typedef struct Sprite {
    VecFx32 position;
    VecFx32 affineTranslation;
    VecFx32 affineScale;
    u16 affineZRotation;
    u8 affineOverwriteMode;
    u8 flip;
    u8 overwriteFlags;
    u8 explicitPalette;
    u8 explicitPaletteOffset;
    BOOL explicitMosaic;
    GXOamMode explicitOamMode;
    u8 draw;
    u8 animate;
    fx32 animSpeed;
    SpriteList *list;

    u32 animData[29];
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy paletteProxy;
    u32 type;
    u16 activeAnimID;
    u8 explicitPriority;
    u16 priority;
    enum NNS_G2D_VRAM_TYPE vramType;
    struct Sprite *prev;
    struct Sprite *next;
} Sprite;
struct SpriteList {
    Sprite *sprites;
    int capacity;
    Sprite **freeSprites;
    int freeSpriteHead;
    Sprite sentinelData;
    NNSG2dRendererInstance *renderer;
    void *rawAnimData;
    NNSG2dCellAnimBankData *defaultAnimBank;
    BOOL active;
};
void Sprite_SetMatrix(Sprite *sprite, const VecFx32 *position);
void Sprite_SetDrawFlag(Sprite *sprite, BOOL draw);
const VecFx32 *Sprite_GetMatrixPtr(const Sprite *sprite);
BOOL Sprite_GetDrawFlag(const Sprite *sprite);
enum GBAMonState {
    GBA_MON_STATE_NONE,
    GBA_MON_STATE_SELECTED,
    GBA_MON_STATE_DESELECTED,
    GBA_MON_STATE_EMPTY_SLOT,
    GBA_MON_STATE_IS_EGG,
    GBA_MON_STATE_HAS_HM,
    GBA_MON_STATE_HAS_INVALID_ITEM,
    GBA_MON_STATE_IS_INVALID_SPECIES,
};
BOOL ov74_02232398(GBAMigrator *migrator, int boxPosition);
BOOL ov74_022323D0(GBAMigrator *migrator, int boxPosition);
BOOL ov74_02232424(GBAMigrator *migrator, int boxPosition);
BOOL ov74_02232474(GBAMigrator *migrator, int boxPosition);
BOOL ConvertRSStringToDPStringInternational(const u8 *src, charcode_t *dst, u32 length, u32 language);
u16 PmAgbCartridge_GetLanguage(void);
void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);
int ov74_022324A0(GBAMigrator *migrator, int boxPosition);
void ov74_0223262C(GBAMigrator *migrator);
void ov74_02232678(GBAMigrator *migrator, int boxNum);
void ov74_02232700(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

int ov74_022324A0(GBAMigrator *migrator, int boxPosition) {
    int i, v1;

    if (migrator->unk_20C[boxPosition].monIconSprite != 0L
        && (Sprite_GetDrawFlag(migrator->unk_20C[boxPosition].monIconSprite) == 0)) {
        return GBA_MON_STATE_EMPTY_SLOT;
    }

    for (v1 = -1, i = 0; v1 == -1 && i < 6; i++) {
        if ((migrator->selectedMonData[i].boxId == migrator->currentBox) && (migrator->selectedMonData[i].boxPosition == boxPosition)) {
            v1 = i;
        }
    }

    if (ov74_02232398(migrator, boxPosition) == 1) {
        return GBA_MON_STATE_IS_EGG;
    }

    if (ov74_022323D0(migrator, boxPosition) == 1) {
        return GBA_MON_STATE_HAS_HM;
    }

    if (ov74_02232424(migrator, boxPosition) == 1) {
        return GBA_MON_STATE_HAS_INVALID_ITEM;
    }

    if (ov74_02232474(migrator, boxPosition) == 1) {
        return GBA_MON_STATE_IS_INVALID_SPECIES;
    }

    if (v1 == -1) {
        const VecFx32 *v2;
        VecFx32 v3;

        if (migrator->selectedCount == 6) {
            return GBA_MON_STATE_NONE;
        }

        for (i = 0; i < 6; i++) {
            if (migrator->selectedMonData[i].boxPosition == -1) {
                v2 = Sprite_GetMatrixPtr(migrator->unk_20C[boxPosition].monIconSprite);
                Sprite_SetMatrix(migrator->selectedMonData[i].selectionSprite, v2);
                v2 = Sprite_GetMatrixPtr(migrator->selectedMonData[i].selectionSprite);

                v3 = *v2;
                v3.x -= ((fx32)0x0000000000001000L) * 8;
                v3.y -= ((fx32)0x0000000000001000L) * 4;

                Sprite_SetMatrix(migrator->selectedMonData[i].selectionSprite, &v3);
                Sprite_SetDrawFlag(migrator->selectedMonData[i].selectionSprite, 1);

                migrator->selectedMonData[i].boxPosition = boxPosition;
                migrator->selectedMonData[i].boxId = migrator->currentBox;
                migrator->selectedCount++;

                return GBA_MON_STATE_SELECTED;
            }
        }
    } else {
        Sprite_SetDrawFlag(migrator->selectedMonData[v1].selectionSprite, 0);

        migrator->selectedMonData[v1].boxPosition = -1;
        migrator->selectedCount--;

        return GBA_MON_STATE_DESELECTED;
    }

    return GBA_MON_STATE_NONE;
}

void ov74_0223262C(GBAMigrator *migrator) {
    int i;

    for (i = 0; i < 6; i++) {
        if ((migrator->selectedMonData[i].boxPosition != -1) && (migrator->selectedMonData[i].boxId == migrator->currentBox)) {
            Sprite_SetDrawFlag(migrator->selectedMonData[i].selectionSprite, 1);
        } else {
            Sprite_SetDrawFlag(migrator->selectedMonData[i].selectionSprite, 0);
        }
    }
}

void ov74_02232678(GBAMigrator *migrator, int boxNum) {
    UnkStruct_ov97_02233DAC v0;
    u16 boxName[8 + 1];

    memset(&v0, 0, sizeof(UnkStruct_ov97_02233DAC));

    v0.unk_00 = &migrator->unk_478;
    v0.unk_08 = 6;
    v0.unk_0C = 21;
    v0.unk_10 = 13;
    v0.unk_14 = 2;
    v0.messageEntryID = -1;
    v0.unk_18 = 0;
    v0.unk_1C = 0;
    v0.bgLayer = GF_BG_LYR_MAIN_1;
    v0.unk_28 = 1;
    v0.unk_2C = ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0)));
    v0.unk_20 = 0xA0;

    ConvertRSStringToDPStringInternational(migrator->pokemonStorage->boxNames[boxNum], boxName, 8 + 1, PmAgbCartridge_GetLanguage());
    v0.unk_38 = boxName;
    ov74_02231A1C(migrator, &v0, 0x1);
}

void ov74_02232700(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon) {
    u16 *v0 = GetBgTilemapBuffer(migrator->bgConfig, GF_BG_LYR_MAIN_2);
    u8 markings;
    int i;

    if (gbaBoxMon != 0L) {
        markings = AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_MARKINGS, 0L);
    } else {
        markings = 0;
    }

    for (i = 0; i < 4; i++) {
        if (markings & 1) {
            v0[32 * 3 + 11 + i] = 0x80 + i;
        } else {
            v0[32 * 3 + 11 + i] = 0x60 + i;
        }

        markings >>= 1;
    }

    BgCommitTilemapBufferToVram(migrator->bgConfig, GF_BG_LYR_MAIN_2);
}
