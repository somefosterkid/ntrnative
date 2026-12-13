#ifndef DP_NOTWIN_HG_BOX_GRAPHICS_H
#define DP_NOTWIN_HG_BOX_GRAPHICS_H

/* The PC box graphics group as the HGSS-text overlay 102 (ov15) pieces lay it out: ONE definition for every piece
 * that needs it. NOT Platinum's applications/pc_boxes layout (different members), hence a separate header. */

#include "global.h"
#include "bg_window.h"
#include "pokepic.h"
#include "sprite.h"
#include "sys_task.h"

struct BoxApplication;
struct BoxApplicationManager;
struct BoxCompareGraphics;
struct BoxDialGraphics;
struct BoxGraphics;
struct BoxItemIconGraphics;

typedef struct MonIcon {
    Sprite *sprite;
    NNSG2dImageProxy imageProxy;
    u32 spriteIndex;
    u16 plttIndex;
    u16 markings;
    u16 heldItem;
    u8 padding_32[2];
} MonIcon;
typedef struct BoxGraphics BoxGraphics;
typedef struct BoxItemIconGraphics BoxItemIconGraphics;
typedef struct BoxApplication BoxApplication;
typedef struct BoxApplicationManager BoxApplicationManager;
typedef struct BoxButtonsGraphics {
    SpriteList *spriteList;
    Sprite *sprite;
    void *cellBankBuffer;
    void *animBankBuffer;
    NNSG2dCellDataBank *cellBank;
    NNSG2dAnimBankData *animBank;
    NNSG2dImageProxy imageProxy;
    SpriteList *unusedSpriteList;
    const BoxApplication *unusedBoxApp;
    BoxGraphics *boxGraphics;
} BoxButtonsGraphics;
typedef struct MonIconHelper {
    void *iconAnimBankBuffer;
    NNSG2dAnimBankData *iconAnimBank;
    void *iconCellBankBuffer;
    u8 unused_0C;
    NNSG2dCellDataBank *iconCellBank;
    void *itemIconCellBankBuffer;
    void *itemIconAnimBankBuffer;
    NNSG2dCellDataBank *itemIconCellBank;
    NNSG2dAnimBankData *itemIconAnimBank;
    SpriteList *spriteList;
    u8 unused_28[24];
    const BoxApplication *boxApp;
    BoxGraphics *boxGraphics;
    NARC *iconNarc;
    u8 iconCharBuffer[(0x80 + ((4 * 4) * (8 * (8 / 2))))];
} MonIconHelper;
typedef struct BoxCompareGraphics BoxCompareGraphics;
typedef struct BoxView {
    u8 boxID;
    u8 unk_01;
    u8 currentPage;
    u8 previousPage;
    u32 scrollTicksRemaining;
    s32 scrollStartX;
    s32 bgScrollX;
    s32 scrollStepX;
    s32 scrollTargetX;
    u8 padding_18[24];
    u32 pendingBoxID;
    u32 pendingPage;
    fx32 unk_38[2][6];
    fx32 unk_68[2][6];
    u32 scrollStep;
    BOOL scrollDone;
    u16 boxCursorPosition;
    u8 wallpaperChangeStep;
    u8 taskBusy;
    u8 releaseAnimStep;
    u8 padding_A5[3];
    MonIcon icons[2][(5 * 6)];
    u8 iconTileData[(5 * 6)][(0x80 + ((4 * 4) * (8 * (8 / 2))))];
    u16 iconSpriteIndex[(5 * 6)];
    u16 species[(5 * 6)];
    u8 padding_5850[4];
    int unk_5854;
    int unk_5858;
    int compareModeXOffset;
    u16 unk_5860[9][16];
    MonIconHelper *monIconHelper;
    BgConfig *bgConfig;
    const BoxApplication *boxApp;
    BoxGraphics *boxGraphics;
} BoxView;
typedef struct BoxPartyGraphics {
    BoxGraphics *boxGraphics;
    BgConfig *bgConfig;
    SpriteList *unusedSpriteList;
    const BoxApplication *boxApp;
    BoxView *boxView;
    void *panelScreenBuffer;
    NNSG2dScreenData *panelScreenData;
    VecFx32 *shiftPositions;
    fx32 moveStepX;
    fx32 moveStepY;
    u8 animSlot;
    u8 shiftCount;
    u8 animFrame;
    u8 hiddenRows;
    BOOL isAnimating;
    u32 tilemapLeft;
    int xOffset;
    MonIconHelper *monIconHelper;
    MonIcon monIcons[6];
    u8 releaseAnimStep;
    u8 padding_175[3];
} BoxPartyGraphics;
typedef struct CoordinatesFX32 {
    fx32 x;
    fx32 y;
} CoordinatesFX32;
typedef struct BoxCursorGraphics {
    SpriteList *spriteList;
    Sprite *cursorSprite;
    Sprite *shadowSprite;
    Sprite *leftArrowSprite;
    Sprite *rightArrowSprite;
    void *cellBankBuffer;
    void *animBankBuffer;
    NNSG2dCellDataBank *cellBank;
    NNSG2dAnimBankData *animBank;
    NNSG2dImageProxy imageProxy;
    MonIconHelper *monIconHelper;
    MonIcon monIcon[(5 * 6)];
    CoordinatesFX32 heldIconOffsets[(5 * 6)];
    u32 heldIconCount;
    BoxView *box;
    BoxPartyGraphics *party;
    BoxItemIconGraphics *itemIconGraphics;
    s32 posX;
    s32 posY;
    s32 targetX;
    s32 targetY;
    s32 animX;
    s32 animY;
    s32 stepX;
    s32 stepY;
    u8 animPhase;
    u8 cursorLocation;
    u8 newCursorLocation;
    u8 moveStepsRemaining;
    u8 isAnimating;
    s8 boxCol;
    s8 boxRow;
    s8 partyPosition;
    u8 hasHeldMonIcon;
    u8 isHoldingItem;
    u8 shadowFollowsCursor;
    u8 padding_78F;
    const BoxApplication *boxApp;
    BoxGraphics *boxGraphics;
} BoxCursorGraphics;
typedef struct BoxDialGraphics BoxDialGraphics;
struct BoxItemIconGraphics {
    BOOL isMoveItemsMode;
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BgConfig *unusedBgConfig;
    SpriteList *spriteList;
    MonIconHelper *monIconHelper;
    BoxCursorGraphics *cursorGraphics;
    Sprite *sprites[3];
    int spriteRoles[3];
    int activeMoveCount;
    int shrinkingSprite;
};
typedef struct BoxMenuGraphics {
    BgConfig *bgConfig;
    u8 unused_04[4];
    const BoxApplication *unusedBoxApp;
    BoxGraphics *unusedBoxGraphics;
    MsgData *boxMessagesLoader;
    MsgData *menuItemsLoader;
    Window *windows;
    u16 isMessageBoxOpen;
    u16 isMenuOpen;
    int optionsFrame;
    void *markingsCharDataBuffer;
    NNSG2dCharacterData *markingsCharData;
    const MessageFormat *messageVariableBuffer;
    String *tempString;
    String *formattedString;
} BoxMenuGraphics;
typedef struct BoxPopupGraphics {
    BoxGraphics *boxGraphics;
    BgConfig *bgConfig;
    SpriteList *spriteList;
    const BoxApplication *boxApp;
    Window *windows;
    void *thumbnailCharDataBuffer;
    NNSG2dCharacterData *thumbnailCharData;
    void *thumbnailCellBankBuffer;
    NNSG2dCellDataBank *thumbnailCellBank;
    u8 unused_24[8];
    void *boxSelectionScreenBuffer;
    NNSG2dScreenData *boxSelectionScreenData;
    void *itemInfoScreenBuffer;
    NNSG2dScreenData *itemInfoScreenData;
    Bitmap thumbnailBitmap;
    MessagePrinter *monCountChars;
    Sprite *thumbnailSprites[18];
    Sprite *itemIconSprite;
    u32 boxMonCounts[18];
    SysTask *animTask;
    s32 selectedBoxID;
    u16 thumbnailFadePltts[8][(3 * (16))];
    u8 thumbnailCache[18][32 * 32];
    u8 isThumbnailCached[18];
    u8 padding_4BF6[2];
    MsgData *itemDescriptionsLoader;
    String *string;
} BoxPopupGraphics;
typedef struct PCMonPreviewDisplay {
    BOOL isActive;
    Window *windows;
    BgConfig *bgConfig;
    SpriteList *spriteList;
    const BoxApplication *boxApp;
    BoxGraphics *boxGraphics;
    MessagePrinter *dexNumChars;
    MessagePrinter *levelChars;
    PokepicManager *monSpriteManager;
    Pokepic *monSprite;
    void *infoFrameCellBankBuffer;
    NNSG2dCellDataBank *infoFrameCellBank;
    Sprite *infoFrameSprite;
    void *typeIconCellBankBuffer;
    NNSG2dCellDataBank *typeIconCellBank;
    Sprite *typeIconSprites[2];
    String *maleGenderText;
    String *femaleGenderText;
    SysTask *rotationTask;
    u8 padding_50[4];
} PCMonPreviewDisplay;
struct BoxGraphics {
    SysTask *drawSceneTask;
    SysTask *vBlankTask;
    SysTask *taskSlots[4];
    SpriteList *spriteList;
    G2dRenderer renderer;
    NNSG2dImagePaletteProxy imagePaletteProxy;
    PokepicManager *monSpriteManager;
    BgConfig *bgConfig;
    const BoxApplication *boxApp;
    MonIconHelper monIconHelper;
    BoxView box;
    BoxCursorGraphics cursorGraphics;
    BoxButtonsGraphics buttonsGraphics;
    PCMonPreviewDisplay previewDisplay;
    BoxMenuGraphics menuGraphics;
    BoxPopupGraphics popupGraphics;
    BoxPartyGraphics partyGraphics;
    BoxDialGraphics *dialGraphics;
    BoxItemIconGraphics *itemIconGraphics;
    BoxCompareGraphics *compareGraphics;
    const BoxApplicationManager *boxAppMan;
};

#endif
