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

INCLUDE_ASM("visualfx/playerindicatorfx", render__18cPlayerIndicatorFX);
#ifdef SKIP_ASM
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
    t4Vector head = AnimModel->SkelMatrices[HeadSkelIndex].getOffset();
    t4Vector mid = head + up * 20130.0f;
    t4Vector tip = head + up * 20260.0f;
    t4Vector top = head + up * 130.0f;
    t4Vector side = right * 85.0f;
    tARGB faded;
    faded.R = CurColor.R;
    faded.G = CurColor.G;
    faded.B = CurColor.B;
    faded.A = 0.0f;
    char vertexStorage[8 * sizeof(tUnknownMenuVertex)] __attribute__((aligned(16)));
    tUnknownMenuVertex* verts = reinterpret_cast<tUnknownMenuVertex*>(vertexStorage);
    verts[0].Uv.x = 0.0f;
    verts[0].Uv.y = 1.0f;
    verts[0].Uv.z = 1.0f;
    verts[0].R = (int)(faded.R * 255.0f);
    verts[0].G = (int)(faded.G * 255.0f);
    verts[0].B = (int)(faded.B * 255.0f);
    verts[0].A = (int)(faded.A * 128.0f);
    verts[0].Position = head - side;
    verts[1].Uv.x = 1.0f;
    verts[1].Uv.y = 1.0f;
    verts[1].Uv.z = 1.0f;
    verts[1].R = (int)(faded.R * 255.0f);
    verts[1].G = (int)(faded.G * 255.0f);
    verts[1].B = (int)(faded.B * 255.0f);
    verts[1].A = (int)(faded.A * 128.0f);
    verts[1].Position = head + side;
    verts[2].Uv.x = 0.0f;
    verts[2].Uv.y = 0.0f;
    verts[2].Uv.z = 1.0f;
    verts[2].R = (int)(CurColor.R * 255.0f);
    verts[2].G = (int)(CurColor.G * 255.0f);
    verts[2].B = (int)(CurColor.B * 255.0f);
    verts[2].A = (int)(CurColor.A * 128.0f);
    verts[2].Position = top - side;
    verts[3].Uv.x = 1.0f;
    verts[3].Uv.y = 0.0f;
    verts[3].Uv.z = 1.0f;
    verts[3].R = (int)(CurColor.R * 255.0f);
    verts[3].G = (int)(CurColor.G * 255.0f);
    verts[3].B = (int)(CurColor.B * 255.0f);
    verts[3].A = (int)(CurColor.A * 128.0f);
    verts[3].Position = top + side;
    verts[4].Uv.x = 0.0f;
    verts[4].Uv.y = 1.0f;
    verts[4].Uv.z = 1.0f;
    verts[4].R = (int)(CurColor.R * 255.0f);
    verts[4].G = (int)(CurColor.G * 255.0f);
    verts[4].B = (int)(CurColor.B * 255.0f);
    verts[4].A = (int)(CurColor.A * 128.0f);
    verts[4].Position = mid - side;
    verts[5].Uv.x = 1.0f;
    verts[5].Uv.y = 1.0f;
    verts[5].Uv.z = 1.0f;
    verts[5].R = (int)(CurColor.R * 255.0f);
    verts[5].G = (int)(CurColor.G * 255.0f);
    verts[5].B = (int)(CurColor.B * 255.0f);
    verts[5].A = (int)(CurColor.A * 128.0f);
    verts[5].Position = mid + side;
    verts[6].Uv.x = 0.0f;
    verts[6].Uv.y = 0.0f;
    verts[6].Uv.z = 1.0f;
    verts[6].R = (int)(faded.R * 255.0f);
    verts[6].G = (int)(faded.G * 255.0f);
    verts[6].B = (int)(faded.B * 255.0f);
    verts[6].A = (int)(faded.A * 128.0f);
    verts[6].Position = tip - side;
    verts[7].Uv.x = 1.0f;
    verts[7].Uv.y = 0.0f;
    verts[7].Uv.z = 1.0f;
    verts[7].R = (int)(faded.R * 255.0f);
    verts[7].G = (int)(faded.G * 255.0f);
    verts[7].B = (int)(faded.B * 255.0f);
    verts[7].A = (int)(faded.A * 128.0f);
    verts[7].Position = tip + side;
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(8, verts, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
