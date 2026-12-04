#include "global.h"

#include "constants/heap.h"

#include "easy_chat.h"
#include "pm_string.h"
#include "save.h"
#include "overlay_45_unk_struct_ov66_02231_e94.h"
#include "overlay_45_unk_struct_ov66_0223177_c_t.h"
#include "overlay_45_wifi_plaza_system.h"

typedef struct UnkStruct_ov66_0223177C_t UnkStruct_ov66_0223177C;


typedef struct UnkStruct_ov66_02231FB0_t UnkStruct_ov66_02231FB0;

typedef u16 charcode_t;

struct UnkStruct_ov66_02231FB0_t {
    u8 unk_00;
    u32 unk_04[3];
    String *unk_10[4];
    u16 unk_20[4];
    u16 unk_28;
    s16 unk_2A;
    struct UnkStruct_ov66_02231FB0_t *unk_2C;
    struct UnkStruct_ov66_02231FB0_t *unk_30;
};

void ov45_0222AB38(WiFiPlazaSystem *param0, UnkStruct_ov66_02232068 *param1);

void ov45_0222AB38(WiFiPlazaSystem *param0, UnkStruct_ov66_02232068 *param1) {
    MI_CpuCopy8(&param0->unk_3CB, param1, 0x14U);
}
