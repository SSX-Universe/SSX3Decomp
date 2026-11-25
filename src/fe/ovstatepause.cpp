#include "common.h"
#include "fe/ovstatepause.h"

INCLUDE_ASM("fe/ovstatepause", onInputBegin__21cOVTemplate_PauseMenuP8cUIInput);
#ifdef SKIP_ASM
bool cOVTemplate_PauseMenu::onInputBegin(cUIInput* pInput)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatepause", setPDAIconColor__21cOVTemplate_PauseMenuib);

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_COMPETE);
#ifdef SKIP_ASM
void cOVState_PAUSE_COMPETE::onCreateScreen()
{
    static const int options[] = { 1, 2, 12, 4, 3, 6 };

    mPauseMenuNumOptions = 6;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = options[i];
    }
    mPauseMenuType = 1;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__22cOVState_PAUSE_BIGCHAL);
#ifdef SKIP_ASM
void cOVState_PAUSE_BIGCHAL::onCreateScreen()
{
    static const int options[] = { 1, 7, 12, 4, 3, 8 };

    mPauseMenuNumOptions = 6;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = options[i];
    }
    mPauseMenuType = 2;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__23cOVState_PAUSE_FREERIDE);
#ifdef SKIP_ASM
void cOVState_PAUSE_FREERIDE::onCreateScreen()
{
    static const int options[] = { 1, 11, 10, 12, 4, 3, 5 };

    mPauseMenuNumOptions = 7;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = options[i];
    }
    mPauseMenuType = 3;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__20cOVState_PAUSE_SPOKE);
#ifdef SKIP_ASM
void cOVState_PAUSE_SPOKE::onCreateScreen()
{
    static const int options[] = { 1, 12, 4, 3, 5 };

    mPauseMenuNumOptions = 5;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = options[i];
    }
    mPauseMenuType = 4;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__24cOVState_PAUSE_QUICKPLAY);
#ifdef SKIP_ASM
void cOVState_PAUSE_QUICKPLAY::onCreateScreen()
{
    static const int options[] = { 1, 2, 4, 3, 5 };

    mPauseMenuNumOptions = 5;
    for (int i = 0; i < mPauseMenuNumOptions; i++) {
        mPauseMenuOptions[i] = options[i];
    }
    mPauseMenuType = 5;
    cOVTemplate_PauseMenu::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatepause", onCreateScreen__21cOVState_PAUSE_ONLINE);

