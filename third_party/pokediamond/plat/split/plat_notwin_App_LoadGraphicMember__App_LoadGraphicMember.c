#include "pch/global_pch.h"
#define Bg_CopyTilemapBufferRangeToVRAM BgCopyOrUncompressTilemapBufferRangeToVram
#define Bg_GetTilemapBuffer GetBgTilemapBuffer
#define Bg_LoadPalette BG_LoadPlttData
#define Bg_LoadTilemapBuffer BG_LoadScreenTilemapData
#define Bg_LoadTiles BG_LoadCharTilesData
#define NARC_GetMemberSizeByIndexPair GetNarcMemberSizeByIdPair
/* App_LoadGraphicMember: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/fmt/g2d_Screen_data.h"
#include "nnsys/g2d/load/g2d_NCG_load.h"
#include "nnsys/g2d/load/g2d_NCL_load.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "unk_0208C098.h"

#include "unk_0208C098.h"
#include <nitro.h>
#include <string.h>
#include "bg_window.h"
#include "heap.h"
#include "narc.h"
#include "screen_fade.h"
#include "system.h"

void App_LoadGraphicMember(BgConfig *bgConfig, enum HeapID heapID, NARC *narc, int narcID, int memberIndex, int bgLayer, enum GraphicMemberType memberType, u16 memberSize, u16 offset)
{
    u32 narcSize;
    void *dest;
    NNSG2dCharacterData *ppCharData;
    NNSG2dScreenData *ppScrData;
    NNSG2dPaletteData *ppPltData;

    narcSize = NARC_GetMemberSizeByIndexPair(narcID, memberIndex);
    dest = Heap_AllocAtEnd(heapID, narcSize);

    NARC_ReadWholeMember(narc, memberIndex, (void *)dest);

    switch (memberType) {
    case GRAPHICSMEMBER_TILES:
        NNS_G2dGetUnpackedCharacterData(dest, &ppCharData);

        if (memberSize == 0) {
            memberSize = ppCharData->szByte;
        }

        Bg_LoadTiles(bgConfig, bgLayer, ppCharData->pRawData, memberSize, offset);
        break;
    case GRAPHICSMEMBER_TILEMAP:
        NNS_G2dGetUnpackedScreenData(dest, &ppScrData);

        if (memberSize == 0) {
            memberSize = ppScrData->szByte;
        }

        if (Bg_GetTilemapBuffer(bgConfig, bgLayer) != NULL) {
            Bg_LoadTilemapBuffer(bgConfig, bgLayer, ppScrData->rawData, memberSize);
        }

        Bg_CopyTilemapBufferRangeToVRAM(bgConfig, bgLayer, ppScrData->rawData, memberSize, offset);
        break;
    case GRAPHICSMEMBER_PALETTE:
        NNS_G2dGetUnpackedPaletteData(dest, &ppPltData);

        if (memberSize == 0) {
            memberSize = ppPltData->szByte;
        }

        Bg_LoadPalette(bgLayer, ppPltData->pRawData, memberSize, offset);
    }

    Heap_Free(dest);
}
