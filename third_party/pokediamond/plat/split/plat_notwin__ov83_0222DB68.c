/* LoadScrollArrowsSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/main_menu_util.h"
#include "sprite.h"

#include "../notwin/ov83_0222DB68.h"

void LoadScrollArrowsSprites(UnkStruct_ov83_0222DB68 *arg0) {
    MainMenuUtil_InitCharPlttTransferBuffers();
    MainMenuUtil_InitSpriteLoader();
    MainMenuUtil_LoadSprite(0x74, 0x27, 0x24, 0x26, 0x25, 0);
    arg0->unk_150 = MainMenuUtil_InitSprite(0, arg0->unk_150, 0x80, 8, 0);
    Sprite_SetDrawFlag(arg0->unk_150, 0);
    arg0->unk_154 = MainMenuUtil_InitSprite(0, arg0->unk_154, 0x80, 0xB8, 1);
    Sprite_SetDrawFlag(arg0->unk_154, 0);
}
