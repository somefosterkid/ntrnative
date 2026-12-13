/* sub_0208A338: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (plat twin sub_0209ACF4 + D/P constants), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "colored_arrow.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "easy_chat_args.h"
#include "field/field_system_decl.h"
#include "field_task.h"
#include "heap.h"
#include "inlines.h"
#include "mail.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/unk_0208A338.h"

FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);

BOOL sub_0208A458(FieldTask *param0);

void sub_0208A338(FieldTask *param0) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(param0);
    UnkStruct_sub_0208A338 *v1 = Heap_Alloc(HEAP_ID_32, sizeof(UnkStruct_sub_0208A338));

    v1->fieldSystem = fieldSystem;
    v1->unk_04 = String_Init(400, HEAP_ID_32);
    v1->unk_08 = String_Init(400, HEAP_ID_32);
    v1->unk_0C = StringTemplate_Default(HEAP_ID_32);
    v1->unk_10 = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x171, HEAP_ID_32);
    v1->unk_14 = ColoredArrow_New(HEAP_ID_32);
    v1->unk_50 = EasyChatArgs_New(2, 0, v1->fieldSystem->saveData, HEAP_ID_32);

    sub_02097520(v1->unk_50);
    Window_Init(&(v1->unk_18));
    Window_Init(&(v1->unk_28));
    Window_Init(&(v1->unk_38));

    v1->unk_54 = 0;

    FieldTask_InitCall(param0, sub_0208A458, v1);
}
