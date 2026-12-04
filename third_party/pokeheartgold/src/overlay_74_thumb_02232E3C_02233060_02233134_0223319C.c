#include "global.h"
#include "touchscreen.h"
#include "bg_window.h"
#include "system.h"
#include "unk_0200A090.h"
#include "yes_no_prompt.h"
#include "g2d_renderer.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"
#include "constants/heap.h"
#include "save.h"
#include "options.h"
#include "pm_string.h"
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


void TextFlags_SetCanTouchSpeedUpPrint(BOOL val);

typedef u32 TextColor;

u8 TextPrinterCheckActive(u8 printerID);

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct MessageFormat MessageFormat;

typedef void (*UnkCallback)(void);


BOOL PlaySE(u16 seqID);


void ov74_02232B18(GBAMigrator *migrator);

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void *ov74_02231E00(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

BOOL ov74_0223319C(GBAMigrator *migrator, int param1);

BOOL ov74_0223319C(GBAMigrator *migrator, int param1) {
    if (migrator->messageEntryID != -1) {
        ov74_02232B18(migrator);
        TextFlags_SetCanTouchSpeedUpPrint(1);
        migrator->unk_42C.messageEntryID = migrator->messageEntryID;
        migrator->unk_42C.unk_44 = param1;
        ov74_02231A1C(migrator, &migrator->unk_42C, 0x8 | 0x10);
        migrator->messageEntryID = -1;
        PlaySE(1500);
    } else {
        if (param1) {
            if (TextPrinterCheckActive(migrator->unk_42C.unk_48) == 0) {
                TextFlags_SetCanTouchSpeedUpPrint(0);
                return 1;
            }
        } else {
            if (gSystem.touchNew || gSystem.newKeys) {
                TextFlags_SetCanTouchSpeedUpPrint(0);
                PlaySE(1500);
                return 1;
            }
        }
    }

    return 0;
}
