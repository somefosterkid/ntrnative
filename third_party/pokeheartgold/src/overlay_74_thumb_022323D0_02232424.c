#include "global.h"
#include "overlay_74_gbamigrator.h"
extern s32 ov74_0223C9A8;

extern u16 ov74_0223C9D8;

s32 ov74_02232424(GBAMigrator *arg0, s32 arg1);

s32 ov74_02232424(GBAMigrator *arg0, s32 arg1) {
    s32 temp_r0;
    u16 *var_r2;
    temp_r0 = AGB_GetBoxMonData(&arg0->pokemonStorage->boxes[arg0->currentBox][arg1], 0xC, NULL);
    if ((*((u16 *)(((u8 *)(&ov74_0223C9A8)) + 0x30))) != 0) {
        var_r2 = &ov74_0223C9D8;
        do {
            if (temp_r0 == (*var_r2)) {
                return 1;
            }

            var_r2 += 1;
        } while ((*var_r2) != 0);
    }
    return 0;
}
