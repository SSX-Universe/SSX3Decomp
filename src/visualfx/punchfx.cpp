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
    tAIAnimID bodyAnim = RiderAnim->getCurrentAnimID(kSEQR_GraftCycle);
    tAIAnimID punchAnim = RiderAnim->getCurrentAnimID(kSEQR_Graft);
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
        if (!RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(1)) {
            hit = RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->isEventSet(0) != 0;
        }
    }
    // Unnamed punch animations: 0x146 and 0x147 whole-body, 0x143 and 0x144 on the punch sequencer.
    if (bodyAnim == kAID_PunchTSCycle || (punchAnim == kAID_PunchTS && hit)) {
        bone = IsRidingFakie ? LHandSkelIndex : RHandSkelIndex;
    } else if (bodyAnim == kAID_PunchHSCycle || (punchAnim == kAID_PunchHS && hit)) {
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
            mSpritePos[i] = position
                + t4Vector(FXRand(-spread, spread), FXRand(-spread, spread), FXRand(-spread, spread), 0.0f);
            mSpriteSize[i] = FXRand(15.0f, maxSize);

            mSpriteColour[i] = tPunchColor(1.0f, FXRand(PunchStrength * 0.9f));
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
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->textureClampMode(GM_CLAMP_CLAMPU_CLAMPV);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(GM_DEPTH_GREATER);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(GM_ATEST_NONE);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(0x14);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortMode(GM_SORT_TRANSLUCENT);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaSortRef(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthMaskMode(GM_ZMASK_ON);
    for (int i = 0; i < 4; i++) {
        cGraphicsMan::TheGraphicsMan->DrawSprite(mSpritePos[i], t2Vector(mSpriteSize[i], mSpriteSize[i]), t2Vector(0.0f, 0.0f),
                                                 t2Vector(1.0f, 1.0f), reinterpret_cast<const tARGB&>(mSpriteColour[i]));
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif
