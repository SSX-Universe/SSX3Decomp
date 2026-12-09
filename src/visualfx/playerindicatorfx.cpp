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
static inline void makebxvert(tUnknownMenuVertex& vert, const t4Vector& pos, const tARGB& colour, float u, float v)
{
    vert.R = (int)(colour.R * 255.0f);
    vert.G = (int)(colour.G * 255.0f);
    vert.B = (int)(colour.B * 255.0f);
    vert.A = (int)(colour.A * 128.0f);
    vert.Uv.z = 1.0f;
    vert.Position = pos;
    vert.Uv.x = u;
    vert.Uv.y = v;
}

INCLUDE_ASM("visualfx/playerindicatorfx", render__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
// Draws the beam over a player's head. 99.63%: register choice only; see docs/problematic_functions.md.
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
        if ((unsigned)(cBENewRaceInterface::newRace.cGameEvent - 4) < 2) {
            int location = SSXApp->Game->SectionMan->mBELocationID - 14;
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
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(1);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(7);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(2);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(43), 0);
    const t4Matrix* view = &cGraphicsMan::TheGraphicsMan->GetView();
    t4Vector right(view->Unknown00[0][0], view->Unknown00[1][0], view->Unknown00[2][0], 0.0f);
    t4Vector up(view->Unknown00[0][1], view->Unknown00[1][1], view->Unknown00[2][1], 0.0f);
    const t4Vector& head = AnimModel->SkelMatrices[HeadSkelIndex].getOffset();
    t4Vector tip = head + up * 20260.0f;
    t4Vector mid = head + up * 20130.0f;
    t4Vector top = head + up * 130.0f;
    t4Vector side = right * 85.0f;
    tARGB faded(0.0f, CurColor.R, CurColor.G, CurColor.B);
    tUnknownMenuVertex verts[8];
    makebxvert(verts[0], head - side, faded, 0.0f, 1.0f);
    makebxvert(verts[1], head + side, faded, 1.0f, 1.0f);
    makebxvert(verts[2], top - side, CurColor, 0.0f, 0.0f);
    makebxvert(verts[3], top + side, CurColor, 1.0f, 0.0f);
    makebxvert(verts[4], mid - side, CurColor, 0.0f, 1.0f);
    makebxvert(verts[5], mid + side, CurColor, 1.0f, 1.0f);
    makebxvert(verts[6], tip - side, faded, 0.0f, 0.0f);
    makebxvert(verts[7], tip + side, faded, 1.0f, 0.0f);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(8, verts, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
