#include "global.h"

#include "dress_up_photo.h"
#include "unk_0202B614.h"
#include "constants/heap.h"
#include "pokedex.h"
#include "pokemon_types_def.h"
#include "save.h"
#include "sprite.h"
#include "sys_task.h"
#include "mail_misc.h"
#include "overlay_87_scratch_off_card_app.h"


struct CoordinatesS16;
struct UnlockedEasyChatWords;
void sub_0202B730(const struct PhotoPokemon *photoMon, Pokemon *mon);
typedef struct UnlockedEasyChatWords UnlockedEasyChatWords;
u32 sub_0202BEFC(const PhotoAccessory *accessory);
u32 sub_0202BF00(const EasyChatArgs *args);
u8 sub_0202BF04(const PhotoAccessory *accessory);

s8 sub_0202BEDC(const PhotoPokemon *photoMon) {
    return photoMon->priority;
}

u8 sub_0202BEE4(const PhotoPokemon *photoMon) {
    return photoMon->xPos;
}

u8 sub_0202BEEC(const PhotoPokemon *photoMon) {
    return photoMon->yPos;
}

void sub_0202BEF4(const struct PhotoPokemon *photoMon, Pokemon *mon) {
    sub_0202B730(photoMon, mon);
}

u32 sub_0202BEFC(const PhotoAccessory *accessory) {
    return accessory->unk_00;
}

u32 sub_0202BF00(const EasyChatArgs *args) {
    return args->unk1;
}

u8 sub_0202BF04(const PhotoAccessory *accessory) {
    return accessory->yPos;
}

s8 sub_0202BF08(void *arg0) {
    return *(s8 *)((u8 *)arg0 + 3);
}
