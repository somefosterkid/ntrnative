#include "global.h"

#include "overlay_82.h"
#include "yes_no_prompt.h"

YesNoResponse ov82_0223FE18(YesNoPrompt *yesNoPrompt) {
    return YesNoPrompt_HandleInput(yesNoPrompt);
}
