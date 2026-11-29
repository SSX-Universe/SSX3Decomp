#include "common.h"
#include "ai/control/boardpresscontrol.h"
#include "ai/ridermetrix.h"
#include "ai/riderhandler.h"
#include "sound/ssxaudio.h"
#include "eamath.h"

INCLUDE_ASM("ai/control/boardpresscontrol", gainFocus__18cBoardPressControl13eControlState);
#ifdef SKIP_ASM
void cBoardPressControl::gainFocus(eControlState prev)
{
    State = 0;
    JumpHeldSec = 0.0f;
    BalanceSec = 0.0f;
    OffBalanceSec = 0.0f;
    PressTimer = 0.0f;
    IsOllieHeld = false;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", update__18cBoardPressControlRC14tBoardPressCmd);

INCLUDE_ASM("ai/control/boardpresscontrol", loseFocus__18cBoardPressControl13eControlState);
#ifdef SKIP_ASM
void cBoardPressControl::loseFocus(eControlState next)
{
    PressMode = kPM_None;
    {
        cRider* rider = this;
        rider->BoardPressBal.Rate = 1.0f / 60.0f;
        rider->BoardPressBal.Terminus = 0.0f;
    }
    {
        cRider* rider = this;
        rider->BoardPressInto.Rate = 2.0f * (1.0f / 60.0f);
        rider->BoardPressInto.Terminus = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", changeFakieBoardPress__18cBoardPressControl);
#ifdef SKIP_ASM
// Turns the rider round during a board press: fakie, the animation's facing, the press side and the pivot.
void cBoardPressControl::changeFakieBoardPress()
{
    IsRidingFakie = !IsRidingFakie;
    RiderAnim->setHeadingOffset(IsRidingFakie ? EA::Math::kPi : 0.0f);
    RiderAnim->setIsFlipped(IsRidingFakie);
    if (RailslideMode == 1) {
        RailslideMode = 2;
    } else if (RailslideMode == 2) {
        RailslideMode = 1;
    }
    BoardPressPivot.Value = -BoardPressPivot.Value;
    BoardPressPivot.Terminus = -BoardPressPivot.Terminus;
    verifyRailslideModeDEBUG();
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", checkAirMotion__18cBoardPressControl);
#ifdef SKIP_ASM
// In the air the press turns into an air pivot: once the pivot animation has (nearly) finished, the press and
// pivot points are awarded and the rider goes back to the air control. The raw animation IDs have no PSP name.
bool cBoardPressControl::checkAirMotion()
{
    int motionState = getMotionState();
    if (motionState != 1) {
        return false;
    }
    if (RailslideMode != 0) {
        RailslideMode = 0;
        verifyRailslideModeDEBUG();
    }
    int anim = RiderAnim->getCurrentAnimID(static_cast<tAIAnimSequencerID>(2));
    if (State == 2) {
        bool done = false;
        if (anim == 0x25 || anim == 0x26) {
            {
                cRider* rider = this;
                rider->BoardPressPivot.Terminus = 0.0f;
                rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
            }
            done = EA::Math::fAbs(BoardPressPivot.Value) <= 0.15f;
        } else if (anim == 0x1D || anim == 0x1E) {
            if (BoardPressPivot.Value < 0.0f) {
                cRider* rider = this;
                rider->BoardPressPivot.Terminus = -1.0f;
                rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
            } else {
                cRider* rider = this;
                rider->BoardPressPivot.Terminus = 1.0f;
                rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
            }
            done = 0.85f <= EA::Math::fAbs(BoardPressPivot.Value);
        }
        if (!done) {
            return true;
        }
        flagEventBoostPowerUp(RiderMetrix->evPressPivot(PressMode), 1);
        flagEventBoostPowerUp(RiderMetrix->evPressEnd(), 1);
        RiderAnim->play(static_cast<tAIAnimID>(0x11F), false, -1.0f);
        setControlState(static_cast<eControlState>(5));
        return true;
    }
    if (anim == 0x25 || anim == 0x26 || anim == 0x1D || anim == 0x1E) {
        State = 2;
    } else {
        if (PressMode == kPM_Nose) {
            RiderAnim->play(static_cast<tAIAnimID>(0x1B), false, -1.0f);
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(0x23), false, -1.0f);
        }
        setControlState(static_cast<eControlState>(5));
    }
    return true;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", handleIntoState__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
// Pushes the press into the board, or backs out if the stick is let go. The raw animation IDs have no PSP name.
void cBoardPressControl::handleIntoState(const tBoardPressCmd& cmd)
{
    float press = cmd.getBoardPress();
    float pivot = cmd.getBoardPivot();

    if (press == 0.0f && EA::Math::fAbs(pivot) < 0.5f) {
        {
            cRider* rider = this;
            rider->BoardPressInto.Rate = 2.0f * rider->TimeWarp * (1.0f / 60.0f);
            rider->BoardPressInto.Terminus = 0.0f;
        }
        State = 3; // kBP_Exit
        if (PressMode == kPM_Tail) {
            RiderAnim->play(static_cast<tAIAnimID>(0x21), false, -1.0f);
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(0x19), false, -1.0f);
        }
    } else {
        {
            cRider* rider = this;
            rider->BoardPressBal.Rate = rider->TimeWarp * (1.0f / 60.0f);
            rider->BoardPressBal.Terminus = 0.5f;
        }
        {
            cRider* rider = this;
            rider->BoardPressInto.Rate = 2.0f * rider->TimeWarp * (1.0f / 60.0f);
            rider->BoardPressInto.Terminus = 1.0f;
        }
        if (BoardPressInto.Value == 1.0f) {
            flagEventBoostPowerUp(RiderMetrix->evPressStart(PressMode), 1);
            State = 1; // kBP_Balance
            if (PressMode == kPM_Tail) {
                RiderAnim->play(static_cast<tAIAnimID>(0x24), false, -1.0f);
                cRider* rider = this;
                rider->BoardPressPivot.Terminus = 1.0f;
                rider->BoardPressPivot.Value = 1.0f;
                rider->BoardPressPivot.Rate = 0.0f;
            } else {
                RiderAnim->play(static_cast<tAIAnimID>(0x1C), false, -1.0f);
                cRider* rider = this;
                rider->BoardPressPivot.Terminus = 0.0f;
                rider->BoardPressPivot.Value = 0.0f;
                rider->BoardPressPivot.Rate = 0.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", handleBalanceState__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
void cBoardPressControl::handleBalanceState(const tBoardPressCmd& cmd)
{
    if (checkForFakie() || checkForOllie(cmd) || checkForPivot(cmd) || checkForWipeout(cmd)) {
        return;
    }
    if (checkForExit(cmd)) {
        {
            cRider* rider = this;
            rider->BoardPressInto.Rate = 2.0f * rider->TimeWarp * (1.0f / 60.0f);
            rider->BoardPressInto.Terminus = 0.0f;
        }
        if (PressMode == kPM_Tail) {
            RiderAnim->play(static_cast<tAIAnimID>(0x21), false, -1.0f);
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(0x19), false, -1.0f);
        }
        State = 3; // kBP_Exit
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", handleIntoAirState__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
void cBoardPressControl::handleIntoAirState(const tBoardPressCmd& cmd)
{
    State = 1;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", handleExitState__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
// While the press is backing out, pushing the stick hard the same way again goes back into it. Otherwise the
// press ends, returning to the rail or to normal control. The raw animation IDs have no PSP name.
void cBoardPressControl::handleExitState(const tBoardPressCmd& cmd)
{
    tAIAnimID anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
    if ((anim == 0x21 || anim == 0x19) && BoardPressInto.Value > 0.0f) {
        float press = cmd.getBoardPress();
        if ((press < -0.5f && anim == 0x21) || (press > 0.5f && anim == 0x19)) {
            if (press < 0.0f) {
                RiderAnim->play(static_cast<tAIAnimID>(0x20), false, -1.0f);
                PressMode = kPM_Tail;
            } else {
                RiderAnim->play(static_cast<tAIAnimID>(0x18), false, -1.0f);
                PressMode = kPM_Nose;
            }
            {
                cRider* rider = this;
                rider->BoardPressInto.Rate = 2.0f * rider->TimeWarp * (1.0f / 60.0f);
                rider->BoardPressInto.Terminus = 1.0f;
            }
            State = 0; // kBP_Into
        }
    } else {
        if (PressMode == kPM_Nose || PressMode == kPM_Tail) {
            flagEventBoostPowerUp(RiderMetrix->evPressEnd(), 1);
        }
        if (getMotionState() == MS_Railslide) {
            RiderHandler->playGainFocusAnim(false);
            setControlState(CS_Railslide);
        } else {
            undoRailslideModeOrientation();
            setControlState(CS_Cruise);
        }
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", checkForFakie__18cBoardPressControl);
#ifdef SKIP_ASM
// Swaps between the nose and tail press when the rider rides fakie. The raw animation IDs have no PSP name.
bool cBoardPressControl::checkForFakie()
{
    // The animation IDs have no PS2 names: 0x25 and 0x26, then 0x1D and 0x1E, are the two pivots; 0x1C and
    // 0x24 are what plays after them.
    tAIAnimID anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
    if (anim == 0x17 || anim == 0x1F) {
        return true;
    }
    if (anim == 0x25 || anim == 0x26 || anim == 0x1D || anim == 0x1E) {
        return false;
    }
    if (getMotionState() == MS_Ground && SpinAngVel == 0.0f && isChangeFakieGround()) {
        if (PressMode == kPM_Nose) {
            RiderAnim->play(static_cast<tAIAnimID>(0x17), false, -1.0f);
            PressMode = kPM_Tail;
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(0x1F), false, -1.0f);
            PressMode = kPM_Nose;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", checkForOllie__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
// Releasing the ollie button pops the rider into the air. The raw animation IDs have no PSP name.
bool cBoardPressControl::checkForOllie(const tBoardPressCmd& cmd)
{
    if (cmd.OllieHeld) {
        IsOllieHeld = true;
    }
    bool released = IsOllieHeld && !cmd.OllieHeld;
    cRider* rider = this;
    float pivot = EA::Math::fAbs(rider->BoardPressPivot.Value);
    if (released) {
        blendOutOfPivot();
        if (pivot > 0.5f) {
            RiderAnim->play(static_cast<tAIAnimID>(0x23), false, -1.0f);
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(0x1B), false, -1.0f);
        }
        if (RailslideMode != kRSM_None) {
            RailslideMode = kRSM_None;
            verifyRailslideModeDEBUG();
        }
        applyJumpPop(1.0f);
        setMotionState(MS_Air);
        setControlState(CS_Spin);
        gSSXAudio->Lift(this);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", checkForPivot__18cBoardPressControlRC14tBoardPressCmd);

INCLUDE_ASM("ai/control/boardpresscontrol", checkForWipeout__18cBoardPressControlRC14tBoardPressCmd);

INCLUDE_ASM("ai/control/boardpresscontrol", checkForExit__18cBoardPressControlRC14tBoardPressCmd);
#ifdef SKIP_ASM
// Ends the press once the stick has been let go long enough, or pushed the other way.
bool cBoardPressControl::checkForExit(const tBoardPressCmd& cmd)
{
    float press = cmd.getBoardPress();
    float pivot = cmd.getBoardPivot();

    if (press == 0.0f && EA::Math::fAbs(pivot) < 0.5f) {
        PressTimer += TimeWarp * (1.0f / 60.0f);
    } else {
        PressTimer = 0.0f;
    }

    if (PressTimer > 0.5f || (PressMode == kPM_Tail && press > 0.8f)
        || (PressMode == kPM_Nose && press < -0.8f)) {
        cRider* rider = this;
        rider->BoardPressBal.Rate = 2.0f * rider->TimeWarp * (1.0f / 60.0f);
        rider->BoardPressBal.Terminus = 0.0f;
        if (BoardPressBal.Value < 0.5f) {
            return true;
        }
    }
    if (BoardPressBal.Value == 0.0f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", forceExit__18cBoardPressControl);
#ifdef SKIP_ASM
void cBoardPressControl::forceExit()
{
    autoCompletePivot();
    blendOutOfPivot();
    cRider* rider = this;
    if (rider->PressMode == kPM_Nose || rider->PressMode == kPM_Tail) {
        flagEventBoostPowerUp(rider->RiderMetrix->evPressEnd(), 1);
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", autoCompletePivot__18cBoardPressControl);
#ifdef SKIP_ASM
void cBoardPressControl::autoCompletePivot()
{
    cRider* rider = this;
    if (rider->BoardPressPivot.Value < -0.5f) {
        rider->BoardPressPivot.Terminus = -1.0f;
        rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
    } else if (rider->BoardPressPivot.Value > 0.5f) {
        rider->BoardPressPivot.Terminus = 1.0f;
        rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
    } else {
        rider->BoardPressPivot.Terminus = 0.0f;
        rider->BoardPressPivot.Rate = rider->TimeWarp * (1.5f * (1.0f / 60.0f));
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", blendOutOfPivot__18cBoardPressControl);
#ifdef SKIP_ASM
// Finishes whichever pivot is playing: less than half way it goes back, otherwise it completes (turning
// the rider round for the other direction).
void cBoardPressControl::blendOutOfPivot()
{
    // The animation IDs have no PS2 names: 0x25 and 0x26, then 0x1D and 0x1E, are the two pivots; 0x1C and
    // 0x24 are what plays after them.
    tAIAnimID anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
    if (anim == 0x25 || anim == 0x26) {
        if (EA::Math::fAbs(BoardPressPivot.Value) <= 0.5f) {
            flagEventBoostPowerUp(RiderMetrix->evPressPivot(PressMode), 1);
            RiderAnim->play(static_cast<tAIAnimID>(0x1C), false, -1.0f);
            PressMode = kPM_Nose;
        } else {
            changeFakieBoardPress();
            RiderAnim->play(static_cast<tAIAnimID>(0x24), false, -1.0f);
        }
    } else if (anim == 0x1D || anim == 0x1E) {
        if (EA::Math::fAbs(BoardPressPivot.Value) >= 0.5f) {
            flagEventBoostPowerUp(RiderMetrix->evPressPivot(PressMode), 1);
            RiderAnim->play(static_cast<tAIAnimID>(0x24), false, -1.0f);
            PressMode = kPM_Tail;
        } else {
            changeFakieBoardPress();
            RiderAnim->play(static_cast<tAIAnimID>(0x1C), false, -1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/control/boardpresscontrol", func_00131598);

INCLUDE_ASM("ai/control/boardpresscontrol", func_001315D0);
