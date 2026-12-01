#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "pokemon_types_def.h"
#include "sprite.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_unk_struct_ov20_021d3980.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_87_scratch_off_card_app.h"

struct CoordinatesS16;
struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct TouchHitboxController;
struct UnkStruct_ov20_021D3980_t;
typedef struct EasyChatWordList EasyChatWordList;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

void ov102_021EB50C(UnkStruct_ov20_021D3980 *param0);
void ov102_021EB518(UnkStruct_ov20_021D3980 *param0);
void ov102_021EB524(UnkStruct_ov20_021D3980 *param0, BOOL draw);

void ov102_021EB50C(UnkStruct_ov20_021D3980 *param0) {
    Sprite_SetAnimCtrlSeq(param0->unk_0C, 3);
}

void ov102_021EB518(UnkStruct_ov20_021D3980 *param0) {
    Sprite_SetAnimCtrlSeq(param0->unk_0C, 2);
}

void ov102_021EB524(UnkStruct_ov20_021D3980 *param0, BOOL draw) {
    Sprite_SetDrawFlag(param0->unk_0C, draw);
}
