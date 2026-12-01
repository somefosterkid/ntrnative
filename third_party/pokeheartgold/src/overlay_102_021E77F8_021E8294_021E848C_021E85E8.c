#include "global.h"
#include "overlay_102_easy_chat_app.h"

typedef BOOL (*EasyChatCursorFunc)(EasyChatApp *app);

BOOL ov102_021E85E8(EasyChatApp *app);

BOOL ov102_021E85E8(EasyChatApp *app) {
    extern const EasyChatCursorFunc _021EC5D8[];

    return _021EC5D8[app->mode](app);
}
