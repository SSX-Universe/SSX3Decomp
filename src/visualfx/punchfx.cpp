#include "common.h"
#ifdef SKIP_ASM
#include "ai/rideranim.h"
#include "animation/animmodel.h"
#include "animation/animsequencer.h"
#include "render/graphicsman.h"
#include "visualfx/punchfx.h"
#include "visualfx/splashfx.h"
#endif

INCLUDE_ASM("visualfx/punchfx", __8cPunchFXi);
#ifdef SKIP_ASM
cPunchFX::cPunchFX()
{
    reset();
}
#endif

INCLUDE_ASM("visualfx/punchfx", _$_8cPunchFX);
#ifdef SKIP_ASM
cPunchFX::~cPunchFX()
{
}
#endif

INCLUDE_ASM("visualfx/punchfx", reset__8cPunchFX);
#ifdef SKIP_ASM
void cPunchFX::reset()
{
    mActive = 0;
}
#endif

INCLUDE_ASM("visualfx/punchfx", update__8cPunchFX);
#ifdef SKIP_ASM
// While a punch lands, puts four jittered sprites by the punching hand.
void cPunchFX::update()
{
    mActive = PunchStrength > 0.0f;
    if (!mActive) {
        return;
    }

    int bone = LHandSkelIndex;
    bool hit = false;
    tAIAnimID bodyAnim = RiderAnim->getCurrentAnimID(static_cast<tAIAnimSequencerID>(0));
    tAIAnimID punchAnim = RiderAnim->getCurrentAnimID(static_cast<tAIAnimSequencerID>(1));
    if (RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(1)) == kANCAT_Punch) {
        if (!RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(1)) {
            hit = RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(0) != 0;
        }
    }
    // Unnamed punch animations: 0x146 and 0x147 whole-body, 0x143 and 0x144 on the punch sequencer.
    if (bodyAnim == 0x146 || (punchAnim == 0x143 && hit)) {
        bone = IsRidingFakie ? LHandSkelIndex : RHandSkelIndex;
    } else if (bodyAnim == 0x147 || (punchAnim == 0x144 && hit)) {
        bone = IsRidingFakie ? RHandSkelIndex : LHandSkelIndex;
    } else {
        mActive = 0;
    }

    if (mActive) {
        t4Matrix* boneMatrix = &AnimModel->SkelMatrices[bone];
        t4Vector position = boneMatrix->getOffset();
        t4Matrix matrix = AnimModel->SkelMatrices[bone];
        matrix.setOffset(t4Vector::Zero); // keep only the bone's rotation
        position = position + matrix * t4Vector(8.0f, 0.0f, 0.0f, 0.0f);

        for (int i = 0; i < 4; i++) {
            float spread = PunchStrength * 3.0f;
            float maxSize = PunchStrength * 15.0f + 15.0f;
            Unknown10[i] = position
                + t4Vector(FXRand(-spread, spread), FXRand(-spread, spread), FXRand(-spread, spread), 0.0f);
            Unknown90[i] = FXRand(15.0f, maxSize);

            Unknown50[i] = tUnknownPunchColor(1.0f, FXRand(PunchStrength * 0.9f));
        }
    }
}
#endif

INCLUDE_ASM("visualfx/punchfx", render__8cPunchFX);
#ifdef SKIP_ASM
// Draws the four impact sprites while a punch is active..
void cPunchFX::render()
{
    if (!mActive) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDrawState(sDrawState::s_defaultDrawState);
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(24), 0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->textureClampMode(3);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(0x14);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(2);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(7);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(1);
    for (int i = 0; i < 4; i++) {
        t2Vector size(Unknown90[i], Unknown90[i]);
        t2Vector uv0(0.0f, 0.0f);
        t2Vector uv1(1.0f, 1.0f);
        cGraphicsMan* gm = cGraphicsMan::TheGraphicsMan;
        gm->DrawSprite(Unknown10[i], size, uv0, uv1, reinterpret_cast<const tARGB&>(Unknown50[i]));
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
