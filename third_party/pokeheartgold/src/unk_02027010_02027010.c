#include "global.h"

#include "unk_02027010.h"

extern const char _020F6458[];

void sub_02027010(void) {
    FSArchive *arc;
    CARDRomHeader *header;

    if (!FS_IsAvailable()) {
        OS_Terminate();
        return;
    }

    if (*(u32 *)(HW_MAIN_MEM + 0x007ff00c) == 0) {
        CARD_Init();
        MI_CpuCopy8((const void *)HW_ROM_HEADER_BUF, (void *)(HW_MAIN_MEM + 0x007ff000), HW_CARD_ROM_HEADER_SIZE);
        MI_CpuCopy8((const void *)HW_ROM_HEADER_BUF, (void *)HW_CARD_ROM_HEADER, HW_CARD_ROM_HEADER_SIZE);
        *(u32 *)(HW_MAIN_MEM + 0x007ff00c) = 0x4A414441;
    }

    arc = FS_FindArchive(_020F6458, 3);
    header = (CARDRomHeader *)(HW_MAIN_MEM + 0x007ff000);
    arc->fat = header->fat.offset;
    arc->fat_size = header->fat.length;
    arc->fnt = header->fnt.offset;
    arc->fnt_size = header->fnt.length;
    if (header->game_code != 0x4A414441 || header->maker_code != 0x3130) {
        OS_Terminate();
    }
}
