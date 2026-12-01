#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "pokemon_types_def.h"
#include "touch_hitbox_controller.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_app.h"

struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct TouchHitboxController;
typedef struct EasyChatWordList EasyChatWordList;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);
u32 ov102_021E87A8(const UnkStruct_ov20_021D18BC *param0);

u32 ov102_021E9044(const EasyChatApp *easyChatApp);

u32 ov102_021E9044(const EasyChatApp *easyChatApp) {
    return ov102_021E87A8(&(easyChatApp->unk_54));
}
