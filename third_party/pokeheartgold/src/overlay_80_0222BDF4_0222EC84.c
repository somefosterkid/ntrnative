#include "global.h"

#include "list_menu.h"

void ov80_0222EC84(ListMenu *listMenu, u32 index, u8 onInit);

// Cursor-move callback (ov80_0222EB14 sets it as listMenuTemplate.cursorCallback).
void ov80_0222EC84(ListMenu *listMenu, u32 index, u8 onInit) {
    ListMenuGetTemplateField(listMenu, LISTMENUATTR_DATA);
}
