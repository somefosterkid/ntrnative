#include "applications/poketch/poketch_task.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "sys_task.h"

#define RGB_TO_GREYSCALE(r, g, b) (((r * 299) + (g * 587) + (b * 114)) / 1000)

#define PLACE_DIGIT(__value, __offset)                                          \
    {                                                                           \
        u32 v2 = ((__value / 4) * 16) + ((__value & 3) * 2);                    \
        bgSrc[0] = v2;                                                          \
        bgSrc[1] = v2 + 1;                                                      \
        bgSrc[2] = v2 + 8;                                                      \
        bgSrc[3] = v2 + 9;                                                      \
        Bg_LoadToTilemapRect(bgConfig, bgLayer, bgSrc, 9 + __offset, 11, 2, 2); \
    }

static BOOL AddTaskToActiveList(u32 *activeList, u32 taskId);
static void RemoveTaskFromActiveList(u32 *activeList, u32 taskId);

void PoketchTask_InitActiveTaskList(u32 *activeList, u32 numTaskSlots);

BOOL AddTaskToActiveList(u32 *activeList, u32 taskId);

void RemoveTaskFromActiveList(u32 *activeList, u32 taskId);

BOOL PoketchTask_TaskIsNotActive(u32 *activeList, u32 taskId);

BOOL PoketchTask_NoActiveTasks(u32 *activeList);

void PoketchTask_Start(const PoketchTask *appTasks, u32 taskId, void *taskData, const void *constTaskData, u32 *activeTasks, u32 taskPriority, enum HeapID heapID);

void PoketchTask_EndTask(u32 *activeList, PoketchTaskManager *taskData);

void *PoketchTask_GetTaskData(PoketchTaskManager *taskMan);

const void *PoketchTask_GetConstTaskData(PoketchTaskManager *taskMan);

void *PoketchTask_GetExtraData(PoketchTaskManager *taskMan);

u32 PoketchTask_GetState(PoketchTaskManager *taskMan);

void PoketchTask_IncrementState(PoketchTaskManager *taskMan);

void PoketchTask_SetState(PoketchTaskManager *taskMan, u32 state);

void PoketchTask_UpdateTilemap2x2(u16 *tileBuffer, u32 x, u32 y, u32 bufferWidth, u32 tileIdx, u32 tilesetWidth, u32 palette);

void PoketchTask_MapToActivePaletteFromLuminance(u16 *rawData, u32 numPaletteEntries);

void PoketchTask_FillPaletteFromActivePaletteSlot(u32 slot, u32 offset);

void PoketchTask_LoadPokemonIconLuminancePalette(u32 offset);

void PoketchTask_LoadPokemonIcons(u32 offset, const u32 *iconIdxList, u32 numIcons, BOOL isLarge)
{
    static const u16 iconSize[2] = { 512, 1024 };
    static const u16 readSize[2] = { 640, 1152 };
    u8 *ncgrFile = Heap_Alloc(HEAP_ID_POKETCH_APP, readSize[isLarge]);

    if (ncgrFile) {
        NARC *iconNARC = NARC_ctor(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, HEAP_ID_POKETCH_APP);

        if (iconNARC) {
            NNSG2dCharacterData *charData;

            for (u32 activeIcon = 0; activeIcon < numIcons; activeIcon++) {
                NARC_ReadFromMember(iconNARC, iconIdxList[activeIcon], 0, readSize[isLarge], ncgrFile);
                NNS_G2dGetUnpackedCharacterData(ncgrFile, &charData);
                DC_FlushRange(charData->pRawData, iconSize[isLarge]);
                GXS_LoadOBJ(charData->pRawData, (offset * 0x20) + (iconSize[isLarge] * activeIcon), iconSize[isLarge]);
            }

            NARC_dtor(iconNARC);
        }

        Heap_Free(ncgrFile);
    }
}

void Poketch_ShowUnusedDummyText(BgConfig *bgConfig, u32 number, u32 bgLayer);
