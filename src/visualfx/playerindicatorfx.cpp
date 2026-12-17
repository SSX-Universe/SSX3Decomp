#include "common.h"
#include "visualfx/playerindicatorfx.h"
#include "eamath.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/ai.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/beintnewrace.h"
#include "main/sectionman.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "animation/animmodel.h"

// A global float (small data, unnamed) written by func_002F6B88; the PSP reads its counterpart as the pulse step.
extern float kBeamPulseRate;

INCLUDE_ASM("visualfx/playerindicatorfx", __18cPlayerIndicatorFXi);
#ifdef SKIP_ASM
cPlayerIndicatorFX::cPlayerIndicatorFX()
{
    reset();
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", _$_18cPlayerIndicatorFX);
#ifdef SKIP_ASM
cPlayerIndicatorFX::~cPlayerIndicatorFX()
{
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", reset__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// PSP cPlayerIndicatorFX::reset.
void cPlayerIndicatorFX::reset()
{
    MinColor = tARGB(0.5f, 1.0f, 0.0f, 0.0f);
    MaxColor = tARGB(0.7f, 1.0f, 0.7f, 0.7f);
    CurColor = MinColor;
    PulseAng = 0.0f;
}
#endif

INCLUDE_ASM("visualfx/playerindicatorfx", update__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// PSP cPlayerIndicatorFX::update: pulses CurColor between MinColor and MaxColor.
void cPlayerIndicatorFX::update()
{
    if (isHuman()) {
        PulseAng = minradian(PulseAng + kBeamPulseRate * (1.0f / 60.0f));
        float t = EA::Math::fCos(PulseAng) * 0.5f + 0.5f;
        float s = 1.0f - t;
        CurColor.A = t * MinColor.A + s * MaxColor.A;
        CurColor.R = t * MinColor.R + s * MaxColor.R;
        CurColor.G = t * MinColor.G + s * MaxColor.G;
        CurColor.B = t * MinColor.B + s * MaxColor.B;
    }
}
#endif

// Fills one beam vertex (PSP name; the PSP scales alpha by 255, the PS2 by 128).
static inline void makebxvert(tBxVertex& vert, const t4Vector& l, const tARGB& col, float u, float v)
{
    vert.r = (int)(col.R * 255.0f);
    vert.g = (int)(col.G * 255.0f);
    vert.b = (int)(col.B * 255.0f);
    vert.a = (int)(col.A * 128.0f);
    vert.one = 1.0f;
    vert.p = l;
    vert.u = u;
    vert.v = v;
}

INCLUDE_ASM("visualfx/playerindicatorfx", render__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// Draws the beam over a player's head.
void cPlayerIndicatorFX::render()
{
    bool show = false;
    if (SSXApp->Game->AI->NumberOfPlayersAllocated >= 2) {
        if (isHuman()) {
            if (SSXApp->Game->ViewMan->m_uiNumView >= 2) {
                show = SSXApp->Game->ViewMan->m_uiCurrentView != ViewIndex;
            }
        }
        SSXApp->BE->getInterface(kInt_Network);
        if (cBENetworkInterface::networkOpt.bIsNetworkGame) {
            show = reinterpret_cast<const int&>(Local) == 0;
        }
    } else if (!isHuman()) {
        cBE::getBE()->getInterface(kInt_Newrace);
        if ((unsigned)(cBENewRaceInterface::newRace.cGameEvent - kGAMEEVENT_RIVALTIME) < 2) {
            int location = SSXApp->Game->SectionMan->mBELocationID - kLOCATION_ABC1;
            show = (unsigned)location < 3;
        }
    }
    if (mPlayingNIS) {
        show = false;
    }
    if (!show) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(GM_ZMASK_ON);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(GM_SORT_TRANSLUCENT);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(43), 0);
    const t4Matrix* view = &cGraphicsMan::TheGraphicsMan->GetView();
    t4Vector right(view->Matrix.M[0][0], view->Matrix.M[1][0], view->Matrix.M[2][0], 0.0f);
    t4Vector up(view->Matrix.M[0][1], view->Matrix.M[1][1], view->Matrix.M[2][1], 0.0f);
    const t4Matrix& headMatrix = AnimModel->SkelMatrices[HeadSkelIndex];
    const t4Vector& head = headMatrix.getOffset();
    t4Vector tip = head + up * 20260.0f;
    t4Vector mid = head + up * 20130.0f;
    t4Vector top = head + up * 130.0f;
    t4Vector side = right * 85.0f;
    tARGB faded(0.0f, CurColor.R, CurColor.G, CurColor.B);
    tBxVertex verts[8];
    makebxvert(verts[0], head - side, faded, 0.0f, 1.0f);
    makebxvert(verts[1], head + side, faded, 1.0f, 1.0f);
    makebxvert(verts[2], top - side, CurColor, 0.0f, 0.0f);
    makebxvert(verts[3], top + side, CurColor, 1.0f, 0.0f);
    makebxvert(verts[4], mid - side, CurColor, 0.0f, 1.0f);
    makebxvert(verts[5], mid + side, CurColor, 1.0f, 1.0f);
    makebxvert(verts[6], tip - side, faded, 0.0f, 0.0f);
    makebxvert(verts[7], tip + side, faded, 1.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(8, verts, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
