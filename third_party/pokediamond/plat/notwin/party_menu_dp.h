#ifndef DP_NOTWIN_PARTY_MENU_DP_H
#define DP_NOTWIN_PARTY_MENU_DP_H

/* m10: the Diamond/Pearl layout of Platinum's PartyMenuApplication (applications/party_menu/defs.h).
 * D/P has one context-menu string fewer (menuStrings, -4 bytes from there on) and no form-change
 * members at the end (size 0xB38 on the DS). Field names are Platinum's. */
#include "applications/party_menu/defs.h"

#define PARTY_MENU_DP_NUM_STRS (NUM_PARTY_MENU_STRS - 1)

/* D/P party menu states (Platinum enum PartyMenuState without 12, 13 and the form-change states) */
enum PartyMenuStateDP {
    PARTY_MENU_STATE_START_DP = 0,
    PARTY_MENU_STATE_DEFAULT_DP,
    PARTY_MENU_STATE_HANDLE_PARTY_MENU_ACTION_DP,
    PARTY_MENU_STATE_WAIT_AB_PRESS_DP,
    PARTY_MENU_STATE_USE_ITEM_DP,
    PARTY_MENU_STATE_EXEC_CALLBACK_DP,
    PARTY_MENU_STATE_WAIT_MOVE_LIST_SELECTION_DP,
    PARTY_MENU_STATE_USE_SACRED_ASH_DP,
    PARTY_MENU_STATE_GIVE_ITEM_DP,
    PARTY_MENU_STATE_SHOW_ITEM_SWAP_CONFIRMATION_DP,
    PARTY_MENU_STATE_HELD_ITEM_SWAP_DP,
    PARTY_MENU_STATE_CONFIRM_ITEM_UPDATE_DP,
    PARTY_MENU_STATE_14_DP,
    PARTY_MENU_STATE_HANDLE_CONTEXT_MENU_INPUT_DP,
    PARTY_MENU_STATE_16_DP,
    PARTY_MENU_STATE_PRINTING_DP,
    PARTY_MENU_STATE_WAIT_AB_PRESS_2_DP,
    PARTY_MENU_STATE_TEACH_MOVE_DP,
    PARTY_MENU_STATE_TEACH_MOVE_HANDLE_INPUT_DP,
    PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP,
    PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP,
    PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP,
    PARTY_MENU_STATE_DRAW_YES_NO_CHOICE_DP,
    PARTY_MENU_STATE_27_DP,
    PARTY_MENU_STATE_SELECT_SWITCH_SLOT_DP,
    PARTY_MENU_STATE_DO_SWITCH_DP,
    PARTY_MENU_STATE_HP_TRANSFER_FIELD_MOVE_DP,
    PARTY_MENU_STATE_FADE_OUT_DP,
    PARTY_MENU_STATE_WAIT_FADE_OUT_DP,
};

typedef struct PartyMenuApplicationDP PartyMenuApplicationDP;
typedef enum PartyMenuState (*PartyMenuCallbackDP)(PartyMenuApplicationDP *);

struct PartyMenuApplicationDP {
    BgConfig *bgConfig;
    Window windows[NUM_PARTY_MENU_WINS];
    Window menuWindows[1];
    u16 leadMemberPanel[PARTY_MENU_MEMBER_PANEL_SIZE_TILES];
    u16 backMemberPanel[PARTY_MENU_MEMBER_PANEL_SIZE_TILES];
    u16 noneMemberPanel[PARTY_MENU_MEMBER_PANEL_SIZE_TILES];
    u16 colors[NUM_MENU_COLORS];
    PartyMenu *partyMenu;
    SpriteSystem *spriteSystem;
    SpriteManager *spriteMan;
    Sprite *sprites[NUM_PARTY_MENU_SPRITES];
    ManagedSprite *sprites_unused[NUM_PARTY_MENU_SPRITES];
    FontSpecialCharsContext *specialChars;
    MessageLoader *messageLoader;
    StringTemplate *template;
    String *tmpString;
    String *tmpFormat;
    String *menuStrings[PARTY_MENU_DP_NUM_STRS];
    StringList *contextMenuChoices;
    Menu *contextMenu;
    PartyMenuMember partyMembers[MAX_PARTY_SIZE];
    const GridMenuCursorPosition *cursorPosTable;
    PartyOrderSwitchData orderSwitch;
    PartyMenuCallbackDP callback;
    struct {
        PartyMenuCallbackDP onYes;
        PartyMenuCallbackDP onNo;
    } yesnoCallbacks;
    u8 unk_B0C;
    u8 unk_B0D;
    union {
        u8 stateAfterMessage;
        u8 sacredAshState;
    };
    u8 selectTargetSlot : 6;
    u8 inTargetSlotMode : 1;
    u8 hideCancel : 1;
    u8 textPrinterID;
    u8 currPartySlot;
    u8 prevPartySlot;
    u8 callbackState;
    union {
        u16 monStats[STAT_MAX];
        u16 monHpTransfer[HP_TRANSFER_INDEX_MAX];
    };
    HeightWeightData *heightWeight;
};

#endif /* DP_NOTWIN_PARTY_MENU_DP_H */
