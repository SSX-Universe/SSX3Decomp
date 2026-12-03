#include "common.h"
#include "main/bxloadindicator.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "fe/felocale.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cBXLoadIndicator_Init", Init__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Init()
{
    mpLoadText = SSXApp->getFELocale()->getString("kT_ovrcmnloading");
    mpFont = SSXApp->getGame()->getUI()->getFontInterface()->getFontByHashName(GetHashValue32("fefont"));
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif
