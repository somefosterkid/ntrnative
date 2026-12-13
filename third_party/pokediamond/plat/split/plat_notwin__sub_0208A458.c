/* sub_0208A458: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "colored_arrow.h"
#include "easy_chat_args.h"
#include "field/field_system.h"
#include "field_task.h"
#include "inlines.h"
#include "mail.h"
#include "message.h"
#include "overlay005/fieldmap.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"

#include "../notwin/sub_0208A458.h"

void *TaskManager_GetEnvironment(FieldTask *task);
void MailMsg_Copy(EasyChatSentence *dst, const EasyChatSentence *src);
EasyChatSentence *SaveStruct23_GetMessage(SaveData *saveData, int idx);
void sub_020853D0(EasyChatArgs *args);
void sub_02037E80(FieldSystem *fieldSystem, EasyChatArgs *args);
void FieldSystem_LoadFieldOverlay(FieldSystem *fieldSys);
BOOL sub_020464A4(FieldSystem *fieldSys);
void SaveStruct23_SetMessage(SaveData *saveData, int idx, EasyChatSentence *sentence);
u16 MailMsg_GetFieldI(const EasyChatSentence *sentence, int slot);
void sub_0208A3C8(UnkStruct_sub_0208A338 *param0);
void sub_0208A400(UnkStruct_sub_0208A338 *param0);
void sub_0208A6D4(UnkStruct_sub_0208A338 *param0, int param1, BOOL param2);
BOOL sub_0208A750(UnkStruct_sub_0208A338 *param0);
void sub_0208A760(UnkStruct_sub_0208A338 *param0);
void sub_0208A77C(UnkStruct_sub_0208A338 *param0);
void sub_0208A820(UnkStruct_sub_0208A338 *param0);
void sub_0208A82C(UnkStruct_sub_0208A338 *param0);
void sub_0208A8D0(UnkStruct_sub_0208A338 *param0);
int sub_0208A8DC(UnkStruct_sub_0208A338 *param0);

BOOL sub_0208A458(FieldTask *param0)
{
    UnkStruct_sub_0208A338 *v0 = TaskManager_GetEnvironment(param0);

    switch (v0->unk_54) {
    case 0:
        sub_0208A6D4(v0, 0, 0);
        v0->unk_54 = 1;
        break;
    case 1:
        if (sub_0208A750(v0)) {
            sub_0208A760(v0);
            sub_0208A77C(v0);
            v0->unk_54 = 2;
        }
        break;
    case 2:
        v0->unk_64 = sub_0208A8DC(v0);

        if (v0->unk_64 != -1) {
            sub_0208A820(v0);

            switch (v0->unk_64) {
            case 0:
                MailMsg_Copy(&(v0->unk_48), SaveStruct23_GetMessage(v0->fieldSystem->saveData, 0));
                v0->unk_54 = 3;
                break;
            case 1:
                MailMsg_Copy(&(v0->unk_48), SaveStruct23_GetMessage(v0->fieldSystem->saveData, 1));
                v0->unk_54 = 3;
                break;
            case 2:
                MailMsg_Copy(&(v0->unk_48), SaveStruct23_GetMessage(v0->fieldSystem->saveData, 2));
                v0->unk_54 = 3;
                break;
            case 3:
                MailMsg_Copy(&(v0->unk_48), SaveStruct23_GetMessage(v0->fieldSystem->saveData, 3));
                v0->unk_54 = 3;
                break;
            case 4:
                v0->unk_54 = 11;
                break;
            }
        }
        break;
    case 3:
        sub_0208A6D4(v0, 1 + v0->unk_64, 0);
        v0->unk_54 = 4;
        break;
    case 4:
        if (sub_0208A750(v0)) {
            FieldMap_FadeScreen(0);
            v0->unk_54 = 5;
        }
        break;
    case 5:
        if (IsScreenFadeDone()) {
            EasyChatArgs_SetSentence(v0->unk_50, &(v0->unk_48));
            sub_020853D0(v0->unk_50);
            sub_0208A400(v0);
            sub_02037E80(v0->fieldSystem, v0->unk_50);
            v0->unk_54 = 6;
        }
        break;
    case 6:
        if (FieldSystem_IsRunningApplication(v0->fieldSystem) == 0) {
            FieldSystem_LoadFieldOverlay(v0->fieldSystem);
            v0->unk_54 = 7;
        }
        break;
    case 7:
        if (sub_020464A4(v0->fieldSystem)) {
            FieldMap_FadeScreen(1);
            v0->unk_54 = 8;
        }
        break;
    case 8:
        if (IsScreenFadeDone()) {
            if (EasyChatArgs_IsUnmodified(v0->unk_50)) {
                v0->unk_54 = 11;
            } else {
                EasyChatArgs_CopySentenceTo(v0->unk_50, &(v0->unk_48));
                SaveStruct23_SetMessage(v0->fieldSystem->saveData, v0->unk_64, &(v0->unk_48));
                sub_0208A6D4(v0, 6, 0);
                v0->unk_54 = 9;
            }
        }
        break;
    case 9:
        if (sub_0208A750(v0)) {
            sub_0208A82C(v0);
            v0->unk_54 = 10;
        }
        break;
    case 10:
        v0->unk_64 = sub_0208A8DC(v0);

        if (v0->unk_64 != -1) {
            switch (v0->unk_64) {
            case 0:
                sub_0208A8D0(v0);
                sub_0208A760(v0);
                sub_0208A77C(v0);
                v0->unk_54 = 2;
                break;
            case 1:
            default: {
                u16 v1 = MailMsg_GetFieldI(&v0->unk_48, 0);
                sub_0208A8D0(v0);

                if (v1 != 0xFFFF) {
                    StringTemplate_SetEasyChatWord(v0->unk_0C, 0, v1);
                    sub_0208A6D4(v0, 8, 1);
                } else {
                    sub_0208A6D4(v0, 7, 0);
                }

                v0->unk_54 = 12;
            }
            }
        }
        break;
    case 11:
        sub_0208A6D4(v0, 5, 0);
        v0->unk_54 = 12;
        break;
    case 12:
        if (sub_0208A750(v0)) {
            if (gSystem.pressedKeys & 0xF3) {
                sub_0208A760(v0);
                v0->unk_54 = 13;
            }
        }
        break;
    case 13:
        sub_0208A3C8(v0);
        return 1;
    }

    return 0;
}
