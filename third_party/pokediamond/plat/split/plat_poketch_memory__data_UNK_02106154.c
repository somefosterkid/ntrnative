#include "poketch_memory.h"

#include <nitro.h>
#include <string.h>

#include "generated/poketch_apps.h"

#define BUFFER_SIZE 12288

int activeAppID = POKETCH_APPID_NONE;
extern u8 poketchMemoryBuffer[BUFFER_SIZE];

void PoketchMemory_ResetActiveAppID(void);

void PoketchMemory_Write32(u32 appID, const void *src, u32 size);

BOOL PoketchMemory_Read32(u32 appID, void *dst, u32 size);

void PoketchMemory_WriteFast(u32 appID, const void *src, u32 size);

BOOL PoketchMemory_ReadFast(u32 appID, void *dst, u32 size);
