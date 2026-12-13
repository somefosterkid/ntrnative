// From pokebw2 (GPL-3.0, https://github.com/fuddlesworth/pokebw2), src/ov197/mystery_album.c, ported by tools/port_file.py.
// The names are Black's; pokebw2's own guesses are in the comments.
#include "types.h"
#include "app/mystery/mystery_album.h"
#include "app/mystery/mystery_gift_data.h"
#include "app/mystery/mystery_util.h"
#include "constants/arc.h"
#include "constants/sound.h"
#include "gfl/arc.h"
#include "gfl/arc_util.h"
#include "gfl/bg_sys.h"
#include "gfl/bmp.h"
#include "gfl/bmpwin.h"
#include "gfl/clact.h"
#include "gfl/graphics.h"
#include "gfl/heap.h"
#include "gfl/key.h"
#include "gfl/msg.h"
#include "gfl/sound.h"
#include "gfl/std.h"
#include "gfl/str.h"
#include "gfl/tcb.h"
#include "gfl/touchpanel.h"
#include "nitro/gx.h"
#include "nitro/ioreg.h"
#include "nitro/memorymap.h"
#include "nitro/math.h"
#include "pml/item.h"
#include "pml/poke_graphic.h"
#include "pml/poke_party.h"
#include "save/mystery_gift.h"
#include "system/bmp_winframe.h"
#include "system/game_data.h"
#include "system/printsys.h"
#include "system/wordset.h"

// Mystery Gift's cards: the album of saved cards, where they are looked at, moved and thrown away, and the card shown
// on the top screen, with the Pokémon of a Pokémon gift coming out of it. Our names; swan has none for this overlay

#define CARD_SLOTS 12
#define CARDS_PER_PAGE 4
// The cursor's position below the cards, on the button that leaves
#define CURSOR_BACK 4

// A card of the album: a copy of the saved gift, and its date drawn into a bitmap
typedef struct {
    BOOL used;
    MysteryGift gift;
    GFLBitmap *dateBitmap;
    u8 unkD4[8];
} MysteryCard;

// Where a card of a page is drawn: its frame's tile, its date window's tile and its icon
typedef struct {
    u8 x;
    u8 y;
    u8 winX;
    u8 winY;
    s16 iconX;
    s16 iconY;
} MysteryCardPos;

// The colors a palette cycles between
typedef struct {
    u16 colors[16];
    u16 from[16];
    u16 to[16];
} MysteryPalFade;

typedef struct {
    s32 x;
    s32 y;
} MysteryAlbumPos;

// The card's shake when its Pokémon comes out: steps that each turn and move the Pokémon in some frames
typedef struct {
    u16 rotation;
    u16 fromRotation;
    u16 toRotation;
    s8 dir;
    u8 state;
    u16 step;
    u16 stepCount;
    u32 frame;
    u32 frames;
    MysteryAlbumPos from;
    MysteryAlbumPos to;
    MysteryAlbumPos pos;
} MysteryAlbumShake;

struct MysteryCardView {
    MysteryCardViewSetup setup;
    HeapID heapId;
    MysteryCard cards[CARD_SLOTS];
    // Set when the cursor or the page changed, to show the card under the cursor
    BOOL moved;
    MysteryAlbum *albums[CARD_SLOTS];
    // The card whose Pokémon was brought out by a touch
    MysteryAlbum *opened;
    MysteryCardRes *res;
    MysteryTextLine *pageLine;
    MysteryTextWin *textWin;
    MysteryMsgWin *msgWin;
    MysteryYesNo *yesNo;
    MysterySeq *seq;
    int page;
    int cursor;
    // Which half of the 512-pixel BG shows the page
    BOOL bgHalf;
    // Set when a card was moved or thrown away, to save the album when leaving
    BOOL changed;
    u32 scrollFrame;
    s8 scrollDir;
    // The card being moved
    u16 moveSlot;
    BOOL moving;
    // Whether the cursor went to the back button from the left column
    BOOL fromLeft;
    u32 fadeFrame;
    ClActor *cursorActor;
    ClActor *moveCursor;
    ClActor *arrows[2];
    u32 chars;
    u32 cellAnims;
    u32 palette;
    // The date windows of the cards, for both halves of the BG
    BmpWin *windows[CARDS_PER_PAGE * 2];
    ClActor *icons[CARDS_PER_PAGE * 2];
    u32 iconChars[CARDS_PER_PAGE * 2];
    u32 iconCellAnims[CARDS_PER_PAGE * 2];
    u32 iconPalettes[CARDS_PER_PAGE * 2];
    u32 pokeIconPalette;
    u16 palFrame;
    MysteryPalFade fades[2];
};

struct MysteryCardRes {
    MysteryTextWin *textWin;
    u32 palette;
    u32 chars;
    u32 cellAnims;
    u32 pokePalette;
    u32 pokeChars;
    u32 pokeCellAnims;
    ClActor *icon;
    ClActor *poke;
    MysteryPalFade fade;
    BOOL isMain;
    u32 pokePaletteNo;
    u32 bgPriority;
    u32 textBgPriority;
    u16 bg;
    u16 textBg;
    u32 vramType;
    u32 palType;
    MysteryCardResSetup setup;
};

struct MysteryAlbum {
    MysteryCard card;
    u16 state;
    u16 frame;
    BOOL isEgg;
    u16 species;
    u16 form;
    u32 voice;
    MysteryAlbumShake shake;
    HeapID heapId;
    MysteryCardRes *res;
    MysteryGift *gift;
    GameData *gameData;
    TCB *tcb;
    BOOL loaded;
    BOOL paletteOnly;
    void *charBuf;
    NNSG2dCharacterData *chars;
    void *palBuf;
    NNSG2dPaletteData *pal;
    MysteryTextWinCopy *textCopy;
};

void func_ov121_021db018(MysteryCardView *view, HeapID heapId);
static void func_ov121_021db3e8(MysteryCardView *view);
void func_ov121_021db478(MysteryCardView *view, BOOL shown, BOOL left, u32 page, HeapID heapId);
static void func_ov121_021db528(MysteryCardView *view, BOOL shown);
static void func_ov121_021db54c(MysteryCardView *view, BOOL shown, BOOL left, u32 page, u16 index, HeapID heapId);
static void func_ov121_021db938(MysteryCardView *view, BOOL shown, u16 index);
void func_ov121_021dba78(MysteryCardView *view, BOOL left);
BOOL func_ov121_021dba94(MysteryCardView *view);
void func_ov121_021dbc08(MysteryCardView *view, int slot);
void func_ov121_021dbcc8(MysteryCardView *view, u32 slot1, u32 slot2);
int func_ov121_021dbdb8(MysteryCardView *view);
u32 func_ov121_021dbdbc(MysteryCardView *view);
void func_ov121_021dbdf4(MysteryCard *card, const MysteryGift *gift, const MysteryCardViewSetup *setup,
                             HeapID heapId);
static void func_ov121_021dbee4(MysteryCard *card);
static BOOL func_ov121_021dbf04(MysteryCard *card);
GFLBitmap *func_ov121_021dbf08(MysteryCard *card);
ArcTool *func_ov121_021dbf10(MysteryCard *card, HeapID heapId);
static u32 func_ov121_021dbf40(MysteryCard *card);
static u32 func_ov121_021dbf70(MysteryCard *card);
static u32 func_ov121_021dbf9c(MysteryCard *card);
u32 func_ov121_021dbfe4(MysteryCard *card);
u32 func_ov121_021dc004(MysteryCard *card);
static u8 func_ov121_021dc024(MysteryCard *card);
static MysteryGift *func_ov121_021dc02c(MysteryCard *card);
static BOOL func_ov121_021dc030(MysteryCard *card);
u32 func_ov121_021dc03c(MysteryCard *card);
static u32 func_ov121_021dc064(MysteryCard *card);
void func_ov121_021dc08c(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dc4f0(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dc734(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dc9cc(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dcce4(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dcec4(MysterySeq *seq, u32 *state, void *work);
void func_ov121_021dcf54(MysteryPalFade *fade, ArcTool *arc, u32 fileId, u8 to, u8 from, HeapID heapId);
static void func_ov121_021dcfa4(MysteryPalFade *fade, u32 type, u32 palette, u16 angle);
static void func_ov121_021dd240(MysteryCardRes *res);
void func_ov121_021ddc30(int eva, int evb);
void func_ov121_021ddc44(int eva, int evb);
static void func_ov121_021ddc58(const MysteryCardResSetup *setup, MysteryCard *card, HeapID heapId);
static void func_ov121_021ddcf8(const MysteryCardResSetup *setup, MysteryCard *card, HeapID heapId);
static void func_ov121_021ddd64(MysteryAlbum *album, MysteryCardRes *res, HeapID heapId);
static void func_ov121_021ddf84(MysteryAlbum *album);
static void func_ov121_021de024(TCB *tcb, void *work);
static void func_ov121_021de0dc(MysteryCardRes *res);
static void func_ov121_021de128(MysteryAlbumShake *shake, u16 rotation, s32 x, s32 y);
static BOOL func_ov121_021de154(MysteryAlbumShake *shake, u16 *rotation, MysteryAlbumPos *pos);

// The BG palettes of the main and of the sub screen. No code loads from it: its reads have constant indices
// pokebw2's sBgPalTypes
extern const u8 data_ov121_021df820[2];

// The shake's steps
// pokebw2's sShakeFrames
extern const s8 data_ov121_021df82d[11];
// pokebw2's sShakeDirs
extern const s8 data_ov121_021df822[11];

// The BG palettes of a card's frame by the gift's kind (Black has 4 kinds, Black 2 5), 5 palettes later for a gift
// not picked up yet
// pokebw2's sCardPalettes
extern const u32 data_ov121_021df838[4];
// The palettes of the card on the top screen by the gift's kind, 3 palettes later for a gift picked up
// pokebw2's sCardBgPalettes
extern const u32 data_ov121_021df848[4];

// pokebw2's sShakeRotations
extern const u16 data_ov121_021df858[11];

// pokebw2's sCardPositions
extern const MysteryCardPos data_ov121_021df86e[CARDS_PER_PAGE];

// The texts of the album: its title, and the back button
// pokebw2's sAlbumEmptyTexts
extern const MysteryTextWinEntry data_ov121_021df890[2];

// The same with the hint of the buttons, when the album has cards
// pokebw2's sAlbumTexts
extern const MysteryTextWinEntry data_ov121_021df8fc[3];

// pokebw2's sShakePositions
extern const MysteryAlbumPos data_ov121_021df944[11];

// pokebw2's MysteryCardView_Delete

MysteryCardView *func_ov121_021dac18(const MysteryCardViewSetup *setup, HeapID heapId);

void func_ov121_021dae1c(MysteryCardView *view);

// The slot of the card under the cursor
static inline int MysteryCardView_GetSlot(const MysteryCardView *view) {
    return view->cursor + view->page * 4;
}

// pokebw2's MysteryCardView_Main
void func_ov121_021daef0(MysteryCardView *view);

// pokebw2's MysteryCardView_Draw
void func_ov121_021dafcc(MysteryCardView *view);

// pokebw2's MysteryCardView_IsEnd
BOOL func_ov121_021db008(MysteryCardView *view);

// Loads the album's BGs, its windows and its cursor and arrows
// pokebw2's MysteryCardView_LoadGraphics
void func_ov121_021db018(MysteryCardView *view, HeapID heapId);

// pokebw2's MysteryCardView_FreeGraphics
void func_ov121_021db3e8(MysteryCardView *view);

// Draws the cards of a page and its number, on the half of the BG that shows or on the other when the page scrolls
// in from the left or the right
// pokebw2's MysteryCardView_DrawPage
void func_ov121_021db478(MysteryCardView *view, BOOL shown, BOOL left, u32 page, HeapID heapId);

// pokebw2's MysteryCardView_ClearPage
void func_ov121_021db528(MysteryCardView *view, BOOL shown);

// Loads a card's icon (its palette, unless it's a Pokémon's, its cells and its characters) for a window's slot. The
// window is pokebw2's u32, which is the SDK's unsigned long: this tree's u32 (unsigned int) gives other code
static inline void MysteryCardView_LoadIcon(MysteryCardView *view, MysteryCard *card, unsigned long win,
                                            HeapID heapId) {
    ArcTool *arc = func_ov121_021dbf10(card, heapId);

    if (func_ov121_021dc024(card) != 1) {
        view->iconPalettes[win] =
            func_0204ac18(arc, func_ov121_021dbf40(card), 0, (win + 4) * 32, 0, 1, heapId);
    }
    view->iconCellAnims[win] =
        func_0204af28(arc, func_ov121_021dbfe4(card), func_ov121_021dc004(card), heapId);
    view->iconChars[win] = func_0204a6c8(arc, func_ov121_021dbf9c(card), FALSE, 0, heapId);
    GFL_ArcToolFree(arc);
}

// pokebw2's MysteryCardView_DrawCard
void func_ov121_021db54c(MysteryCardView *view, BOOL shown, BOOL left, u32 page, u16 index, HeapID heapId);

// pokebw2's MysteryCardView_ClearCard
void func_ov121_021db938(MysteryCardView *view, BOOL shown, u16 index);

// pokebw2's MysteryCardView_StartScroll
void func_ov121_021dba78(MysteryCardView *view, BOOL left);

// Scrolls the page out and the next in, and returns TRUE when they are done
// pokebw2's MysteryCardView_Scroll
BOOL func_ov121_021dba94(MysteryCardView *view);

// Throws away the card in the slot, and moves the cards after it up
// pokebw2's MysteryCardView_ThrowAway
void func_ov121_021dbc08(MysteryCardView *view, int slot);

// Swaps the cards of two slots
// pokebw2's MysteryCardView_Swap
void func_ov121_021dbcc8(MysteryCardView *view, u32 slot1, u32 slot2);

// The number of pages
// pokebw2's MysteryCardView_GetPageCount
int func_ov121_021dbdb8(MysteryCardView *view);

// The number of cards
// pokebw2's MysteryCardView_GetCardCount
u32 func_ov121_021dbdbc(MysteryCardView *view);

void func_ov121_021dbdf4(MysteryCard *card, const MysteryGift *gift, const MysteryCardViewSetup *setup,
                             HeapID heapId);

// pokebw2's MysteryCard_Exit
void func_ov121_021dbee4(MysteryCard *card);

// pokebw2's MysteryCard_IsUsed
BOOL func_ov121_021dbf04(MysteryCard *card);

// pokebw2's MysteryCard_GetDateBitmap
GFLBitmap *func_ov121_021dbf08(MysteryCard *card);

// The archive of the gift's icon
// pokebw2's MysteryCard_OpenIconArc
ArcTool *func_ov121_021dbf10(MysteryCard *card, HeapID heapId);

// The palette file of the gift's icon
// pokebw2's MysteryCard_GetIconPaletteFile
u32 func_ov121_021dbf40(MysteryCard *card);

// The palette of a Pokémon gift's icon
// pokebw2's MysteryCard_GetPokeIconPalette
u32 func_ov121_021dbf70(MysteryCard *card);

// The character file of the gift's icon
// pokebw2's MysteryCard_GetIconCharFile
u32 func_ov121_021dbf9c(MysteryCard *card);

// The cell file of the gift's icon
// pokebw2's MysteryCard_GetIconCellFile
u32 func_ov121_021dbfe4(MysteryCard *card);

// The animation file of the gift's icon
// pokebw2's MysteryCard_GetIconAnimFile
u32 func_ov121_021dc004(MysteryCard *card);

// pokebw2's MysteryCard_GetKind
u8 func_ov121_021dc024(MysteryCard *card);

// pokebw2's MysteryCard_GetGift
MysteryGift *func_ov121_021dc02c(MysteryCard *card);

// pokebw2's MysteryCard_IsDelivered
BOOL func_ov121_021dc030(MysteryCard *card);

// pokebw2's MysteryCard_GetFramePalette
u32 func_ov121_021dc03c(MysteryCard *card);

// pokebw2's MysteryCard_GetBgPalette
u32 func_ov121_021dc064(MysteryCard *card);

// Moves the cursor and turns the pages
// pokebw2's MysteryCardView_SeqMain
void func_ov121_021dc08c(MysterySeq *seq, u32 *state, void *work);

void func_ov121_021dc4f0(MysterySeq *seq, u32 *state, void *work);


// Throws the card under the cursor away
// pokebw2's MysteryCardView_SeqThrowAway
void func_ov121_021dc734(MysterySeq *seq, u32 *state, void *work);

// Puts the card being moved where the cursor is, swapping it with the card there
// pokebw2's MysteryCardView_SeqMove
void func_ov121_021dc9cc(MysterySeq *seq, u32 *state, void *work);

void func_ov121_021dcce4(MysterySeq *seq, u32 *state, void *work);


void func_ov121_021dcec4(MysterySeq *seq, u32 *state, void *work);


// pokebw2's MysteryPalFade_Init
void func_ov121_021dcf54(MysteryPalFade *fade, ArcTool *arc, u32 fileId, u8 to, u8 from, HeapID heapId);

// pokebw2's MysteryPalFade_Update
void func_ov121_021dcfa4(MysteryPalFade *fade, u32 type, u32 palette, u16 angle);

// pokebw2's MysteryCardRes_Create
MysteryCardRes *func_ov121_021dcfc8(const MysteryCardResSetup *setup, HeapID heapId);

// pokebw2's MysteryCardRes_Delete
void func_ov121_021dd1fc(MysteryCardRes *res);

// pokebw2's MysteryCardRes_Update
void func_ov121_021dd240(MysteryCardRes *res);

// pokebw2's MysteryAlbum_CreateReceived
MysteryAlbum *func_ov121_021dd24c(MysteryGift *gift, MysteryCardRes *res, GameData *gameData, HeapID heapId);

// pokebw2's MysteryAlbum_Delete
void func_ov121_021dd980(MysteryAlbum *album);

// pokebw2's MysteryAlbum_Main
void func_ov121_021dd9cc(MysteryAlbum *album);

#include <nitro/code32.h>

// pokebw2's Mystery_SetBlendAlphaMain
void func_ov121_021ddc30(int eva, int evb);

// pokebw2's Mystery_SetBlendAlphaSub
void func_ov121_021ddc44(int eva, int evb) {
    *(vu16 *)REG_DB_BLDALPHA_ADDR = eva | (evb << 8);
}

#include <nitro/code32.h>  /* the BW piece default (-nothumb), a `thumb reset` */

// Loads the card's BG with its palette
// pokebw2's MysteryCardRes_LoadBg
void func_ov121_021ddc58(const MysteryCardResSetup *setup, MysteryCard *card, HeapID heapId);

// Loads only the palette of the card's BG
// pokebw2's MysteryCardRes_LoadBgPalette
void func_ov121_021ddcf8(const MysteryCardResSetup *setup, MysteryCard *card, HeapID heapId);

// Loads the gift's icon, and a Pokémon gift's Pokémon, hidden in the card
// pokebw2's MysteryAlbum_LoadIcon
void func_ov121_021ddd64(MysteryAlbum *album, MysteryCardRes *res, HeapID heapId);

// pokebw2's MysteryAlbum_StartOpen
void func_ov121_021ddf5c(MysteryAlbum *album);

// Puts a Pokémon gift's Pokémon back into the card at once
// pokebw2's MysteryAlbum_Close
void func_ov121_021ddf84(MysteryAlbum *album);

// pokebw2's MysteryAlbum_IsOpened
BOOL func_ov121_021de014(MysteryAlbum *album);

// pokebw2's MysteryAlbum_VBlank
void func_ov121_021de024(TCB *tcb, void *work);

// pokebw2's MysteryAlbum_SetVisible
void func_ov121_021de0ac(MysteryAlbum *album, BOOL paletteOnly);

// Hides the card on the top screen
// pokebw2's MysteryCardRes_Clear
void func_ov121_021de0dc(MysteryCardRes *res);

// pokebw2's MysteryAlbumShake_Init
void func_ov121_021de128(MysteryAlbumShake *shake, u16 rotation, s32 x, s32 y);

// Advances the shake, and returns TRUE once it is done
// pokebw2's MysteryAlbumShake_Update
BOOL func_ov121_021de154(MysteryAlbumShake *shake, u16 *rotation, MysteryAlbumPos *pos);
