#include "common.h"
#include "main/bxloadindicator.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "fe/felocale.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cBXLoadIndicator", __16cBXLoadIndicator);
#ifdef SKIP_ASM
cBXLoadIndicator::cBXLoadIndicator()
{
    mpLoadText = 0;
    mpFont = 0;
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cBXLoadIndicator", Init__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Init()
{
    mpLoadText = SSXApp->getFELocale()->getString("kT_ovrcmnloading");
    mpFont = SSXApp->getGame()->getUI()->getFontInterface()->getFontByHashName(GetHashValue32("fefont"));
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cBXLoadIndicator", DeInit__16cBXLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::DeInit()
{
    mpLoadText = 0;
    mpFont = 0;
    mLoadIndicators = 0;
    mAnimFrame = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/cBXLoadIndicator", Update__16cBXLoadIndicator);
#ifdef SKIP_ASM
// While something is loading, the indicator animates over two seconds, wrapping round.
void cBXLoadIndicator::Update()
{
    if (mLoadIndicators != 0) {
        float* frame = &mAnimFrame;
        float period = 2.0f;
        float t = *frame + 1.0f / 60.0f;
        *frame = t;
        if (t > period) {
            do {
                t -= period;
            } while (t > period);
            *frame = t;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/cBXLoadIndicator", Render__16cBXLoadIndicator);

INCLUDE_ASM("_Unknown/cBXLoadIndicator", Show__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
void cBXLoadIndicator::Show(eLoadIndicator indicator)
{
    mLoadIndicators |= 1 << indicator;
}
#endif

INCLUDE_ASM("_Unknown/cBXLoadIndicator", Hide__16cBXLoadIndicatorQ216cBXLoadIndicator14eLoadIndicator);
#ifdef SKIP_ASM
// Clears the indicator's bit; the animation restarts when none is left.
void cBXLoadIndicator::Hide(eLoadIndicator indicator)
{
    mLoadIndicators &= ~(1 << indicator);
    if (mLoadIndicators == 0) {
        mAnimFrame = 0.0f;
    }
}
#endif
