#include "common.h"
#include "main/bxloadindicator.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "fe/felocale.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "argb.h"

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
#ifdef SKIP_ASM
// Draws the "loading" text with a pulsing spinner sprite beside it, in a 640x480 orthographic view.
void cBXLoadIndicator::Render()
{
    struct tPod {
        float x, y;
    };
    static tPod sShadowOffset;
    static int sInit;
    if (mLoadIndicators == 0) {
        return;
    }
    if (!sInit) {
        sInit = 1;
        sShadowOffset.x = 3.0f;
        sShadowOffset.y = 3.0f;
    }
    float pulse = mAnimFrame - 1.0f;
    if (pulse < 0.0f) {
        pulse = -pulse;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->PushViewport();
    cGraphicsMan::TheGraphicsMan->PushView();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->SetPixelTest(2, 0, 0x14);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, true, false);
    mpFont->Color = tARGB(1.0f, 1.0f, 1.0f, 0.0f);
    mpFont->setScale(0.7f, 0.7f);
    mpFont->ShadowColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    mpFont->ShadowOffset = *reinterpret_cast<t2Vector*>(&sShadowOffset);
    float width = mpFont->textExtent(mpFont->Scale.x, mpFont->Scale.y, mpLoadText, 0, false);
    float x = 620.0f - width;
    float y = 445.0f - mpFont->getMaxCharHeight() * 0.35f;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(31);
    mpFont->text(x, y, mpLoadText);
    mpFont->ShadowOffset = t2Vector(2.0f, 2.0f);
    t4Vector pos(x - 17.0f, y, 0.0f, 1.0f);
    t2Vector size(pulse * 18.0f, 18.0f);
    t2Vector uv0(0.0f, 0.0f);
    t2Vector uv1(1.0f, 1.0f);
    tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->m_textureState.m_texid[0] = cGraphicsMan::TheGraphicsMan->m_EffectTexMap[70];
    cGraphicsMan::TheGraphicsMan->DrawSprite(pos, size, uv0, uv1, colour);
    cGraphicsMan::TheGraphicsMan->PopView();
    cGraphicsMan::TheGraphicsMan->PopViewport();
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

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
