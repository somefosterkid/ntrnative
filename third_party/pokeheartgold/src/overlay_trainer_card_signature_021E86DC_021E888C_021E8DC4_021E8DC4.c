#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "filesystem.h"
#include "game_stats.h"
#include "options.h"
#include "pm_string.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sprite.h"
#include "touch_hitbox_controller.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "yes_no_prompt.h"
#include "msgdata.h"
#include "struct_defs/resdat_narc_structs.h"
#include "gf_gfx_planes.h"
#include "overlay_41_sprite_resource_collection.h"
#include "signature_app.h"

typedef struct MessageBankEntry MessageBankEntry;

typedef struct MessageBank MessageBank;

typedef struct StringTemplateArgHeader StringTemplateArgHeader;

typedef struct StringTemplateArg StringTemplateArg;

typedef struct YesNoButtonAnimData YesNoButtonAnimData;

typedef struct YesNoButtonSprite YesNoButtonSprite;

typedef struct EncodingSeed EncodingSeed;

struct MessageBankEntry {
    u32 offset;
    u32 length;
};

struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
};

struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
};

struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
};

struct YesNoButtonAnimData {
    const fx32 *frameThresholds;
    u32 frameCount;
    fx32 frameProgress;
};

struct YesNoButtonSprite {
    BgConfig *bgConfig;
    enum GFBgLayer bgLayer;
    void *nscrBuffers[4];
    NNSG2dScreenData *screenData[4];
    YesNoButtonAnimData animData;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 animFrame;
};

struct EncodingSeed {
    u16 byteSum;
    u16 modifier;
};


s32 ov52_021E8CDC(Sprite **, s32);

s32 ov52_021E8D3C(SignatureApp *);

int ov52_021E8DC4(SignatureApp *signatureApp, int state);

int ov52_021E8DC4(SignatureApp *signatureApp, int state) {
    enum YesNoResponse v0;

    v0 = YesNoPrompt_HandleInput((YesNoPrompt *)signatureApp->yesNoMenu);
    switch (v0) {
    case YESNORESPONSE_YES:
        GameStats_AddScore(signatureApp->records, 4);
        GameStats_Inc(signatureApp->records, 0x73);
        ClearFrameAndWindow2(&signatureApp->messageWindow, 1);
        YesNoPrompt_Reset(signatureApp->yesNoMenu);
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, 0U, 0x10, 1, HEAP_ID_39);
        return 2;
    case YESNORESPONSE_NO:
        signatureApp->subState = 4;
        ov52_021E8CDC(signatureApp->sprite, 0);
        ClearFrameAndWindow2(&signatureApp->messageWindow, 1);
        YesNoPrompt_Reset(signatureApp->yesNoMenu);
    default:
        signatureApp->touchDataBuffer.bufferSize = 0;
        ov52_021E8D3C(signatureApp);
        return state;
    }
}

void ov52_021E9488(SignatureApp *signatureApp, s32 param_2);

int ov52_021E8E64(SignatureApp *signatureApp, int state);

int ov52_021E8E64(SignatureApp *signatureApp, int state) {
    YesNoResponse YVar1;

    YVar1 = YesNoPrompt_HandleInput(signatureApp->yesNoMenu);
    switch (YVar1) {
    case YESNORESPONSE_YES:
        signatureApp->subState = 1;
        ClearFrameAndWindow2(&signatureApp->messageWindow, 1);
        YesNoPrompt_Reset(signatureApp->yesNoMenu);
        ov52_021E9488(signatureApp, 0);
        FillWindowPixelBuffer(&signatureApp->signatureWindow, 2);
        CopyWindowToVram(&signatureApp->signatureWindow);
        break;
    case YESNORESPONSE_NO:
        signatureApp->subState = 1;
        ClearFrameAndWindow2(&signatureApp->messageWindow, 1);
        YesNoPrompt_Reset(signatureApp->yesNoMenu);
        ov52_021E9488(signatureApp, 0);
        break;
    }
    return state;
}
