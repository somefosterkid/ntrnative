/* D/P NamingScreen (Platinum's applications/naming_screen.c private layout; D/P offsets: genericNamesMsgLoader 0x170, spriteList 0x188,
   spriteResourceCollections 0x2B4, spriteResources 0x2C4, mon icon 0x4B4..0x4C0) shared by the no-twin D/P naming screen pieces. */
#ifndef DP_NOTWIN_NAMING_SCREEN_DP_H
#define DP_NOTWIN_NAMING_SCREEN_DP_H

#include <nitro.h>
#include "constants/charcode.h"
#include "constants/graphics.h"
#include "constants/heap.h"

#include "applications/naming_screen.h"
#include <string.h>
#include "constants/charcode.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "charcode.h"
#include "charcode_util.h"
#include "font.h"
#include "game_options.h"
#include "genders.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pc_boxes.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "species.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "unk_02012744.h"
#include "unk_0201567C.h"
#include "vram_transfer.h"


// if these are modified, NamingScreen_InitializeCharsGraphics
// and calls to NamingScreen_PrintChars need to be adjusted.
#define NMS_NUM_ROWS 6
#define NMS_NUM_COLS 13

enum NamingScreenControlChars {
    NMS_CONTROL_DAKU = 0xD001,
    NMS_CONTROL_HANDAKU,
    NMS_CONTROL_SPACE,
    NMS_CONTROL_SKIP,
    NMS_BUTTON_START = 0xE001,
    NMS_BUTTON_PAGE_UPPER,
    NMS_BUTTON_PAGE_LOWER,
    NMS_BUTTON_PAGE_OTHERS,
    NMS_BUTTON_PAGE_JP_UNUSED,
    NMS_BUTTON_PAGE_JP_UNUSED_2,
    NMS_BUTTON_BACK,
    NMS_BUTTON_OK,
};

enum NamingScreenAppState {
    NMS_APP_STATE_WAIT_FADE_IN = 0,
    NMS_APP_STATE_INITIAL_DELAY,
    NMS_APP_STATE_RUNNING,
    NMS_APP_STATE_WAIT_FADE_OUT,
};

enum NamingScreenState {
    NMS_STATE_PROCESS_INPUTS = 4,
    NMS_STATE_PRINT_BATTLE_MESSAGE,
    NMS_STATE_WAIT_BATTLE_MESSAGE,
    NMS_STATE_START_FADE_OUT,
};

enum ChangeCharsState {
    CC_STATE_LOAD_GRAPHICS = 0,
    CC_STATE_SET_INITIAL_POSITION,
    CC_STATE_SLIDE_IN,
    CC_STATE_FINISH_SLIDING_OUT,
    CC_STATE_NOTHING,
};

enum NamingScreenSprite {
    NMS_SPRITE_UPPER_BUTTON = 0,
    NMS_SPRITE_LOWER_BUTTON,
    NMS_SPRITE_OTHERS_BUTTON,
    NMS_SPRITE_JP_UNUSED_BUTTON,
    NMS_SPRITE_JP_UNUSED_2_BUTTON,
    NMS_SPRITE_BACK_BUTTON,
    NMS_SPRITE_OK_BUTTON,
    // all sprites before this one are treated as children of this one,
    // and their positions will move when the overlay moves
    NMS_SPRITE_OVERLAY,
    NMS_SPRITE_CURSOR,
    NMS_SPRITE_COUNT,
};

#define NMS_SPRITE_BUTTON_START      NMS_SPRITE_BACK_BUTTON
#define NMS_SPRITE_BUTTON_END        NMS_SPRITE_OK_BUTTON
#define NMS_SPRITE_PAGE_BUTTON_START NMS_SPRITE_UPPER_BUTTON
#define NMS_SPRITE_PAGE_BUTTON_END   NMS_SPRITE_OTHERS_BUTTON

enum NamingScreenWindows {
    // there are two keyboards. when transitioning, both
    // are active (one moves in the other moves out).
    // otherwise, only one is active.
    // these must stay beside each other.
    NMS_WINDOW_KEYBOARD_0 = 0,
    NMS_WINDOW_KEYBOARD_1,
    // this window is never used, only created and destroyed
    NMS_WINDOW_DUMMY,
    NMS_WINDOW_ENTERED_TEXT,

    // commenting out that function, and making these never get used, the result is that
    // nothing changes
    NMS_WINDOW_UNK_0,
    NMS_WINDOW_UNK_1,
    NMS_WINDOW_UNK_2,
    NMS_WINDOW_UNK_3,
    NMS_WINDOW_GROUP_TEXT,
    NMS_WINDOW_PROMPT,
    NMS_WINDOW_COUNT,
};

enum NamingScreenDpadMovement {
    NMS_DPAD_MOVEMENT_NONE = 0,
    NMS_DPAD_MOVEMENT_UP,
    NMS_DPAD_MOVEMENT_DOWN,
    NMS_DPAD_MOVEMENT_LEFT,
    NMS_DPAD_MOVEMENT_RIGHT,
    NMS_DPAD_MOVEMENT_COUNT,
};

typedef struct NamingScreenCursor {
    int x;
    int y;
    int prevX;
    int prevY;
    int deltaX;
    BOOL hasCharacterBeenEntered;
    BOOL ignoreInput;
} NamingScreenCursor;

typedef struct NamingScreen {
    enum NamingScreenType type;
    int playerGenderOrMonSpecies;
    int monForm;
    int maxChars;
    int monGender;
    BOOL printedFromBattleGMM;
    Options *options;
    NamingScreenCursor keyboardCursor;
    u16 plttGlowEffectAngle;
    charcode_t keyboardChars[NMS_NUM_ROWS][NMS_NUM_COLS];
    u16 dummy5;
    charcode_t entryBuf[32];
    charcode_t entryBufBak[32];
    u16 textCursorPos;
    charcode_t tmpBuf[3];
    BgConfig *bgConfig;
    BOOL dummy4;
    StringTemplate *strTemplate;
    MessageLoader *namingScreenMsgLoader;
    MessageLoader *genericNamesMsgLoader;
    MessageLoader *battleStringsMsgLoader;
    String *promptString;
    String *unkJapaneseString;
    String *battleMessageString;
    String *groupTextString;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *spriteResourceCollections[4];
    SpriteResource *spriteResources[2][4];
    SpriteResourcesHeader mainSpriteResourceHeader;
    SpriteResourcesHeader subResourceSpriteHeader;
    // I don't know where 14 comes from.
    // only the first 9 elements are used. (NMS_SPRITE_COUNT)
    Sprite *uiSprites[14];
    Sprite *textCursorSprites[12];
    Sprite *entitySprite[2];
    SysTask *spriteFollowTasks[NMS_SPRITE_OVERLAY];
    Window windows[NMS_WINDOW_COUNT];
    int battleMessagePrinter;
    union {
        enum NamingScreenState main;
        enum ChangeCharsState changeChars;
    } state;
    int currentCharsIdx;
    // initially set to 0 (in memset in init)
    // alternates between 0 and 1. (see NamingScreen_AnimateChangeChars)
    enum BgLayer freeCharsBgLayer;
    VecFx32 charsPosition[2];
    int dummy3;
    int dummy0;
    int dummy1;
    int dummy2;
    BOOL spritesToUpdate[NMS_SPRITE_OVERLAY];
    void *charDataAlloc;
    NNSG2dCharacterData *charData;
    void *monIconRawCharData;
    NNSG2dCharacterData *monIconCharData;
    void *monIconRawPlttData;
    NNSG2dPaletteData *plttData;
    u8 pixelBuf[256];
    PaletteAnimator *touchscreenIconBlinker;
    BOOL isTouchInput;
    int delayUpdateCounter;
} NamingScreen;

#endif
