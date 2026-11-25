#include "common.h"
#include "_Unknown/cOVTemplate_PauseMenu.h"

INCLUDE_ASM("fe/ovstatepause", onInputBegin__21cOVTemplate_PauseMenuP8cUIInput);
#ifdef SKIP_ASM
bool cOVTemplate_PauseMenu::onInputBegin(cUIInput* pInput)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepause", setPDAIconColor__21cOVTemplate_PauseMenuib);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_COMPETE);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_BIGCHAL);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__23cOVState_PAUSE_FREERIDE);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__20cOVState_PAUSE_SPOKE);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__24cOVState_PAUSE_QUICKPLAY);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__21cOVState_PAUSE_ONLINE);

