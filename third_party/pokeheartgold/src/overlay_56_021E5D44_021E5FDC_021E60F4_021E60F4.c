#include "global.h"

#include "menu_input_state.h"
#include "yes_no_prompt.h"
#include "overlay_56_mail_viewer_app.h"

s32 ov56_021E60F4(MailViewerApp *param_1);

s32 ov56_021E60F4(MailViewerApp *param_1) {
    YesNoResponse YVar1;
    MenuInputState MVar2;
    s32 sVar3;

    YVar1 = YesNoPrompt_HandleInput(param_1->yesNoPrompt);
    switch (YVar1) {
    case YESNORESPONSE_YES:
        sVar3 = 1;
        break;
    case YESNORESPONSE_NO:
        sVar3 = 0;
        break;
    default:
        return -1;
    }
    MVar2 = YesNoPrompt_IsInTouchMode(param_1->yesNoPrompt);
    if (MVar2 != param_1->unkA) {
        if (param_1->unkA == MENU_INPUT_STATE_BUTTONS) {
            param_1->unk34(param_1);
        } else {
            param_1->unk38(param_1);
        }
        param_1->unkA = (s8)MVar2;
    }
    YesNoPrompt_Reset(param_1->yesNoPrompt);
    return sVar3;
}
