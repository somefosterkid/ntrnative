#include "applications/pc_boxes/icon_helper.h"

#include <nitro.h>
#include <string.h>

#include "generated/items.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"

#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"

BOOL MonIconHelper_Init(MonIconHelper *iconHelper, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList)
{
    NNSG2dImagePaletteProxy plttProxy;
    NNSG2dPaletteData *plttData;
    void *data;

    NNS_G2dInitImagePaletteProxy(&plttProxy);
    Graphics_LoadPartialPalette(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), NNS_G2D_VRAM_TYPE_2DMAIN, PLTT_OFFSET(2), HEAP_ID_BOX_GRAPHICS, &plttProxy);

    data = Graphics_GetPlttData(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), &plttData, HEAP_ID_BOX_GRAPHICS);

    if (data != NULL) {
        BOOL hasCompressInfo;
        NNSG2dPaletteCompressInfo *plttCompressInfo;

        NNS_G2dInitImagePaletteProxy(&plttProxy);
        hasCompressInfo = NNS_G2dGetUnpackedPaletteCompressInfo(data, &plttCompressInfo);
        BoxGraphics_BlendPltt(plttData->pRawData, plttData->pRawData, plttData->szByte / sizeof(u16), 0x57f, 8);

        if (hasCompressInfo) {
            NNS_G2dLoadPaletteEx(plttData, plttCompressInfo, PLTT_OFFSET(6), NNS_G2D_VRAM_TYPE_2DMAIN, &plttProxy);
        } else {
            NNS_G2dLoadPalette(plttData, PLTT_OFFSET(6), NNS_G2D_VRAM_TYPE_2DMAIN, &plttProxy);
        }

        Heap_Free(data);
    }

    iconHelper->iconCellBankBuffer = Graphics_GetCellBank(NARC_INDEX_GRAPHIC__BOX, 21, 1, &iconHelper->iconCellBank, HEAP_ID_BOX_GRAPHICS);
    iconHelper->iconAnimBankBuffer = Graphics_GetAnimBank(NARC_INDEX_GRAPHIC__BOX, 22, 1, &iconHelper->iconAnimBank, HEAP_ID_BOX_GRAPHICS);
    iconHelper->itemIconCellBankBuffer = Graphics_GetCellBank(NARC_INDEX_GRAPHIC__BOX, 23, 1, &iconHelper->itemIconCellBank, HEAP_ID_BOX_GRAPHICS);
    iconHelper->itemIconAnimBankBuffer = Graphics_GetAnimBank(NARC_INDEX_GRAPHIC__BOX, 24, 1, &iconHelper->itemIconAnimBank, HEAP_ID_BOX_GRAPHICS);
    iconHelper->iconNarc = NARC_ctor(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, HEAP_ID_BOX_GRAPHICS);

    if ((iconHelper->iconCellBankBuffer == NULL) || (iconHelper->iconAnimBankBuffer == NULL) || (iconHelper->iconNarc == NULL)) {
        return FALSE;
    }

    iconHelper->spriteList = spriteList;
    iconHelper->boxApp = boxApp;
    iconHelper->boxGraphics = boxGraphics;

    return TRUE;
}

void MonIconHelper_Free(MonIconHelper *iconHelper);

void MonIconHelper_InitIcons(MonIconHelper *unused, MonIcon *monIcon, u32 count);

void MonIconHelper_DeleteIcons(MonIconHelper *unused, MonIcon *monIcon, u32 count);

void MonIcon_Copy(const MonIcon *src, MonIcon *dest, u32 count);

void MonIconHelper_CreateIcon(MonIconHelper *iconHelper, BoxPokemon *boxMon, s32 x, s32 y, u32 headerPriority, u32 priority, u32 tileOffset, MonIcon *monIcon);

void MonIconHelper_CreateIconFromTiles(MonIconHelper *iconHelper, BoxPokemon *boxMon, u32 species, u32 spriteIndex, u8 *tileData, s32 x, s32 y, u32 headerPriority, u32 priority, u32 tileOffset, MonIcon *monIcon);

void MonIconHelper_UpdateTransparency(MonIconHelper *unused, MonIcon *monIcon, u32 mask);

void MonIconHelper_SetMarkings(MonIconHelper *unused, MonIcon *monIcon, u32 markings);

void MonIconHelper_SetHeldItem(MonIconHelper *unused, MonIcon *monIcon, u32 heldItem);

void MonIconHelper_UpdateIconForm(MonIconHelper *iconHelper, MonIcon *monIcon, BOOL isStored);

void MonIconHelper_ReadIconData(MonIconHelper *iconHelper, void *dest, u32 spriteIndex, u32 size);

void MonIconHelper_MoveIconTiles(MonIconHelper *iconHelper, MonIcon *monIcon, u32 tileOffset);

void MonIconHelper_SetIconAnim(MonIconHelper *unused, MonIcon *monIcon, enum MonIconAnim anim);

BOOL MonIconHelper_IsIconAnimDone(MonIconHelper *unused, MonIcon *monIcon);

void MonIconHelper_SetMultiSelectShading(MonIconHelper *unused, MonIcon *monIcon, BOOL isSelected);

NNSG2dCellDataBank *MonIconHelper_GetIconCellBank(MonIconHelper *iconHelper);

NNSG2dAnimBankData *MonIconHelper_GetIconAnimBank(MonIconHelper *iconHelper);
