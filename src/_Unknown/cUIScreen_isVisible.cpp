#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIScreen_isVisible", isVisible__C9cUIScreen);
#ifdef SKIP_ASM
bool cUIScreen::isVisible() const
{
    return mRootGroup.isVisible();
}
#endif
