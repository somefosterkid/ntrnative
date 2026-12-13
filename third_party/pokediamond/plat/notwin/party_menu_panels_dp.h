#ifndef DP_NOTWIN_PARTY_MENU_PANELS_DP_H
#define DP_NOTWIN_PARTY_MENU_PANELS_DP_H

#include "../notwin/party_menu_dp.h"

/* per-slot screen positions of the member panel drawers (Platinum: local to applications/party_menu/main.c) */
typedef struct MemberPanelTemplate {
    u16 panelX;
    u16 panelY;
    u16 speciesIconX;
    u16 speciesIconY;
    u16 ballSpriteX;
    u16 ballSpriteY;
} MemberPanelTemplate;

#endif /* DP_NOTWIN_PARTY_MENU_PANELS_DP_H */
