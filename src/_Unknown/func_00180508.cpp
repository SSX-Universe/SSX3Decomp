#include "common.h"
#include "fe/feinput.h"

INCLUDE_ASM("_Unknown/func_00180508", __15cScreenKeyboardP8cUIState);
#ifdef SKIP_ASM
cScreenKeyboard::cScreenKeyboard(cUIState* state) : cUIScreen(state)
{
    mIncludeNumbers = 0;
    mIncludeShift = 0;
    mIncludeSpace = 0;
    mShiftOn = 1;
    mHiScoreName[0] = '\0';
    mCursorPos = 0;
    mFirstKey = 1;
    mCurrentKey = 10;
    mMaxChars = 45;
}
#endif
