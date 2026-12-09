#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/wipeoutcontrol.h"
#include "animation/gameanimmap.h"
#include "eamath.h"
#include "animation/animsequencer.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "ai/ai.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "ai/ridermetrix.h"
#include "wscript/wscriptman.h"
#include "ai/computer.h"
#include "path/pathsys.h"
#include "camera/camera.h"

INCLUDE_ASM("ai/control/wipeoutcontrol", gainFocus__15cWipeoutControl13eControlState);
#ifdef SKIP_ASM
void cWipeoutControl::gainFocus(eControlState prev)
{
    TrickBoostSec = 0.0f;
    SpeedBoostSec = 0.0f;
    IsNewImpact = false;
    RecoverPercent = 0.0f;
    cAudioInterface::bxAudio()->ResetWipeoutRecoverHit(this);

    RiderPrevPose = AnimModel->getSkelPose()[HipSkelIndex];
    BoardPrevPose = AnimModel->getSkelPose()[BoardChildSkelIndex];
    RiderPrevPose.P += ResolveOffset;
    BoardPrevPose.P += ResolveOffset;
    RiderState = kRS_Launch;

    // Knocked off the board, the board is thrown clear.
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WHitNoBoard) {
        RiderHandler->func_00136D40(Velocity, t4Vector::Zero, BoardPrevPose);
        LegIK = 0.0f;
    }

    SSXApp->getGame()->getReplay()->eventWipeout(AIIndex, RiderMetrix->Totals);
    cWScriptMan::TheWScriptMan->eventWipeout();
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", update__15cWipeoutControlRC11tWipeoutCmd);
#ifdef SKIP_ASM
// Each press of the recover button fills the recovery meter, while the meter otherwise drains back to empty.
void cWipeoutControl::update(const tWipeoutCmd& cmd)
{
    setupBoostWarp(false, false);
    if (checkForReset(cmd.Reset, eAR_None)) {
        return;
    }
    if (canRecover()) {
        RecoverPercent = rateslide(RecoverPercent, 0.0f, 0.0041698627f);
        if (cmd.Recover) {
            float rate = 17.002617f;
            switch (mWipeoutRecoveryMode) {
            case 0:
                rate = 8.001495f;
                break;
            case 2:
                rate = 34.002766f;
                break;
            }
            RecoverPercent += rate * (1.0f / 60.0f);
            if (RecoverPercent >= 1.0f) {
                cAudioInterface::bxAudio()->PlayWipeoutRecoverFull(this);
            } else {
                cAudioInterface::bxAudio()->PlayWipeoutRecoverHit(this, RecoverPercent);
            }
        }
    }
    switch (RiderState) {
    case kRS_Launch:
        updateLaunch();
        break;
    case kRS_Air:
        updateAir();
        break;
    case kRS_Ground:
        updateGround();
        break;
    case kRS_Recover:
        updateRecover();
        break;
    case kRS_Stuck:
        updateStuck();
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", updateLaunch__15cWipeoutControl);
#ifdef SKIP_ASM
// Throws the rider (and, when the board comes off, the board) with the velocity the hit clip had at its last frame,
// then starts the air or ground part of the wipeout.
void cWipeoutControl::updateLaunch()
{
    tPose* riderPose = &AnimModel->getSkelPose()[HipSkelIndex];
    tPose* boardPose = &AnimModel->getSkelPose()[BoardChildSkelIndex];
    float percent = RiderAnim->getCurrentAnimFramePercent(kSEQR_Body);
    if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)) {
        cAnimSequence* seq = RiderAnim->getCurrentAnimSequence(kSEQR_Body);
        float invDt = seq->TimeScale / ((percent - PrevFramePercent) * seq->getTotalTime(0));
        // PSP cWipeoutControl::calcVelFromAnim, written out here for the rider and the board. FrameRateFactor is
        // read directly (PSP cRiderAnimBase::getFrameRateFactor) and the conjugate is PSP tquat::invert.
        t4Vector vel = (riderPose->P - RiderPrevPose.P) * RiderAnim->FrameRateFactor * invDt;
        t4Vector diff = riderPose->Q - RiderPrevPose.Q;
        tquat spin = static_cast<const tquat&>(diff) * static_cast<const tquat&>(riderPose->Q).invert();
        t4Vector angVel = t4Vector(spin.x, spin.y, spin.z, 0.0f) * (invDt * 2.0f);
        RiderHandler->throwRider(Velocity, angVel);
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WHitLoseBoard) {
            vel = (boardPose->P - BoardPrevPose.P) * RiderAnim->FrameRateFactor * invDt;
            diff = boardPose->Q - BoardPrevPose.Q;
            spin = static_cast<const tquat&>(diff) * static_cast<const tquat&>(boardPose->Q).invert();
            angVel = t4Vector(spin.x, spin.y, spin.z, 0.0f) * (invDt * 2.0f);
            RiderHandler->func_00136D40(vel, angVel, *boardPose);
        }
        if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Air) {
            RiderState = kRS_Air;
            playWipeoutHitTransitionAnim();
        } else {
            RiderState = kRS_Ground;
            playWipeoutHitTransitionAnim();
            if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide
                || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
                cAudioInterface::bxAudio()->WipeoutSlideStart(this);
            } else {
                cAudioInterface::bxAudio()->WipeoutTumbleStart(this);
            }
        }
    } else if (percent < 0.95f) {
        PrevFramePercent = percent;
        RiderPrevPose = *riderPose;
        BoardPrevPose = *boardPose;
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", updateGround__15cWipeoutControl);
#ifdef SKIP_ASM
// The tumble or slide along the ground: shakes the camera with the speed, and once the clip ends (or the rider
// slows down) either gets up, resets the rider or gets stuck. Leaving the ground starts the air part again.
void cWipeoutControl::updateGround()
{
    float speed = ~Velocity;
    if (ViewIndex >= 0) {
        // PSP rampStep(0, 100, cps2kph(speed)); retail divides without subtracting the zero.
        float kph = cps2kph(speed);
        float shake = 0.0f;
        float hi = 100.0f;
        if (0.0f <= kph) {
            if (kph <= hi) {
                shake = kph / hi;
            } else {
                shake = 1.0f;
            }
        }
        if (isLocal()) {
            SSXApp->getGame()->getViewMan()->getView(ViewIndex)->shakeCamera(eCST_Wipeout, shake, 0.0f);
        }
    }
    float rate = chooseTumbleAnimRate();
    vibrationRumble(rate * 0.5f);
    if (IsNewImpact) {
        IsNewImpact = false;
        vibrationBump(~LatestImpact);
    } else if (isYardsale() && speed < kph2cps(1.0f)) {
        playWipeoutStuckAnim();
        RiderState = kRS_Stuck;
        cAudioInterface::bxAudio()->WipeoutSlideEnd(this);
        cAudioInterface::bxAudio()->WipeoutTumbleEnd(this);
    } else if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)
               || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide
               || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
        float minSpeed = kph2cps(25.0f);
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == static_cast<tAIAnimCategoryID>(0x1C)) { // PSP 0x1F
            minSpeed = kph2cps(60.0f);
        }
        bool done = RecoverPercent >= 1.0f || isPastFinishLine();
        if ((!isYardsale() && speed < minSpeed) || done) {
            if (SurfaceType == eST_Rock_WipeOut || isYardsale()) {
                if (done) {
                    checkForReset(false, eAR_UberWipeout);
                    flagEventWipeoutRecover(true);
                } else if (speed < kph2cps(10.0f)) {
                    playWipeoutStuckAnim();
                    RiderState = kRS_Stuck;
                }
            } else {
                flagEventWipeoutRecover(done);
                if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == static_cast<tAIAnimCategoryID>(0x1C)) {
                    // PSP: PlayGrunt(this, 1, true)
                    cAudioInterface::bxAudio()->PlayGrunt(this, 1, 0);
                }
                playWipeoutGroundRecoverAnim();
                RiderState = kRS_Recover;
            }
            cAudioInterface::bxAudio()->WipeoutSlideEnd(this);
            cAudioInterface::bxAudio()->WipeoutTumbleEnd(this);
        } else if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Air) {
            playWipeoutAirAnim();
            RiderState = kRS_Air;
            cAudioInterface::bxAudio()->WipeoutSlideEnd(this);
            cAudioInterface::bxAudio()->WipeoutTumbleEnd(this);
        } else if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)) {
            playWipeoutGroundAnim();
        }
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", updateAir__15cWipeoutControl);
#ifdef SKIP_ASM
// The airborne part of a wipeout: a new impact either goes flat into the ground (stuck) or starts the ground
// tumble or slide; without one, the rider recovers once the clip ends.
void cWipeoutControl::updateAir()
{
    chooseTumbleAnimRate();
    if (IsNewImpact) {
        if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Ground) {
            if (GroundNormal.z > 0.9f && LatestImpact * GroundNormal < ~LatestImpact * -0.9f) {
                playWipeoutStuckAnim();
                Velocity = GroundNormal * (GroundNormal * Velocity);
                RiderState = kRS_Stuck;
            } else {
                if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide
                    || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
                    playWipeoutGroundImpactAnim();
                    cAudioInterface::bxAudio()->WipeoutSlideStart(this);
                } else {
                    float percent = RiderAnim->getCurrentAnimFramePercent(kSEQR_Body);
                    playWipeoutGroundAnim();
                    float totalTime = RiderAnim->getCurrentAnimSequence(kSEQR_Body)->getTotalTime(0);
                    RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setSubAnimTime(0, totalTime * percent);
                    cAudioInterface::bxAudio()->WipeoutTumbleStart(this);
                }
                RiderState = kRS_Ground;
            }
            cAudioInterface::bxAudio()->WipeoutHit(this);
        }
        IsNewImpact = false;
        vibrationBump(~LatestImpact);
    } else if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)
               || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide
               || RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
        bool done = false;
        if (RecoverPercent >= 1.0f || isPastFinishLine()) {
            done = true;
        }
        if (done) {
            // Retail reads this flag at 0x150 as a word and compares it with 1.
            bool yardsale = *reinterpret_cast<int*>(&UseBoardOrientation) == 1;
            if (!yardsale) {
                flagEventWipeoutRecover(done);
                playWipeoutAirRecoverAnim();
                RiderState = kRS_Recover;
            } else {
                checkForReset(false, eAR_UberWipeout);
                flagEventWipeoutRecover(true);
            }
        } else if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Ground) {
            playWipeoutGroundAnim();
            RiderState = kRS_Ground;
        } else if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)) {
            playWipeoutAirAnim();
        }
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", updateRecover__15cWipeoutControl);
#ifdef SKIP_ASM
// Waits for the getting-up animation, then hands the rider back to the ground controls or into the air.
void cWipeoutControl::updateRecover()
{
    if (IsNewImpact) {
        IsNewImpact = false;
        vibrationBump(~LatestImpact);
        cAudioInterface::bxAudio()->Land(this, 0.0f);
    }
    if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Ground) {
        vibrationRumble((1.0f - RiderAnim->getCurrentAnimFramePercent(kSEQR_Body)) * 2.0f);
    }
    if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body)) {
        if (RiderHandler->getWipeoutMotionState() == cWipeoutMotionState::kWMS_Ground) {
            RiderAnim->play(static_cast<tAIAnimID>(5), false, -1.0f);
            setControlState(static_cast<eControlState>(0));
            setMotionState(static_cast<eMotionState>(0));
        } else {
            RiderMetrix->evTakeoff(IsRidingFakie != IsGoofyStance, false);
            RiderAnim->play(static_cast<tAIAnimID>(0x11F), false, -1.0f);
            setControlState(static_cast<eControlState>(5));
            setMotionState(static_cast<eMotionState>(1));
        }
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", updateStuck__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::updateStuck()
{
    bool done = RecoverPercent >= 1.0f || isPastFinishLine();
    if (RiderAnim->isCurrentAnimEndFlag(kSEQR_Body) || done) {
        flagEventWipeoutRecover(done);
        checkForReset(false, eAR_Stuck);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutHitTransitionAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutHitTransitionAnim()
{
    bool inAir = RiderState == kRS_Air;
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    switch (current) {
    case 0x148:
        anim = inAir ? (tAIAnimID)0x175 : (tAIAnimID)0x16A;
        break;
    case 0x149:
        anim = inAir ? (tAIAnimID)0x176 : (tAIAnimID)0x16B;
        break;
    case 0x14A:
        anim = inAir ? (tAIAnimID)0x177 : (tAIAnimID)0x16C;
        break;
    case 0x14B:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x14C:
        anim = inAir ? (tAIAnimID)0x179 : (tAIAnimID)0x16E;
        break;
    case 0x14D:
        anim = inAir ? (tAIAnimID)0x17A : (tAIAnimID)0x16F;
        break;
    case 0x14E:
        anim = inAir ? (tAIAnimID)0x17D : (tAIAnimID)0x172;
        break;
    case 0x14F:
        anim = inAir ? (tAIAnimID)0x17E : (tAIAnimID)0x173;
        break;
    case 0x150:
        anim = inAir ? (tAIAnimID)0x178 : (tAIAnimID)0x16D;
        break;
    case 0x151:
        anim = inAir ? (tAIAnimID)0x17C : (tAIAnimID)0x171;
        break;
    case 0x152:
        anim = inAir ? (tAIAnimID)0x175 : (tAIAnimID)0x16A;
        break;
    case 0x153:
        anim = inAir ? (tAIAnimID)0x176 : (tAIAnimID)0x16B;
        break;
    case 0x154:
        anim = inAir ? (tAIAnimID)0x177 : (tAIAnimID)0x16C;
        break;
    case 0x155:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x156:
        anim = inAir ? (tAIAnimID)0x179 : (tAIAnimID)0x16E;
        break;
    case 0x157:
        anim = inAir ? (tAIAnimID)0x17E : (tAIAnimID)0x173;
        break;
    case 0x158:
        anim = inAir ? (tAIAnimID)0x17C : (tAIAnimID)0x171;
        break;
    case 0x159:
        anim = inAir ? (tAIAnimID)0x178 : (tAIAnimID)0x16D;
        break;
    case 0x15A:
        anim = inAir ? (tAIAnimID)0x17A : (tAIAnimID)0x16F;
        break;
    case 0x15B:
        anim = inAir ? (tAIAnimID)0x17D : (tAIAnimID)0x172;
        break;
    case 0x15C:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x15D:
        anim = inAir ? (tAIAnimID)0x17C : (tAIAnimID)0x171;
        break;
    case 0x15E:
        anim = inAir ? (tAIAnimID)0x177 : (tAIAnimID)0x16C;
        break;
    case 0x15F:
        anim = inAir ? (tAIAnimID)0x179 : (tAIAnimID)0x16E;
        break;
    case 0x160:
        anim = inAir ? (tAIAnimID)0x17E : (tAIAnimID)0x173;
        break;
    case 0x161:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x162:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x163:
        anim = inAir ? (tAIAnimID)0x17D : (tAIAnimID)0x172;
        break;
    case 0x164:
        anim = inAir ? (tAIAnimID)0x176 : (tAIAnimID)0x16B;
        break;
    case 0x165:
        anim = inAir ? (tAIAnimID)0x175 : (tAIAnimID)0x16A;
        break;
    case 0x166:
        anim = inAir ? (tAIAnimID)0x17B : (tAIAnimID)0x170;
        break;
    case 0x167:
        anim = inAir ? (tAIAnimID)0x17D : (tAIAnimID)0x172;
        break;
    case 0x168:
        anim = inAir ? (tAIAnimID)0x17F : (tAIAnimID)0x174;
        break;
    case 0x169:
        anim = inAir ? (tAIAnimID)0x17F : (tAIAnimID)0x174;
        break;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
        chooseTumbleAnimRate();
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutAirAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutAirAnim()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    bool riderOriented = !UseBoardOrientation;
    if (riderOriented) {
        switch (current) {
        case 0x16A:
            anim = (tAIAnimID)0x175;
            break;
        case 0x16B:
            anim = (tAIAnimID)0x176;
            break;
        case 0x16C:
            anim = (tAIAnimID)0x177;
            break;
        case 0x16D:
            anim = (tAIAnimID)0x178;
            break;
        case 0x16E:
            anim = (tAIAnimID)0x179;
            break;
        case 0x16F:
            anim = (tAIAnimID)0x17A;
            break;
        case 0x170:
            anim = (tAIAnimID)0x17B;
            break;
        case 0x171:
            anim = (tAIAnimID)0x17C;
            break;
        case 0x172:
            anim = (tAIAnimID)0x17D;
            break;
        case 0x173:
            anim = (tAIAnimID)0x17E;
            break;
        case 0x180:
            anim = (tAIAnimID)0x17B;
            break;
        case 0x181:
            anim = (tAIAnimID)0x17C;
            break;
        case 0x182:
            anim = (tAIAnimID)0x17D;
            break;
        case 0x183:
            anim = (tAIAnimID)0x17E;
            break;
        }
    } else {
        anim = (tAIAnimID)0x17F;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
        chooseTumbleAnimRate();
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutGroundAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutGroundAnim()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    bool riderOriented = !UseBoardOrientation;
    if (riderOriented) {
        switch (current) {
        case 0x175:
            anim = (tAIAnimID)0x16A;
            break;
        case 0x176:
            anim = (tAIAnimID)0x16B;
            break;
        case 0x177:
            anim = (tAIAnimID)0x16C;
            break;
        case 0x178:
            anim = (tAIAnimID)0x16D;
            break;
        case 0x179:
            anim = (tAIAnimID)0x16E;
            break;
        case 0x17A:
            anim = (tAIAnimID)0x16F;
            break;
        case 0x17B:
            anim = (tAIAnimID)0x170;
            break;
        case 0x17C:
            anim = (tAIAnimID)0x171;
            break;
        case 0x17D:
            anim = (tAIAnimID)0x172;
            break;
        case 0x17E:
            anim = (tAIAnimID)0x173;
            break;
        case 0x180:
            anim = (tAIAnimID)0x170;
            break;
        case 0x181:
            anim = (tAIAnimID)0x171;
            break;
        case 0x182:
            anim = (tAIAnimID)0x172;
            break;
        case 0x183:
            anim = (tAIAnimID)0x173;
            break;
        }
    } else {
            anim = (tAIAnimID)0x174;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
        chooseTumbleAnimRate();
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutAirRecoverAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutAirRecoverAnim()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    switch (current) {
    case 0x175:
        anim = (tAIAnimID)0x18F;
        break;
    case 0x176:
        anim = (tAIAnimID)0x190;
        break;
    case 0x177:
        anim = (tAIAnimID)0x191;
        break;
    case 0x178:
        anim = (tAIAnimID)0x192;
        break;
    case 0x179:
        anim = (tAIAnimID)0x193;
        break;
    case 0x17A:
        anim = (tAIAnimID)0x194;
        break;
    case 0x17B:
        anim = (tAIAnimID)0x195;
        break;
    case 0x17C:
        anim = (tAIAnimID)0x196;
        break;
    case 0x17D:
        anim = (tAIAnimID)0x197;
        break;
    case 0x17E:
        anim = (tAIAnimID)0x198;
        break;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutGroundRecoverAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutGroundRecoverAnim()
{
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim = current;
    switch (current) {
    case 0x16A:
        anim = (tAIAnimID)0x185;
        break;
    case 0x16B:
        anim = (tAIAnimID)0x186;
        break;
    case 0x16C:
        anim = (tAIAnimID)0x187;
        break;
    case 0x16D:
        anim = (tAIAnimID)0x188;
        break;
    case 0x16E:
        anim = (tAIAnimID)0x189;
        break;
    case 0x16F:
        anim = (tAIAnimID)0x18A;
        break;
    case 0x170:
        anim = (tAIAnimID)0x18B;
        break;
    case 0x171:
        anim = (tAIAnimID)0x18C;
        break;
    case 0x172:
        anim = (tAIAnimID)0x18D;
        break;
    case 0x173:
        anim = (tAIAnimID)0x18E;
        break;
    case 0x180:
        anim = (tAIAnimID)0x18B;
        break;
    case 0x181:
        anim = (tAIAnimID)0x18C;
        break;
    case 0x182:
        anim = (tAIAnimID)0x18D;
        break;
    case 0x183:
        anim = (tAIAnimID)0x18E;
        break;
    }
    if (anim != current) {
        RiderAnim->play(anim, false, -1.0f);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutStuckAnim__15cWipeoutControl);
#ifdef SKIP_ASM
// Starts the stuck clip from where the rider lies now: moves the rider by the clip's hip pose relative to its root,
// and turns the animation the other way by the same amount so the body stays where it is.
void cWipeoutControl::playWipeoutStuckAnim()
{
    tAIAnimID anim = static_cast<tAIAnimID>(0x199);
    if (!isYardsale()) {
        anim = static_cast<tAIAnimID>(0x19A);
    }
    tAnimBlendFrame frame = RiderAnim->getAIAnimFrame(anim, 0.0f, D_004A4C08);
    tPose root = AnimModel->getFrameRoot(frame, 0);
    tPose hip;
    hip.P = AnimModel->getBoneOffset(HipSkelIndex);
    hip.Q = AnimModel->getBoneQuaternion(HipSkelIndex);
    tPose offset = hip * root.invert();
    Orientation = Orientation * offset;
    updateOrientationImplicit();
    RiderAnim->changeOrientationOffset(offset.invert());
    RiderAnim->play(anim, false, -1.0f);
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", playWipeoutGroundImpactAnim__15cWipeoutControl);
#ifdef SKIP_ASM
void cWipeoutControl::playWipeoutGroundImpactAnim()
{
    switch (RiderAnim->getCurrentAnimID(kSEQR_Body)) {
    case 0x17B:
        RiderAnim->play((tAIAnimID)0x180, false, -1.0f);
        break;
    case 0x17C:
        RiderAnim->play((tAIAnimID)0x181, false, -1.0f);
        break;
    case 0x17D:
        RiderAnim->play((tAIAnimID)0x182, false, -1.0f);
        break;
    case 0x17E:
        RiderAnim->play((tAIAnimID)0x183, false, -1.0f);
        break;
    case 0x17F:
        RiderAnim->play((tAIAnimID)0x184, false, -1.0f);
        break;
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", chooseTumbleAnimRate__15cWipeoutControl);
#ifdef SKIP_ASM
float cWipeoutControl::chooseTumbleAnimRate()
{
    const t4Vector& angVel = RiderHandler->getRiderAngVel();
    float totalTime = RiderAnim->getCurrentAnimSequence(kSEQR_Body)->getTotalTime(0);
    float rate = bracket(0.5f, ~angVel * totalTime * (1.0f / (EA::Math::kPi * 2.0f)), 2.0f);
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlide ||
        RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_WSlideNoBoard) {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(1.0f);
    } else if (RecoverPercent >= 1.0f || isPastFinishLine()) {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(rate >? 2.0f);
    } else {
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(rate);
    }
    return rate;
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", loseFocus__15cWipeoutControl13eControlState);
#ifdef SKIP_ASM
void cWipeoutControl::loseFocus(eControlState next)
{
    if (AITick() % 2 == 0) {
        if (isHuman()) {
            flagEventReaction(kREACT_Neg, 0.0f);
        }
        cAudioInterface::bxAudio()->func_002A02D8(this);
    }
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", writeToReplayFrame__15cWipeoutControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWipeoutControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cWipeoutControlState*>(this)), sizeof(cWipeoutControlState));
}
#endif

INCLUDE_ASM("ai/control/wipeoutcontrol", readFromReplayFrame__15cWipeoutControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cWipeoutControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cWipeoutControlState*>(this)), sizeof(cWipeoutControlState));
}
#endif
