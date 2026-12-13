#include "applications/berry_tag.h"

#include <nitro.h>
#include <string.h>

#include "constants/items.h"

#include "berry_data.h"
#include "berry_tag_data.h"
#include "bg_window.h"
#include "camera.h"
#include "font.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "spider_graph.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "unk_0202419C.h"
#include "unk_0208C098.h"

#include "res/graphics/berry_tag/berry_tag.naix"
#include "res/text/bank/berry_tags.h"

enum {
    BERRY_TAG_STATE_WAIT_LOADING = 0,
    BERRY_TAG_STATE_HANDLE_INPUT,
    BERRY_TAG_STATE_WAIT_FADE,
    BERRY_TAG_STATE_EXIT,
};

enum {
    BERRY_TAG_FADE_STATE_FADING_OUT = 0,
    BERRY_TAG_FADE_STATE_FADED_OUT,
    BERRY_TAG_FADE_STATE_FADING_IN,
};

enum BerryTagWindow {
    BERRY_TAG_WINDOW_LABEL_BERRY_TAG = 0,
    BERRY_TAG_WINDOW_NAME,
    BERRY_TAG_WINDOW_LABEL_SPICY,
    BERRY_TAG_WINDOW_LABEL_DRY,
    BERRY_TAG_WINDOW_LABEL_SWEET,
    BERRY_TAG_WINDOW_LABEL_BITTER,
    BERRY_TAG_WINDOW_LABEL_SOUR,
    BERRY_TAG_WINDOW_LABEL_SIZE,
    BERRY_TAG_WINDOW_SIZE,
    BERRY_TAG_WINDOW_LABEL_FIRM,
    BERRY_TAG_WINDOW_FIRMNESS,
    BERRY_TAG_WINDOW_DESCRIPTION,
    MAX_BERRY_TAG_WINDOW,
};

typedef struct BerryTag {
    BgConfig *bgConfig;
    Window windows[MAX_BERRY_TAG_WINDOW];
    MessageLoader *messageLoader;
    StringTemplate *stringTemplate;
    FontSpecialCharsContext *specialChars;
    Camera *camera;
    SpiderGraph graph;
    BerryTagData *outsideData;
    BerryData *berryData;
    u8 fadeState;
    u8 alpha;
} BerryTag;

void BerryTag_VBlankCallback(void *data);
void BerryTag_SetVRAMBanks(void);
void BerryTag_InitBgs(BgConfig *bgConfig);
void BerryTag_FreeBgs(BgConfig *bgConfig);
void BerryTag_LoadGraphics(BerryTag *berryTag, NARC *narc);
void BerryTag_SetAlphaBlending(void);
void BerryTag_InitStrings(BerryTag *berryTag);
void BerryTag_Free(BerryTag *berryTag);
void BerryTag_AddWindows(BerryTag *berryTag);
void BerryTag_RemoveWindows(Window *windows);
void BerryTag_LoadBerryGraphics(BerryTag *berryTag, NARC *narc);
void BerryTag_PrintString(BerryTag *berryTag, u8 line);
void BerryTag_PrintStrings(BerryTag *berryTag);
int BerryTag_WaitLoading(BerryTag *berryTag);
int BerryTag_HandleInput(BerryTag *berryTag);
int BerryTag_WaitFade(BerryTag *berryTag);
u8 BerryTag_IsScreenFadeDone(BerryTag *berryTag);
u32 BerryTag_FindBerry(u32 *entries, u32 berryID, s32 direction);
void BerryTag_ChangeBerry(BerryTag *berryTag);
void BerryTag_InitG3(void);
void BerryTag_Update3DGfx(BerryTag *berryTag);
void BerryTag_DeleteCamera(BerryTag *berryTag);
void BerryTag_SetupCamera(BerryTag *berryTag);
void BerryTag_InitGraph(BerryTag *berryTag);
void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);
void BerryTag_UpdateGraph(BerryTag *berryTag);
void BerryTag_DrawGraph(SpiderGraphRectangle *rects);
void BerryTag_UpdateVec(VecFx16 *currVec, VecFx16 *deltaVec);
void BerryTag_SetVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);
void BerryTag_SetVecFromValue(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 value);
u32 BerryTag_GetTiles(u32 berryID);
u32 BerryTag_GetPalette(u32 berryID);

extern const WindowTemplate sWindowTemplates[MAX_BERRY_TAG_WINDOW];

extern const SpiderGraphVtxBounds sGraphRectBounds[][MAX_SPIDER_GRAPH_RECT_VTX];

BOOL BerryTag_Init(ApplicationManager *appMan, int *state);

BOOL BerryTag_Main(ApplicationManager *appMan, int *state);

BOOL BerryTag_Exit(ApplicationManager *appMan, int *state);

void BerryTag_VBlankCallback(void *data);

void BerryTag_SetVRAMBanks(void);

void BerryTag_InitBgs(BgConfig *bgConfig);

void BerryTag_FreeBgs(BgConfig *bgConfig);

void BerryTag_LoadGraphics(BerryTag *berryTag, NARC *narc);

void BerryTag_SetAlphaBlending(void);

void BerryTag_InitStrings(BerryTag *berryTag);

void BerryTag_Free(BerryTag *berryTag)
{
    MessageLoader_Free(berryTag->messageLoader);
    FontSpecialChars_Free(berryTag->specialChars);
    StringTemplate_Free(berryTag->stringTemplate);
}

void BerryTag_AddWindows(BerryTag *berryTag)
{
    for (u32 i = 0; i < NELEMS(sWindowTemplates); i++) {
        Window_AddFromTemplate(berryTag->bgConfig, &berryTag->windows[i], &sWindowTemplates[i]);
    }
}

void BerryTag_RemoveWindows(Window *windows)
{
    for (u32 i = 0; i < NELEMS(sWindowTemplates); i++) {
        Window_Remove(&windows[i]);
    }
}

void BerryTag_PrintLabel(BerryTag *berryTag, enum BerryTagWindow windowID, u32 entryID, u32 color)
{
    Window *window = &berryTag->windows[windowID];
    String *string = MessageLoader_GetNewString(berryTag->messageLoader, entryID);
    u32 width = Font_CalcStringWidth(FONT_SYSTEM, string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, (Window_GetWidth(window) * 8 - width) / 2, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintLabelBerryTag(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_BERRY_TAG], 4);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_BERRY_TAG, BerryTag_Text_BerryTag, TEXT_COLOR(1, 2, 4));
}

void BerryTag_PrintLabelSpicy(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_SPICY], 0);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_SPICY, BerryTag_Text_Spicy, TEXT_COLOR(15, 2, 0));
}

void BerryTag_PrintLabelDry(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_DRY], 0);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_DRY, BerryTag_Text_Dry, TEXT_COLOR(15, 2, 0));
}

void BerryTag_PrintLabelSweet(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_SWEET], 0);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_SWEET, BerryTag_Text_Sweet, TEXT_COLOR(15, 2, 0));
}

void BerryTag_PrintLabelBitter(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_BITTER], 0);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_BITTER, BerryTag_Text_Bitter, TEXT_COLOR(15, 2, 0));
}

void BerryTag_PrintLabelSour(BerryTag *berryTag)
{
    Window_FillTilemap(&berryTag->windows[BERRY_TAG_WINDOW_LABEL_SOUR], 0);
    BerryTag_PrintLabel(berryTag, BERRY_TAG_WINDOW_LABEL_SOUR, BerryTag_Text_Sour, TEXT_COLOR(15, 2, 0));
}

void BerryTag_PrintName(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_NAME];
    Window_FillTilemap(window, 0);
    FontSpecialChars_DrawPartyScreenLevelText(berryTag->specialChars, SPECIAL_CHAR_NUMBER, window, 0, 5);

    String *formatString = MessageLoader_GetNewString(berryTag->messageLoader, BerryTag_Text_BerryID);
    String *string = String_Init((2 + 1) * 2, HEAP_ID_BERRY_TAG);

    StringTemplate_SetNumber(berryTag->stringTemplate, 0, berryTag->outsideData->currentBerryID + 1, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_Format(berryTag->stringTemplate, string, formatString);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 16, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(formatString);
    String_Free(string);

    formatString = BerryData_AllocAndGetName(berryTag->outsideData->currentBerryID, HEAP_ID_BERRY_TAG);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, formatString, 40, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(formatString);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintDescription(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_DESCRIPTION];
    Window_FillTilemap(window, 0);

    String *string = BerryData_AllocAndGetDescription(berryTag->outsideData->currentBerryID, HEAP_ID_BERRY_TAG);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintLabelFirm(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_LABEL_FIRM];
    Window_FillTilemap(window, 0);

    String *string = MessageLoader_GetNewString(berryTag->messageLoader, BerryTag_Text_LabelFirm);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintFirmness(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_FIRMNESS];
    Window_FillTilemap(window, 0);

    u32 firmness = BerryData_GetAttribute(berryTag->berryData, BERRYATTR_FIRMNESS);
    if (firmness != 0) {
        firmness--;
    }

    String *string = MessageLoader_GetNewString(berryTag->messageLoader, 11 + firmness);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintLabelSize(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_LABEL_SIZE];
    Window_FillTilemap(window, 0);

    String *string = MessageLoader_GetNewString(berryTag->messageLoader, BerryTag_Text_LabelSize);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintSize(BerryTag *berryTag)
{
    Window *window = &berryTag->windows[BERRY_TAG_WINDOW_SIZE];
    Window_FillTilemap(window, 0);

    u32 size = BerryData_GetAttribute(berryTag->berryData, BERRYATTR_SIZE);
    size = ((size * 1000) / 254 + 5) / 10;
    String *formatString = MessageLoader_GetNewString(berryTag->messageLoader, BerryTag_Text_Size);
    String *string = String_Init(32, HEAP_ID_BERRY_TAG);

    StringTemplate_SetNumber(berryTag->stringTemplate, 0, size / 10, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(berryTag->stringTemplate, 1, size % 10, 1, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_Format(berryTag->stringTemplate, string, formatString);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    String_Free(formatString);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void BerryTag_PrintString(BerryTag *berryTag, u8 line)
{
    switch (line) {
    case 0:
        BerryTag_PrintLabelBerryTag(berryTag);
        break;
    case 1:
        BerryTag_PrintLabelSpicy(berryTag);
        break;
    case 2:
        BerryTag_PrintName(berryTag);
        break;
    case 3:
        BerryTag_PrintLabelSour(berryTag);
        BerryTag_PrintLabelDry(berryTag);
        break;
    case 4:
        BerryTag_PrintLabelSweet(berryTag);
        BerryTag_PrintLabelBitter(berryTag);
        break;
    case 5:
        BerryTag_PrintLabelSize(berryTag);
        BerryTag_PrintSize(berryTag);
        break;
    case 6:
        BerryTag_PrintLabelFirm(berryTag);
        BerryTag_PrintFirmness(berryTag);
        break;
    case 7:
        BerryTag_PrintDescription(berryTag);
        break;
    }
}

void BerryTag_PrintStrings(BerryTag *berryTag)
{
    for (u32 i = 0; i < 8; i++) {
        BerryTag_PrintString(berryTag, i);
    }
}

int BerryTag_WaitLoading(BerryTag *berryTag)
{
    if (IsScreenFadeDone() == TRUE) {
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG2, 16, 0);
        return BERRY_TAG_STATE_HANDLE_INPUT;
    }

    return BERRY_TAG_STATE_WAIT_LOADING;
}

int BerryTag_HandleInput(BerryTag *berryTag)
{
    u32 berryID;

    if (JOY_HELD(PAD_KEY_UP)) {
        berryID = BerryTag_FindBerry(berryTag->outsideData->entries, berryTag->outsideData->currentBerryID, -1);

        if (berryTag->outsideData->currentBerryID != berryID) {
            berryTag->outsideData->currentBerryID = berryID;
            berryTag->alpha = 0;
            berryTag->fadeState = BERRY_TAG_FADE_STATE_FADING_OUT;

            if ((berryTag->outsideData->index == 3) && (berryTag->outsideData->scroll != 0)) {
                berryTag->outsideData->scroll--;
            } else {
                berryTag->outsideData->index--;
            }

            return BERRY_TAG_STATE_WAIT_FADE;
        }

        return BERRY_TAG_STATE_HANDLE_INPUT;
    }

    if (JOY_HELD(PAD_KEY_DOWN)) {
        berryID = BerryTag_FindBerry(berryTag->outsideData->entries, berryTag->outsideData->currentBerryID, 1);

        if (berryTag->outsideData->currentBerryID != berryID) {
            berryTag->outsideData->currentBerryID = berryID;
            berryTag->alpha = 0;
            berryTag->fadeState = BERRY_TAG_FADE_STATE_FADING_OUT;

            if ((berryTag->outsideData->index == 5) && (berryTag->outsideData->scroll + 9 < berryTag->outsideData->count)) {
                berryTag->outsideData->scroll++;
            } else {
                berryTag->outsideData->index++;
            }

            return BERRY_TAG_STATE_WAIT_FADE;
        }

        return BERRY_TAG_STATE_HANDLE_INPUT;
    }

    if (JOY_NEW(PAD_BUTTON_B) || (gSystem.touchPressed)) {
        App_StartScreenFade(TRUE, HEAP_ID_BERRY_TAG);
        return BERRY_TAG_STATE_EXIT;
    }

    return BERRY_TAG_STATE_HANDLE_INPUT;
}

u8 BerryTag_IsScreenFadeDone(BerryTag *berryTag)
{
    return IsScreenFadeDone();
}

int BerryTag_WaitFade(BerryTag *berryTag)
{
    int state = BERRY_TAG_STATE_WAIT_FADE;

    if (berryTag->fadeState == BERRY_TAG_FADE_STATE_FADING_OUT) {
        berryTag->alpha += 4;

        if (berryTag->alpha == 16) {
            berryTag->fadeState = BERRY_TAG_FADE_STATE_FADED_OUT;
        }
    } else if (berryTag->fadeState == BERRY_TAG_FADE_STATE_FADED_OUT) {
        BerryTag_ChangeBerry(berryTag);
        berryTag->fadeState = BERRY_TAG_FADE_STATE_FADING_IN;
    } else {
        berryTag->alpha -= 4;

        if (berryTag->alpha == 0) {
            berryTag->fadeState = BERRY_TAG_FADE_STATE_FADING_OUT;
            state = BERRY_TAG_STATE_HANDLE_INPUT;
        }
    }

    G2_ChangeBlendAlpha(16 - berryTag->alpha, berryTag->alpha);

    return state;
}

void BerryTag_LoadBerryGraphics(BerryTag *berryTag, NARC *narc);

u32 BerryTag_GetTiles(u32 berryID);

u32 BerryTag_GetPalette(u32 berryID);

// this assumes that direction is only ever -1 or 1
u32 BerryTag_FindBerry(u32 *entries, u32 berryID, s32 direction);

void BerryTag_ChangeBerry(BerryTag *berryTag);

void BerryTag_InitG3(void);

void BerryTag_Update3DGfx(BerryTag *berryTag);

void BerryTag_DeleteCamera(BerryTag *berryTag);

void BerryTag_SetupCamera(BerryTag *berryTag);

void BerryTag_DrawGraph(SpiderGraphRectangle *rects);

void BerryTag_UpdateVec(VecFx16 *currVec, VecFx16 *deltaVec);

void BerryTag_UpdateGraph(BerryTag *berryTag);

void BerryTag_InitGraph(BerryTag *berryTag);

void BerryTag_SetVecFromValue(const SpiderGraphVtxBounds *bounds, VecFx16 *outVec, u8 value);

void BerryTag_SetVecDifference(VecFx16 *startVec, VecFx16 *endVec, VecFx16 *outVec);

void BerryTag_InitMaxAndDeltaRects(BerryTag *berryTag);
