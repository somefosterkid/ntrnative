#include "network_icon.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "comm_manager.h"
#include "communication_system.h"
#include "heap.h"
#include "palette.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_02033200.h"

void LoadIconGraphic(enum NNS_G2D_VRAM_TYPE vramType, BOOL isWifi, enum HeapID heapID)
{
    void *ncgrFile = Heap_AllocAtEnd(heapID, 600);

    if (ncgrFile) {
        if (isWifi) {
            ReadFileToBuffer("data/wifi.NCGR", &ncgrFile);
        } else {
            ReadFileToBuffer("data/wm.NCGR", &ncgrFile);
        }

        DC_FlushRange(ncgrFile, 600);

        NNSG2dCharacterData *charData;
        NNS_G2dGetUnpackedCharacterData(ncgrFile, &charData);

        GXOBJVRamModeChar ramMode;
        int gxBank;
        if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
            ramMode = GX_GetOBJVRamModeChar();
            gxBank = GX_GetBankForOBJ();
        } else {
            ramMode = GX_GetOBJVRamModeChar();
            gxBank = GX_GetBankForOBJ();
        }

        int offset;
        switch (ramMode) {
        case GX_OBJVRAMMODE_CHAR_1D_32K:
            if (gxBank == GX_VRAM_OBJ_16_G || gxBank == GX_VRAM_OBJ_16_F) {
                offset = (512 - 16) * 32;
            } else {
                offset = (1024 - 16) * 32;
            }
            break;
        case GX_OBJVRAMMODE_CHAR_1D_128K:
            if (gxBank == GX_VRAM_OBJ_80_EF || gxBank == GX_VRAM_OBJ_80_EG) {
                offset = (2560 - 16) * 32;
            } else {
                offset = (4096 - 16) * 32;
            }
            break;
        default:
            offset = (2048 - 16) * 32;
            break;
        }

        if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
            GX_LoadOBJ(charData->pRawData, offset, 4 * 4 * 32);
        } else {
            GXS_LoadOBJ(charData->pRawData, offset, 4 * 4 * 32);
        }

        Heap_Free(ncgrFile);
    }
}
