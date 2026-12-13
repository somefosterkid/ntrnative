#include "list_menu.h"

#include "global.h"

#include "font.h"
#include "heap.h"
#include "main.h"
#include "text.h"

void ListMenuPrintEntries(struct ListMenu *list, u16 startIndex, u16 yOffset, u16 count);
void ListMenuDrawCursor(struct ListMenu *list);
BOOL ListMenuChangeSelection(struct ListMenu *list, u8 updateCursorAndCallCallback, u8 count, u8 movingDown);
void ListMenuCallSelectionChangedCallback(struct ListMenu *list, u8 onInit);

struct ListMenu *ListMenuInit(const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u8 heapID) {
    struct ListMenu *list = Heap_Alloc((enum HeapID)heapID, sizeof(struct ListMenu));
    list->template = *template;
    list->cursor = ListMenuCursorNew((enum HeapID)heapID);
    list->cursorPos = cursorPos;
    list->itemsAbove = itemsAbove;
    list->unk_30 = 0;
    list->unk_31 = 0;
    list->taskId = 0xFF;
    list->unk_33 = 0;
    list->heapID = heapID;
    list->cursorPal = list->template.textColorFg;
    list->fillValue = list->template.textColorBg;
    list->cursorShadowPal = list->template.textColorShadow;
    list->lettersSpacing = list->template.letterSpacing;
    list->fontId = list->template.fontID;
    list->overrideEnabled = FALSE;
    if (list->template.count < list->template.maxDisplay) {
        list->template.maxDisplay = list->template.count;
    }
    ListMenuCursorSetColor(list->cursor, MAKE_TEXT_COLOR(list->template.textColorFg, list->template.textColorShadow, list->template.textColorBg));
    FillWindowPixelBuffer(list->template.window, list->template.textColorBg);
    ListMenuPrintEntries(list, list->cursorPos, 0, list->template.maxDisplay);
    ListMenuDrawCursor(list);
    ListMenuCallSelectionChangedCallback(list, TRUE);
    CopyWindowToVram(template->window);
    return list;
}

s32 ListMenu_ProcessInput(struct ListMenu *list) {
    list->unk_33 = 0;

    if (gSystem.newKeys & REG_PAD_KEYINPUT_A_MASK) {
        return list->template.choices[list->cursorPos + list->itemsAbove].index;
    } else if (gSystem.newKeys & REG_PAD_KEYINPUT_B_MASK) {
        return LIST_CANCEL;
    } else if (gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_UP_MASK) {
        if (!ListMenuChangeSelection(list, TRUE, 1, FALSE)) {
            list->unk_33 = 1;
        }
        return LIST_NOTHING_CHOSEN;
    } else if (gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_DOWN_MASK) {
        if (!ListMenuChangeSelection(list, TRUE, 1, TRUE)) {
            list->unk_33 = 2;
        }
        return LIST_NOTHING_CHOSEN;
    } else {
        u16 rightButton, leftButton;
        switch (list->template.pagerMode) {
        case LIST_NO_MULTIPLE_SCROLL:
        default:
            leftButton = FALSE;
            rightButton = FALSE;
            break;
        case LIST_MULTIPLE_SCROLL_DPAD:
            leftButton = (u16)(gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_LEFT_MASK);
            rightButton = (u16)(gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_RIGHT_MASK);
            break;
        case LIST_MULTIPLE_SCROLL_L_R:
            leftButton = (u16)(gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_L_MASK);
            rightButton = (u16)(gSystem.newAndRepeatedKeys & REG_PAD_KEYINPUT_R_MASK);
            break;
        }
        if (leftButton) {
            if (!ListMenuChangeSelection(list, TRUE, (u8)list->template.maxDisplay, FALSE)) {
                list->unk_33 = 3;
            }
            return LIST_NOTHING_CHOSEN;
        } else if (rightButton) {
            if (!ListMenuChangeSelection(list, TRUE, (u8)list->template.maxDisplay, TRUE)) {
                list->unk_33 = 4;
            }
            return LIST_NOTHING_CHOSEN;
        } else {
            return LIST_NOTHING_CHOSEN;
        }
    }
}

void DestroyListMenu(struct ListMenu *list, u16 *cursorPos, u16 *itemsAbove) {
    if (cursorPos != NULL) {
        *cursorPos = list->cursorPos;
    }
    if (itemsAbove != NULL) {
        *itemsAbove = list->itemsAbove;
    }
    DestroyListMenuCursorObj(list->cursor);
    Heap_FreeExplicit((enum HeapID)list->heapID, list);
}

void RedrawListMenu(struct ListMenu *list) {
    FillWindowPixelBuffer(list->template.window, list->template.textColorBg);
    ListMenuPrintEntries(list, list->cursorPos, 0, list->template.maxDisplay);
    ListMenuDrawCursor(list);
    CopyWindowToVram(list->template.window);
}

s32 ListMenuTestInputInternal(struct ListMenu *list, const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u16 updateFlag, u16 input, u16 *newCursorPos, u16 *newItemsAbove) {
    if (template != NULL) {
        list->template = *template;
    }
    list->cursorPos = cursorPos;
    list->itemsAbove = itemsAbove;
    list->unk_30 = 0;
    list->unk_31 = 0;

    if (input == REG_PAD_KEYINPUT_UP_MASK) {
        ListMenuChangeSelection(list, (u8)updateFlag, 1, FALSE);
    } else if (input == REG_PAD_KEYINPUT_DOWN_MASK) {
        ListMenuChangeSelection(list, (u8)updateFlag, 1, TRUE);
    }
    if (newCursorPos != NULL) {
        *newCursorPos = list->cursorPos;
    }
    if (newItemsAbove != NULL) {
        *newItemsAbove = list->itemsAbove;
    }
    return -1;
}

s32 ListMenuTestInput(struct ListMenu *list, const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u16 input, u16 *newCursorPos, u16 *newItemsAbove) {
    return ListMenuTestInputInternal(list, template, cursorPos, itemsAbove, FALSE, input, newCursorPos, newItemsAbove);
}

void ListMenuOverrideSetColors(struct ListMenu *list, u8 cursorPal, u8 fillValue, u8 cursorShadowPal) {
    list->cursorPal = cursorPal;
    list->fillValue = fillValue;
    list->cursorShadowPal = cursorShadowPal;
    list->overrideEnabled = TRUE;
}

void ListMenuGetCurrentItemArrayId(struct ListMenu *list, u16 *index_p) {
    *index_p = (u16)(list->cursorPos + list->itemsAbove);
}

void ListMenuGetScrollAndRow(struct ListMenu *list, u16 *cursorPos_p, u16 *itemsAbove_p) {
    if (cursorPos_p != NULL) {
        *cursorPos_p = list->cursorPos;
    }
    if (itemsAbove_p != NULL) {
        *itemsAbove_p = list->itemsAbove;
    }
}

u8 ListMenuGetUnk33(struct ListMenu *list) {
    return list->unk_33;
}

s32 ListMenuGetValueByArrayId(struct ListMenu *list, s32 index) {
    return list->template.choices[index].index;
}

intptr_t ListMenuGetTemplateField(struct ListMenu *list, u32 attr) {
    switch (attr) {
    case 0:
        return (intptr_t)list->template.cursorCallback;
    case 1:
        return (intptr_t)list->template.printCallback;
    case 2:
        return (intptr_t)list->template.count;
    case 3:
        return (intptr_t)list->template.maxDisplay;
    case 4:
        break;
    case 5:
        return (intptr_t)list->template.headerXOffset;
    case 6:
        return (intptr_t)list->template.textXOffset;
    case 7:
        return (intptr_t)list->template.cursorXOffset;
    case 8:
        return (intptr_t)list->template.yOffset;
    case 9:
        return (intptr_t)(GetFontAttribute((u8)list->template.fontID, 1) + list->template.lineSpacing);
    case 10:
        return (intptr_t)list->template.textColorFg;
    case 11:
        return (intptr_t)list->template.textColorBg;
    case 12:
        return (intptr_t)list->template.textColorShadow;
    case 13:
        return (intptr_t)list->template.letterSpacing;
    case 14:
        return (intptr_t)list->template.lineSpacing;
    case 15:
        return (intptr_t)list->template.pagerMode;
    case 16:
        return (intptr_t)list->template.fontID;
    case 17:
        return (intptr_t)list->template.cursorType;
    case 18:
        return (intptr_t)list->template.window;
    case 19:
        return (intptr_t)list->template.parent;
    }

    return -1;
}

void ListMenuSetTemplateField(struct ListMenu *list, u32 attr, intptr_t value) {
    switch (attr) {
    case 0:
        list->template.cursorCallback = (LM_MoveCursorFunc_t)value;
        break;
    case 1:
        list->template.printCallback = (LM_ItemPrintFunc_t)value;
        break;
    case 2:
        list->template.count = (u16)value;
        break;
    case 3:
        list->template.maxDisplay = (u16)value;
        break;
    case 4:
        break;
    case 5:
        list->template.headerXOffset = (u8)value;
        break;
    case 6:
        list->template.textXOffset = (u8)value;
        break;
    case 7:
        list->template.cursorXOffset = (u8)value;
        break;
    case 8:
        list->template.yOffset = (u8)value;
        break;
    case 9:
        break;
    case 10:
        list->template.textColorFg = (u8)value;
        break;
    case 11:
        list->template.textColorBg = (u8)value;
        break;
    case 12:
        list->template.textColorShadow = (u8)value;
        break;
    case 13:
        list->template.letterSpacing = (u8)value;
        break;
    case 14:
        list->template.lineSpacing = (u8)value;
        break;
    case 15:
        list->template.pagerMode = (u8)value;
        break;
    case 16:
        list->template.fontID = (u8)value;
        break;
    case 17:
        list->template.cursorType = (u8)value;
        break;
    case 18:
        list->template.window = (struct Window *)value;
        break;
    case 19:
        list->template.parent = (void *)value;
        break;
    }
}

void ListMenuGetItemStr(struct ListMenu *list, struct StringList *items) {
    list->template.choices = items;
}

void ListMenuPrint(struct ListMenu *list, struct String *str, u8 x, u8 y) {
    if (str != NULL) {
        if (list->overrideEnabled) {
            AddTextPrinterParameterized3(list->template.window, list->fontId, str, x, y, 0xFF, MAKE_TEXT_COLOR(list->cursorPal, list->cursorShadowPal, list->fillValue), list->lettersSpacing, 0, NULL);
        } else {
            AddTextPrinterParameterized3(list->template.window, list->template.fontID, str, x, y, 0xFF, MAKE_TEXT_COLOR(list->template.textColorFg, list->template.textColorShadow, list->template.textColorBg), list->template.letterSpacing, 0, NULL);
        }
    }
}

void ListMenuPrintEntries(struct ListMenu *list, u16 startIndex, u16 yOffset, u16 count) {
    s32 i;
    u8 x, y;
    u8 yMultiplier = (u8)(GetFontAttribute((u8)list->template.fontID, 1) + list->template.lineSpacing);

    for (i = 0; i < count; i++) {
        if (list->template.choices[startIndex].index != LIST_HEADER) {
            x = list->template.textXOffset;
        } else {
            x = list->template.headerXOffset;
        }
        y = (u8)((yOffset + i) * yMultiplier + list->template.yOffset);
        if (list->template.printCallback != NULL) {
            list->template.printCallback(list, list->template.choices[startIndex].index, y);
        }
        ListMenuPrint(list, list->template.choices[startIndex].entry, x, y);
        startIndex++;
    }
}

void ListMenuDrawCursor(struct ListMenu *list) {
    u8 yMultiplier = (u8)(GetFontAttribute((u8)list->template.fontID, 1) + list->template.lineSpacing);
    u8 x = list->template.cursorXOffset;
    u8 y = (u8)(list->itemsAbove * yMultiplier + list->template.yOffset);
    switch (list->template.cursorType) {
    case 0:
        ListMenuUpdateCursorObj(list->cursor, list->template.window, x, y);
        break;
    case 1:
    case 2: // leftover
    case 3: // leftover
        break;
    }
}

void ListMenuErasePrintedCursor(struct ListMenu *list, u16 itemsAbove) {
    switch (list->template.cursorType) {
    case 0:
        u8 yMultiplier = (u8)(GetFontAttribute(list->template.fontID, 1) + list->template.lineSpacing);
        u8 width = 8;
        u8 height = 16;
        FillWindowPixelRect(list->template.window,
            list->template.textColorBg,
            list->template.cursorXOffset,
            (u16)(itemsAbove * yMultiplier + list->template.yOffset),
            width,
            height);
        break;
    case 1:
    case 2: // leftover
    case 3: // leftover
        break;
    }
}

u8 ListMenuUpdateSelectedRowIndexAndScrollOffset(struct ListMenu *list, u8 movingDown) {
    u32 cursorPos;
    u16 itemsAbove;
    u16 newRow;

    itemsAbove = list->itemsAbove;
    cursorPos = list->cursorPos;

    if (!movingDown) {
        if (list->template.maxDisplay == 1) {
            newRow = 0;
        } else {
            newRow = (u16)(list->template.maxDisplay - ((list->template.maxDisplay / 2) + (list->template.maxDisplay % 2)) - 1);
        }

        if (cursorPos == 0) {
            while (itemsAbove != 0) {
                itemsAbove--;
                if (list->template.choices[cursorPos + itemsAbove].index != LIST_HEADER) {
                    list->itemsAbove = itemsAbove;
                    return 1;
                }
            }
            return 0;
        } else {
            while (itemsAbove > newRow) {
                itemsAbove--;
                if (list->template.choices[cursorPos + itemsAbove].index != LIST_HEADER) {
                    list->itemsAbove = itemsAbove;
                    return 1;
                }
            }
            list->itemsAbove = newRow;
            list->cursorPos = (u16)(cursorPos - 1);
        }
    } else {
        if (list->template.maxDisplay == 1) {
            newRow = 0;
        } else {
            newRow = (u16)((list->template.maxDisplay / 2) + (list->template.maxDisplay % 2));
        }

        if (cursorPos == list->template.count - list->template.maxDisplay) {
            while (itemsAbove < list->template.maxDisplay - 1) {
                itemsAbove++;
                if (list->template.choices[cursorPos + itemsAbove].index != LIST_HEADER) {
                    list->itemsAbove = itemsAbove;
                    return 1;
                }
            }
            return 0;
        } else {
            while (itemsAbove < newRow) {
                itemsAbove++;
                if (list->template.choices[cursorPos + itemsAbove].index != LIST_HEADER) {
                    list->itemsAbove = itemsAbove;
                    return 1;
                }
            }
            list->itemsAbove = newRow;
            list->cursorPos = (u16)(cursorPos + 1);
        }
    }
    return 2;
}

void ListMenuScroll(struct ListMenu *list, u8 count, u8 movingDown) {
    if (count >= list->template.maxDisplay) {
        FillWindowPixelBuffer(list->template.window, list->template.textColorBg);
        ListMenuPrintEntries(list, list->cursorPos, 0, list->template.maxDisplay);
    } else {
        u8 yMultiplier = (u8)(GetFontAttribute((u8)list->template.fontID, 1) + list->template.lineSpacing);

        if (!movingDown) {
            u16 y, width, height;

            ScrollWindow(list->template.window, 1, (u8)(count * yMultiplier), (u8)((list->template.textColorBg << 4) | list->template.textColorBg));
            ListMenuPrintEntries(list, list->cursorPos, 0, count);

            y = (u16)((list->template.maxDisplay * yMultiplier) + list->template.yOffset);
            width = GetWindowWidth(list->template.window);
            height = GetWindowHeight(list->template.window);
            FillWindowPixelRect(list->template.window,
                list->template.textColorBg,
                0,
                y,
                (u16)(width * 8),
                (u16)(height * 8 - y));
        } else {
            u32 width;

            ScrollWindow(list->template.window, 0, (u8)(count * yMultiplier), (u8)((list->template.textColorBg << 4) | list->template.textColorBg));
            ListMenuPrintEntries(list, (u16)(list->cursorPos + (list->template.maxDisplay - count)), (u16)(list->template.maxDisplay - count), count);

            width = GetWindowWidth(list->template.window);
            FillWindowPixelRect(list->template.window,
                list->template.textColorBg,
                0,
                0,
                (u16)(width * 8),
                list->template.yOffset);
        }
    }
}

BOOL ListMenuChangeSelection(struct ListMenu *list, u8 updateCursorAndCallCallback, u8 count, u8 movingDown) {
    u16 oldSelectedRow;
    u8 selectionChange, i, cursorCount;

    oldSelectedRow = list->itemsAbove;
    cursorCount = 0;
    selectionChange = 0;
    for (i = 0; i < count; i++) {
        do {
            u8 ret = ListMenuUpdateSelectedRowIndexAndScrollOffset(list, movingDown);

            selectionChange |= ret;
            if (ret != 2) {
                break;
            }
            cursorCount++;
        } while (list->template.choices[list->cursorPos + list->itemsAbove].index == LIST_HEADER);
    }

    if (updateCursorAndCallCallback) {
        switch (selectionChange) {
        case 0:
        default:
            return TRUE;
        case 1:
            ListMenuErasePrintedCursor(list, oldSelectedRow);
            ListMenuDrawCursor(list);
            ListMenuCallSelectionChangedCallback(list, FALSE);
            CopyWindowToVram(list->template.window);
            break;
        case 2:
        case 3:
            ListMenuErasePrintedCursor(list, oldSelectedRow);
            ListMenuScroll(list, cursorCount, movingDown);
            ListMenuDrawCursor(list);
            ListMenuCallSelectionChangedCallback(list, FALSE);
            CopyWindowToVram(list->template.window);
            break;
        }
    }
    return FALSE;
}

void ListMenuCallSelectionChangedCallback(struct ListMenu *list, u8 onInit) {
    if (list->template.cursorCallback != NULL) {
        list->template.cursorCallback(list, list->template.choices[list->cursorPos + list->itemsAbove].index, onInit);
    }
}

void ListMenuCopyToVram(struct ListMenu *list) {
    CopyWindowToVram(list->template.window);
}
