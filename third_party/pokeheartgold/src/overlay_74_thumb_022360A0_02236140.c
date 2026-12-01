#include "global.h"

#include "save.h"
#include "system.h"

#include "overlay_74_main_menu_util.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// Starts the async save, then polls it once per frame; returns the Save_WriteFileAsync status once it is running.
int ov74_022360B0(void) {
    MainMenuUtilManager *utilMan = &ov74_0223D454;
    int result;

    switch (utilMan->savingStatus) {
    case 0:
        sub_0201A728(4);
        Save_PrepareForAsyncWrite(utilMan->saveData, 2);
        utilMan->savingStatus++;
        break;
    case 1:
        result = Save_WriteFileAsync(utilMan->saveData);
        if (result == 3) {
            utilMan->savingStatus = MAIN_MENU_UTIL_SAVING_CORRUPT;
        } else if (result == 2) {
            utilMan->savingStatus = MAIN_MENU_UTIL_SAVING_OK;
        } else if (result == 1) {
            utilMan->savingStatus = 4;
        }
        if (result == 2 || result == 3) {
            sub_0201A738(4);
        }
        return result;
    }
    return 0;
}

void ov74_02236128(void) {
    if (ov74_0223D454.savingStatus == 4) {
        ov74_0223D454.savingStatus = 1;
    }
}
#endif

void ov74_02236140(void);

void ov74_02236140(void) {
    Save_Cancel(ov74_0223D454.saveData);
    ov74_0223D454.savingStatus = 3;
    sub_0201A738(4);
}

s32 ov74_0223615C(void);

s32 ov74_0223615C(void) {
    return ov74_0223D454.savingStatus;
}
