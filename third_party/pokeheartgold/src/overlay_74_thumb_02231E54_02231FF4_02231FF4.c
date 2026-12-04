#include "global.h"
#include "touchscreen.h"
#include "bg_window.h"
#include "system.h"
#include "unk_0200A090.h"
#include "yes_no_prompt.h"
#include "g2d_renderer.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"
#include "filesystem_files_def.h"
#include "constants/heap.h"
#include "screen_fade.h"
#include "save.h"
#include "options.h"
#include "pm_string.h"
#include "filesystem.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "sys_task.h"
#include "player_data.h"
#include "screen_fade_internal.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"

struct BgConfig;

struct GBABoxPokemon;

struct GBAPokemonSubstruct0;

struct GBAPokemonSubstruct1;

struct GBAPokemonSubstruct2;

struct GBAPokemonSubstruct3;

struct NARC;

struct Options;

struct SaveData;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct System;

struct PlayerProfile;

struct Window;

struct YesNoPrompt;

typedef u16 charcode_t;

int TranslateAgbSpecies(int species);

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void NARC_Delete(NARC *narc);

typedef u32 TextColor;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct MessageFormat MessageFormat;

void Heap_Free(void *ptr);

typedef void (*UnkCallback)(void);

void ov74_02232678(GBAMigrator *migrator, int boxNum);

void ov74_0223262C(GBAMigrator *migrator);

int ov74_02231D70(GBAMigrator *migrator, int boxId, int boxPosition);

int ov74_02231D94(GBAMigrator *migrator, int boxId, int boxPosition);

int ov74_02231DB8(GBAMigrator *migrator, int boxId, int boxPosition);

void *ov74_02231E00(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

u8 ov74_02231E54(int speciesNDS, u32 personality, int gbaVersion);

void ov74_02231F30(int speciesGBA, int isEgg, int form, int param3, Sprite *monIconSprite, void *param5, NARC *param6);

void ov74_02231FB0(void);

void ov74_02232910(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov74_02232940(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov74_02231FF4(GBAMigrator *migrator);

void ov74_02231FF4(GBAMigrator *migrator) {
    int i, speciesGBA, isEgg, gbaVersion, form;
    u32 personality;
    void *v6;
    NARC *v7 = NARC_New((enum NarcId)20, HEAP_ID_76);
    v6 = Heap_AllocAtEnd(HEAP_ID_76, 4096);

    for (i = 0; i < (5 * 6); i++) {
        if (AGB_GetBoxMonData(&(migrator->pokemonStorage->boxes[migrator->currentBox][i]), GBA_MON_DATA_SANITY_HAS_SPECIES, 0L)) {
            speciesGBA = ov74_02231D70(migrator, migrator->currentBox, i);
            isEgg = ov74_02231D94(migrator, migrator->currentBox, i);
            personality = ov74_02231DB8(migrator, migrator->currentBox, i);
            gbaVersion = gSystem.unk6A;
            form = ov74_02231E54(TranslateAgbSpecies(speciesGBA), personality, gbaVersion);

            ov74_02231F30(speciesGBA, isEgg, form, i, migrator->unk_20C[i].monIconSprite, v6, v7);
            Sprite_SetDrawFlag(migrator->unk_20C[i].monIconSprite, 1);

            if (AGB_GetBoxMonData(&(migrator->pokemonStorage->boxes[migrator->currentBox][i]), GBA_MON_DATA_HELD_ITEM, 0L)) {
                Sprite_SetDrawFlag(migrator->unk_20C[i].heldItemSprite, 1);
            } else {
                Sprite_SetDrawFlag(migrator->unk_20C[i].heldItemSprite, 0);
            }
        } else {
            ov74_02231F30(speciesGBA, isEgg, form, i, 0L, v6, v7);
            Sprite_SetDrawFlag(migrator->unk_20C[i].monIconSprite, 0);
            Sprite_SetDrawFlag(migrator->unk_20C[i].heldItemSprite, 0);
        }
    }

    Heap_Free(v6);
    NARC_Delete(v7);

    migrator->unk_12664 = ov74_02231FB0;

    ov74_02232678(migrator, migrator->currentBox);
    ov74_0223262C(migrator);
}
