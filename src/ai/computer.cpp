#include "common.h"
#include "math.h"
#include "realmem.h"
#include "replay/replaycache.h"
#include "ai/ridermetrix.h"
#include "ai/computer.h"
#include "ai/control/boardpresscontrol.h"
#include "eamath.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "be/beintaggression.h"
#include "be/berules.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "path/basepath.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "replay/frameptr.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/beintstat.h"
#include "be/beintreward.h"
#include "be/beintbagt.h"
#include "ai/rideranim.h"
#include "ai/airpredictor.h"
#include "main/gamemodeman.h"
#include "replay/replay.h"
#include "ai/control/gatecontrol.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/control/railslidecontrol.h"
#include "ai/control/prewindcontrol.h"
#include "ai/control/spincontrol.h"

INCLUDE_ASM("ai/computer", __9cComputerib);
#ifdef SKIP_ASM
cComputer::cComputer(bool isActor)
{
    if (isActor) {
        Actor = true;
    }
    Init();
}
#endif

INCLUDE_ASM("ai/computer", Init__9cComputer);
#ifdef SKIP_ASM
void cComputer::Init()
{
    mGrabID = -1;
    mIsSpinTrick = false;
    mIsGonnaMessUp = false;
    mIsNaturalAir = false;
    mToRail = false;
    mIsUber = false;
    mIsTweak = false;
    mToPipe = false;
    mHoldToLandTime = 0.0f;
    mSpinAxis = 0.0f;
    mFlipAxis = 0.0f;
    mGrabStartTime = 0.0f;
    mGrabEndTime = 0.0f;
    mDesiredSpeed = 0.0f;
    mWanderTime = 0;
    mBadHeadingTime = 0;
    mCruiseLogicID = 0;
    mBlockTimer = 0.0f;
    mShouldIBlock = false;
    mStartJumpPos = t4Vector::Origin;
    mEndJumpPos = t4Vector::Origin;
    mBoardPressTimer = 0;
    initRiderDifficulty();
    mAccuracy = 1.0f;
    mTargetID = -1;
    setCruiseLogic(1);
    MEM_fill(GrabHistoryCounter, 0, sizeof(GrabHistoryCounter));
    MEM_fill(UberHistoryCounter, 0, sizeof(UberHistoryCounter));
    MEM_fill(TweakHistoryCounter, 0, sizeof(TweakHistoryCounter));
    resetCounters();
}
#endif

INCLUDE_ASM("ai/computer", func_00108F88__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_00108F88()
{
    Init();
}
#endif

INCLUDE_ASM("ai/computer", func_00108FA8);

INCLUDE_ASM("ai/computer", getControlCmd__9cComputerR11tControlCmd);
#ifdef SKIP_ASM
// The AI's stand-in for reading a pad: builds the command for the current control state.
void cComputer::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, sizeof(tControlCmd));
    updateTimeWarp(setupWarp());
    int state = getControlState();
    switch (state) {
    case CS_Cruise:
        getCruiseCmd(cmd.CruiseCmd);
        break;
    case CS_Prewind:
        getPrewindCmd(reinterpret_cast<tPrewindCmd&>(cmd));
        break;
    case CS_Gate:
        getGateCmd(reinterpret_cast<tGateCmd&>(cmd));
        break;
    case CS_NaturalAir:
        getNaturalAirCmd(reinterpret_cast<tNaturalAirCmd&>(cmd));
        break;
    case CS_Railslide:
        getRailslideCmd(reinterpret_cast<tRailslideCmd&>(cmd));
        break;
    case CS_Spin:
        getSpinCmd(reinterpret_cast<tSpinCmd&>(cmd));
        break;
    case CS_Wipeout:
        getWipeoutCmd(reinterpret_cast<tWipeoutCmd&>(cmd));
        break;
    case CS_BoardPress:
        getBoardPressCmd(reinterpret_cast<tBoardPressCmd&>(cmd));
        break;
    case CS_Bump:
    case CS_Reset:
    case CS_FinishLine:
    case CS_Handplant:
    case CS_UberGrind:
    case CS_Void:
        break;
    }
    if (state != CS_Spin) {
        mGrabEndTime = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/computer", writeToReplayFrame__9cComputerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cComputer::writeToReplayFrame(cReplayFramePtr* frame)
{
    cRiderHandler::writeToReplayFrame(frame);
    cComputerState* state = this;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cComputerState));
}
#endif

INCLUDE_ASM("ai/computer", readFromReplayFrame__9cComputerP15cReplayFramePtr);
#ifdef SKIP_ASM
void cComputer::readFromReplayFrame(cReplayFramePtr* frame)
{
    cRiderHandler::readFromReplayFrame(frame);
    cComputerState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cComputerState));
    setCruiseLogic(mCruiseLogicID);
}
#endif

INCLUDE_ASM("ai/computer", getCruiseCmd__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// A punch or a block comes from the attack buttons; blocking holds both.
void cComputer::getCruiseCmd(tCruiseCmd& cmd)
{
    cmd.Reset = checkForReset();
    mToRail = false;
    bool right;
    if (checkForPunching(right)) {
        if (right) {
            cmd.AttackRight = 1;
        } else {
            cmd.AttackLeft = 1;
        }
    } else if (checkForBlock()) {
        cmd.AttackRight = 1;
        cmd.AttackLeft = 1;
    }
    (this->*cruiseLogic)(cmd);
}
#endif

INCLUDE_ASM("ai/computer", getPrewindCmd__9cComputerR11tPrewindCmd);
#ifdef SKIP_ASM
// Holds jump until the take-off point (the end of the pipe jump, or a jump event just ahead) and steers
// towards the jump; boosts while under the desired speed.
void cComputer::getPrewindCmd(tPrewindCmd& cmd)
{
    cAIPath* path = getAIPath();
    tPathEventNode events[12];
    int count = path->getEventsInRange(Unknown4C0, Unknown4C4 + 50.0f, events, 12);
    int jump = -1;
    if (~Velocity < mDesiredSpeed - 5.0f * 27.77778f /* 5 km/h in cm/s */) {
        cmd.BoostHeld = 1;
    }
    if (mToPipe) {
        t4Vector jumpDir = mEndJumpPos - mStartJumpPos;
        t4Vector riderDir = Orientation.P - mStartJumpPos;
        if (~riderDir < ~jumpDir - 50.0f) {
            cmd.JumpHeld = 1;
        }
        return;
    }
    for (int i = 0; i < count; i++) {
        if (events[i].Type == PE_Jump) {
            jump = i;
            cmd.JumpHeld = 1;
            break;
        }
    }
    if (jump != -1) {
        t4Vector offset = PathPos - Orientation.P;
        offset = offset * 0.5f;
        t4Vector target = path->getPathPos(events[jump].ParamEnd, 0);
        cmd.setPrewindTurn(calcTurn(target - offset));
    }
    cmd.setPrewindSpin(mSpinAxis);
    cmd.setPrewindFlip(mFlipAxis);
}
#endif

INCLUDE_ASM("ai/computer", getBoardPressCmd__9cComputerR14tBoardPressCmd);
#ifdef SKIP_ASM
// Steers towards the target; on a board press event it also leans into the press.
void cComputer::getBoardPressCmd(tBoardPressCmd& cmd)
{
    bool backwards;
    bool isBoardPress = checkForBoardPress(backwards);
    float press = 1.0f;
    if (backwards) {
        press = -1.0f;
    }
    cmd.setCruiseTurn(calcTurn(calculateTargetPos()));
    if (isBoardPress) {
        cmd.setBoardPress(press);
        t4Vector side = Transform.getXAxis();
        float balance = bracket(-1.0f, side.z * 2.0f, 1.0f);
        if (EA::Math::fAbs(balance) > 0.1f) {
            cmd.setRailBalance(balance);
        }
    } else {
        cmd.setBoardPress(0.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", getRailslideCmd__9cComputerR13tRailslideCmd);
#ifdef SKIP_ASM
// Jumps off the rail at a jump event; otherwise balances, spins and boosts up to the speed zone's speed.
void cComputer::getRailslideCmd(tRailslideCmd& cmd)
{
    bool inRange;
    bool flag3;
    bool flag2;
    bool flag1;
    bool flag0;
    bool isJump = checkForJumpEvent(mDesiredSpeed, inRange, flag3, flag2, flag1, flag0);
    mToRail = flag2;
    cmd.UberGrindID = -1;
    if (isJump && inRange) {
        cmd.JumpPressed = 1;
        cmd.JumpHeld = 1;
        setupPrewindState(flag1, flag0, flag2, flag3);
        return;
    }
    t4Vector side = Transform.getXAxis();
    float balance = bracket(-1.0f, side.z * 2.0f, 1.0f);
    if (EA::Math::fAbs(balance) > 0.1f) {
        cmd.RailBalance = static_cast<int>(balance * 31.0f);
    }
    if (static_cast<unsigned int>(RailslideMode - kRSM_FS) >= 2
        && RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(2)) != 14) {
        float spin = -1.0f;
        if (mSpinAxis < 0.0f) {
            spin = 1.0f;
        }
        cmd.RailSpin = static_cast<int>(spin * 31.0f);
    }
    bool inZone;
    bool isZone = checkForSpeedZone(mDesiredSpeed, inZone);
    float speed = ~Velocity;
    if (isZone && inZone && speed < mDesiredSpeed - 5.0f * 27.77778f /* 5 km/h in cm/s */) {
        cmd.BoostHeld = 1;
    }
}
#endif

INCLUDE_ASM("ai/computer", setupEndSpin__9cComputerf);
#ifdef SKIP_ASM
// Stops spinning and flipping when there is too little air time left to finish the rotation.
void cComputer::setupEndSpin(float airTime)
{
    float spinSec;
    float nextSpinSec;
    float flipSec;
    float nextFlipSec;
    RiderHandler->predictSpinSec(spinSec, nextSpinSec);
    RiderHandler->predictFlipSec(flipSec, nextFlipSec);

    if (isAboutToRail(airTime)) {
        mFlipAxis = 0.0f;
        mSpinAxis = 0.0f;
    } else if (mIsSpinTrick) {
        if (mSpinAxis != 0.0f) {
            if (airTime + 0.1f < spinSec) {
                mSpinAxis = 0.0f;
            } else if (airTime + 0.1f < nextSpinSec && spinSec - 0.4f < 0.0f) {
                mSpinAxis = 0.0f;
            }
        }
        if (mFlipAxis != 0.0f) {
            if (airTime + 0.1f < flipSec) {
                mSpinAxis = mFlipAxis = 0.0f;
            } else if (airTime + 0.1f < nextFlipSec && flipSec - 0.4f < 0.0f) {
                mSpinAxis = mFlipAxis = 0.0f;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", getSpinCmd__9cComputerR8tSpinCmd);
#ifdef SKIP_ASM
// Picks, holds and drops the grab over the jump and steers the spin and flip; resets a rider that has been
// headed for a very long fall for 31 frames.
void cComputer::getSpinCmd(tSpinCmd& cmd)
{
    cAirPredictor* predictor = AirPredictor;
    float airTime;
    if (predictor->isSimDone()) {
        airTime = predictor->getAirTimeLeft();
        if (airTime > 15.0f) {
            Unknown484++;
        } else {
            Unknown484 = 0;
        }
    } else {
        airTime = 100.0f;
        Unknown484 = 0;
    }
    if (Unknown484 >= 31) {
        Unknown484 = 0;
        cmd.Reset = 1;
        return;
    }
    if (!mIsGonnaMessUp) {
        setupEndSpin(airTime);
        if (mGrabEndTime <= 0.0f) {
            mGrabEndTime = 15.0f;
        }
        if (mIsNaturalAir) {
            mGrabEndTime = airTime;
            mIsNaturalAir = false;
        } else if (mGrabID == -1 && airTime > 0.5f && airTime < mGrabEndTime
                   && RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(2)) != 20) {
            mGrabID = chooseGrabMain(airTime);
        } else if (isAboutToRail(airTime)) {
            mIsTweak = false;
            mGrabID = -1;
        } else if (airTime <= mHoldToLandTime + 0.3f || (mGrabStartTime - airTime > 2.0f && !mIsUber)) {
            mIsTweak = false;
            mGrabID = -1;
            mIsUber = false;
        }
    } else if (mFlipAxis == 0.0f && mGrabID == -1) {
        mGrabID = AIrand() % 15;
        if (AIrand() & 1) {
            mIsTweak = true;
        }
    }
    cmd.setSpinAdjust(mSpinAxis);
    cmd.setFlipAdjust(mFlipAxis);
    cmd.GrabID = mGrabID;
    if (mIsUber) {
        cmd.Tweak = 1;
    } else if (mIsTweak) {
        cmd.Tweak = 1;
    } else {
        cmd.Tweak = 0;
    }
    if (mToRail == true) {
        cmd.setAirAdjRotLR(-1.0f);
    }
    if (mGrabID == -1 && mSpinAxis == 0.0f && mFlipAxis == 0.0f) {
        // empty in retail too (a compiled-out check)
    }
}
#endif

INCLUDE_ASM("ai/computer", getNaturalAirCmd__9cComputerR14tNaturalAirCmd);
#ifdef SKIP_ASM
// With enough air time left it spins and flips; right before landing it steers at the target instead.
void cComputer::getNaturalAirCmd(tNaturalAirCmd& cmd)
{
    cAirPredictor* airPredictor = AirPredictor;
    float airTime = airPredictor->isSimDone() ? airPredictor->getAirTimeLeft() : 0.0f;
    mIsSpinTrick = false;
    mIsGonnaMessUp = false;
    mIsNaturalAir = true;
    mToRail = false;
    mGrabID = -1;
    if (airTime > 1.0f) {
        mIsSpinTrick = true;
        mSpinAxis = 1.0f;
        if (AIrand() & 1) {
            mSpinAxis = -mSpinAxis;
        }
    } else {
        mSpinAxis = 0.0f;
    }
    if (airTime > 3.0f) {
        mIsSpinTrick = true;
        mFlipAxis = 1.0f;
        if (AIrand() & 1) {
            mFlipAxis = -mFlipAxis;
        }
    } else {
        mFlipAxis = 0.0f;
    }
    if (airTime < 0.5f && mFlipAxis == 0.0f && mSpinAxis == 0.0f) {
        cmd.setCruiseTurn(-calcTurn(calculateTargetPos()));
        mGrabID = -1;
    }
    cmd.GrabID = mGrabID;
}
#endif

INCLUDE_ASM("ai/computer", getWipeoutCmd__9cComputerR11tWipeoutCmd);
#ifdef SKIP_ASM
void cComputer::getWipeoutCmd(tWipeoutCmd& cmd)
{
    cmd.Reset = checkForReset();
}
#endif

INCLUDE_ASM("ai/computer", getGateCmd__9cComputerR8tGateCmd);
#ifdef SKIP_ASM
// At the start gate the first riders launch on time; otherwise the computer rocks by a random amount.
void cComputer::getGateCmd(tGateCmd& cmd)
{
    float ticksLeft = 180.0f - AITick();
    float launchTick = 33.0f;
    launchTick -= (getAIIndex() - 1) * 10;
    if (ticksLeft < launchTick && getAIIndex() < 4) {
        cmd.Anticipate = 31;
    } else if (ticksLeft < 72.0f && getAIIndex() < 3) {
        cmd.Anticipate = -31;
    } else {
        if (AITick() % 20 == 0) {
            mDesiredSpeed = AIrand() * 0.01f;
            if ((AIrand() & 1) == 0) {
                mDesiredSpeed = -mDesiredSpeed;
            }
        }
        cmd.Anticipate = static_cast<int>(mDesiredSpeed * 31.0f);
    }
}
#endif

INCLUDE_ASM("ai/computer", checkForJumpEvent__9cComputerRfRbN42);
#ifdef SKIP_ASM
// Unpacks a jump event's argument: the speed to take the jump at and four flags.
static inline void decodePathJump(int arg, float& speed, bool& flag3, bool& flag2, bool& flag1, bool& flag0)
{
    speed = (arg >> 4) * 27.77778f; // km/h to cm/s (retail 0x41DE38E5)
    flag3 = (arg >> 3) & 1;
    flag2 = (arg >> 2) & 1;
    flag1 = (arg >> 1) & 1;
    flag0 = arg & 1;
}

// Looks for a jump event within 300 of the rider's path position and sets up the jump from it.
bool cComputer::checkForJumpEvent(float& speed, bool& inRange, bool& flag3, bool& flag2, bool& flag1, bool& flag0)
{
    tPathEventNode events[12];
    cAIPath* path = AIPath;
    int numEvents = path->getEventsInRange(Unknown4C0, Unknown4C4 + 300.0f, events, 12);

    for (int i = 0; i < numEvents; i++) {
        if (events[i].Type == PE_Jump) {
            decodePathJump(events[i].Arg, speed, flag3, flag2, flag1, flag0);
            inRange = events[i].ParamStart <= Unknown4C4;
            mStartJumpPos = path->getPathPos(events[i].ParamStart, 0);
            mEndJumpPos = path->getPathPos(events[i].ParamEnd, 0);
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForSpeedZone__9cComputerRfRb);
#ifdef SKIP_ASM
// A speed zone event's argument is its speed in km/h (inline on the PS2).
static inline void decodePathSpeed(int arg, float& speed)
{
    speed = arg * 27.77778f; // cm/s per km/h, one bit above 100/3.6
}

// Looks 600 cm ahead on the AI path for a speed zone; inZone is set once the rider has reached it.
bool cComputer::checkForSpeedZone(float& speed, bool& inZone)
{
    tPathEventNode events[12];
    int count = getAIPath()->getEventsInRange(Unknown4C0, Unknown4C4 + 600.0f, events, 12);
    for (int i = 0; i < count; i++) {
        if (events[i].Type == PE_SpeedZone) {
            decodePathSpeed(events[i].Arg, speed);
            inZone = events[i].ParamStart <= Unknown4C4;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForBoardPress__9cComputerRb);
#ifdef SKIP_ASM
// Looks ahead on the AI path for a board press event; press is set from its argument.
bool cComputer::checkForBoardPress(bool& press)
{
    tPathEventNode events[12];
    int count = getAIPath()->getEventsInRange(Unknown4C0, Unknown4C4 + 50.0f, events, 12);
    press = false;
    for (int i = 0; i < count; i++) {
        if (events[i].Type == PE_BoardPress) {
            press = events[i].Arg > 0;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", func_0010BC98__9cComputer);
#ifdef SKIP_ASM
// Whether a rail slide event lies on the path ahead.
bool cComputer::func_0010BC98()
{
    tPathEventNode events[12];
    int count = getAIPath()->getEventsInRange(Unknown4C0, Unknown4C4, events, 12);
    for (int i = 0; i < count; i++) {
        if (events[i].Type == PE_Railslide) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForTargets__9cComputerRb);
#ifdef SKIP_ASM
// Drops the target when it is far away or the rider has wandered off the path; otherwise, every 12th tick near
// the path, targets the closest rider within 700 in front of it (or beside it, for a rider to attack).
bool cComputer::checkForTargets(bool& attack)
{
    if (mTargetID >= 0) {
        if (Opponents[mTargetID].XYDist > 700.0f * 1.5f || PathDistXY > 600.0f) {
            mTargetID = -1;
        }
    }
    if (mTargetID < 0 && PathDistXY < 600.0f * 0.9f && AITick() % 12 == 0) {
        float bestScore = 10000000000.0f;
        for (int i = 0; i < 6; i++) {
            if (!Opponents[i].IsValid) {
                continue;
            }
            float score = Opponents[i].XYDist;
            if (score > 700.0f) {
                continue;
            }
            bool shouldAttack = checkForAttack(i);
            float heading = EA::Math::fATan2(getFront().y, getFront().x); // the inlined cRider::getHeading
            float cosDiff = EA::Math::fCos(minradian(Opponents[i].Theta - heading));
            if (shouldAttack) {
                score *= EA::Math::fAbs(cosDiff) + 1.0f;
            } else {
                score *= 1.0f - cosDiff;
            }
            if (score <= bestScore) {
                mTargetID = i;
                bestScore = score;
                attack = shouldAttack;
            }
        }
    }
    return mTargetID >= 0;
}
#endif

INCLUDE_ASM("ai/computer", setupPrewindState__9cComputerbN31);
#ifdef SKIP_ASM
// Sets up the trick the computer winds up for before a jump.
void cComputer::setupPrewindState(bool spin, bool flip, bool toRail, bool toPipe)
{
    mGrabID = -1;
    bool& isSpinTrick = mIsSpinTrick; // retail takes the address first
    isSpinTrick = spin || flip;
    mIsGonnaMessUp = shouldRiderWipeout();
    mIsNaturalAir = false;
    mToRail = toRail;
    mToPipe = toPipe;

    if (mIsSpinTrick) {
        mSpinAxis = spin ? 1.0f : 0.0f;
        mFlipAxis = flip ? 1.0f : 0.0f;
        // Either direction, at random.
        if (AIrand() & 1) {
            mSpinAxis = -mSpinAxis;
        }
        if (AIrand() & 1) {
            mFlipAxis = -mFlipAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", setupCrouch__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// As setupRecklessCrouch, but without boost, and riders below difficulty 20 don't crouch.
void cComputer::setupCrouch(tCruiseCmd& cmd)
{
    float crouch = 0.97f;
    if (~Velocity < 833.33344f) {
        crouch = 1.0f;
    }
    if (mRiderDifficulty < 20.0f) {
        crouch = 0.0f;
    }
    cmd.setCruiseCrouch(crouch);
}
#endif

INCLUDE_ASM("ai/computer", setupRecklessCrouch__9cComputerR10tCruiseCmd);
#ifdef SKIP_ASM
// Crouches (fully when slow) with boost held.
void cComputer::setupRecklessCrouch(tCruiseCmd& cmd)
{
    float crouch = 0.97f;
    if (~Velocity < 833.33344f) {
        crouch = 1.0f;
    }
    cmd.setCruiseCrouch(crouch);
    cmd.BoostPressed = 1;
    cmd.BoostHeld = 1;
}
#endif

INCLUDE_ASM("ai/computer", shouldRiderWipeout__9cComputer);
#ifdef SKIP_ASM
// The higher the trick difficulty, the rarer a wipeout.
bool cComputer::shouldRiderWipeout()
{
    return mTrickDifficulty * 100.0f <= AIrand() % 100;
}
#endif

INCLUDE_ASM("ai/computer", shouldRiderUber__9cComputer);
#ifdef SKIP_ASM
// With uber grabs allowed (and not at location 14), the trick difficulty is the chance of one.
bool cComputer::shouldRiderUber()
{
    if (!isUberGrabAllowed()) {
        return false;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getLocationID() == 14) {
        return false;
    }
    unsigned int roll = AIrand();
    float chance = mTrickDifficulty * 100.0f;
    return roll % 100 < chance;
}
#endif

INCLUDE_ASM("ai/computer", shouldRiderTweak__9cComputer);
#ifdef SKIP_ASM
// Tweaks with a 30% to 100% chance, rising with the trick difficulty.
bool cComputer::shouldRiderTweak()
{
    unsigned int roll = AIrand();
    float chance = mTrickDifficulty * 70.0f + 30.0f;
    return roll % 100 < chance;
}
#endif

INCLUDE_ASM("ai/computer", shouldRiderGrab__9cComputer);
#ifdef SKIP_ASM
// Grabs with a 60% to 100% chance, rising with the trick difficulty.
bool cComputer::shouldRiderGrab()
{
    unsigned int roll = AIrand();
    float chance = mTrickDifficulty * 40.0f + 60.0f;
    return roll % 100 < chance;
}
#endif

INCLUDE_ASM("ai/computer", updateRiderPathDifficulty__9cComputerii);
#ifdef SKIP_ASM
// A path difficulty from two small codes whose meaning isn't known yet (level 1-5, index 1, 2 or other).
int cComputer::updateRiderPathDifficulty(int level, int index)
{
    switch (level) {
    case 1:
        if (index == 1) {
            return 1;
        } else if (index == 2) {
            return 1;
        }
        return 2;
    case 2:
        if (index == 1) {
            return 1;
        } else if (index == 2) {
            return 1;
        }
        return 2;
    case 3:
        if (index == 1) {
            return 0;
        } else if (index == 2) {
            return 1;
        }
        return 1;
    case 4:
        if (index == 1) {
            return 0;
        } else if (index == 2) {
            return 0;
        }
        return 1;
    case 5:
        if (index == 1) {
            return 0;
        } else if (index == 2) {
            return 0;
        }
        return 0;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("ai/computer", setIndividualRiderDifficulty__9cComputeri18eBEDifficultyLevel);
#ifdef SKIP_ASM
// A rider's tuning for its level (1 to 5). Difficulties 0 and 2 then replace the skill values and the top
// catch-up distance. The trick difficulty is written as a percentage.
void cComputer::setIndividualRiderDifficulty(int level, eBEDifficultyLevel difficulty)
{
    switch (level) {
    case 1:
        mRiderDifficulty = 100.0f;
        mTrickDifficulty = 86.9153976f;
        LoCheckOffset = -49670.1406f;
        HiCheckOffset = 47500.0f;
        mGlueStrengthLevel = 0;
        break;
    case 2:
        mRiderDifficulty = 80.3891449f;
        mTrickDifficulty = 79.5998383f;
        LoCheckOffset = -70000.0f;
        HiCheckOffset = 45000.0f;
        mGlueStrengthLevel = 1;
        break;
    case 3:
        mRiderDifficulty = 51.007576f;
        mTrickDifficulty = 68.9012375f;
        LoCheckOffset = -81571.1797f;
        HiCheckOffset = 40000.0f;
        mGlueStrengthLevel = 1;
        break;
    case 4:
        mRiderDifficulty = 46.6018982f;
        mTrickDifficulty = 56.8430748f;
        LoCheckOffset = -80321.1797f;
        HiCheckOffset = 37500.0f;
        mGlueStrengthLevel = 1;
        break;
    case 5:
        mRiderDifficulty = 14.000701f;
        mTrickDifficulty = 42.4410439f;
        LoCheckOffset = -92500.0f;
        HiCheckOffset = 32500.0f;
        mGlueStrengthLevel = 1;
        break;
    }
    if (difficulty == 0) {
        switch (level) {
        case 1:
            mRiderDifficulty = 100.0f;
            mTrickDifficulty = 83.8930817f;
            HiCheckOffset = 45000.0f;
            break;
        case 2:
            mRiderDifficulty = 55.8049736f;
            mTrickDifficulty = 64.6436768f;
            HiCheckOffset = 42500.0f;
            break;
        case 3:
            mRiderDifficulty = 40.2501869f;
            mTrickDifficulty = 60.0044975f;
            HiCheckOffset = 37500.0f;
            break;
        case 4:
            mRiderDifficulty = 15.5423021f;
            mTrickDifficulty = 52.0049553f;
            HiCheckOffset = 32500.0f;
            break;
        case 5:
            mRiderDifficulty = 7.95483208f;
            mTrickDifficulty = 35.0202637f;
            HiCheckOffset = 30000.0f;
            break;
        }
    } else if (difficulty == 2) {
        switch (level) {
        case 1:
            mRiderDifficulty = 100.0f;
            mTrickDifficulty = 100.0f;
            HiCheckOffset = 50000.0f;
            break;
        case 2:
            mRiderDifficulty = 84.9981003f;
            mTrickDifficulty = 82.6824875f;
            HiCheckOffset = 47500.0f;
            break;
        case 3:
            mRiderDifficulty = 74.9987259f;
            mTrickDifficulty = 70.8223801f;
            HiCheckOffset = 40000.0f;
            break;
        case 4:
            mRiderDifficulty = 54.9958344f;
            mTrickDifficulty = 59.9440651f;
            HiCheckOffset = 37500.0f;
            break;
        case 5:
            mRiderDifficulty = 29.9814339f;
            mTrickDifficulty = 46.9987717f;
            HiCheckOffset = 32500.0f;
            break;
        }
    }
    mTrickDifficulty *= 0.01f;
}
#endif

INCLUDE_ASM("ai/computer", updateRiderDifficulty__9cComputer);
#ifdef SKIP_ASM
// Sets the difficulty for the race from the rider's AI index and the heat; the super AI rule maxes it out,
// otherwise some locations raise the trick difficulty.
void cComputer::updateRiderDifficulty()
{
    int heat = SSXApp->getGameManager()->iHeatNum;
    int level = getAIIndex();
    if (level < 0) {
        level = 1;
    }
    mPathDifficulty = updateRiderPathDifficulty(level, heat);
    if (level == 1 && heat == 3) {
        mShouldTakeShortcuts = true;
    } else {
        mShouldTakeShortcuts = false;
    }
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameMode() == kGAMEMODE_SLOPESTYLE || race->getGameMode() == kGAMEMODE_TIMECHALLENGE
        || race->getGameMode() == kGAMEMODE_FREERIDE) {
        mShouldBeRandom = true;
    } else {
        mShouldBeRandom = false;
    }
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    setIndividualRiderDifficulty(
        level, static_cast<eBEDifficultyLevel>(player->getDifficultyLevel(race->getGameMode() == kGAMEMODE_RACE)));
    race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGameEvent() == kGAMEEVENT_TIMETRIAL) {
        mPathDifficulty = 0;
    } else if (race->getGameEvent() == kGAMEEVENT_RIVALTIME) {
        mPathDifficulty = 2;
    }
    bool superAI = cBERules::mRules.MyRules.UnknownBits2;
    if (superAI) {
        mTrickDifficulty = 1.0f;
        mRiderDifficulty = 100.0f;
        mShouldTakeShortcuts = true;
        LoCheckOffset = -100.0f;
        HiCheckOffset = 100.0f;
        mGlueStrengthLevel = 2;
        if (level == 1 || level == 2) {
            mPathDifficulty = 2;
        } else {
            mPathDifficulty = 1;
        }
        return;
    }
    if (race->getLocationID() == 4) {
        mTrickDifficulty += mTrickDifficulty * 0.25f;
    } else if (race->getLocationID() == 2 || race->getLocationID() == 3) {
        mTrickDifficulty += mTrickDifficulty * 0.1f;
    }
    if (mTrickDifficulty > 1.0f) {
        mTrickDifficulty = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/computer", func_0010C9A8__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0010C9A8()
{
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getLocationPeak() == 2) {
        stat->setStatLevel(getAIIndex(), 7);
    } else if (race->getLocationPeak() == 1) {
        stat->setStatLevel(getAIIndex(), 4);
    } else {
        stat->setStatLevel(getAIIndex(), 1);
    }
}
#endif

INCLUDE_ASM("ai/computer", initRiderDifficulty__9cComputer);
#ifdef SKIP_ASM
void cComputer::initRiderDifficulty()
{
    updateRiderDifficulty();
}
#endif

INCLUDE_ASM("ai/computer", chooseGrabMain__9cComputerf);
#ifdef SKIP_ASM
int cComputer::chooseGrabMain(float airTime)
{
    int grab = -1;
    // 100 means there is no predicted landing.
    if (!isAboutToRail(airTime) && airTime > 0.75f && airTime != 100.0f) {
        if (shouldRiderUber()) {
            grab = chooseRandomUberGrab(airTime);
        }
        if (grab == -1) {
            if (shouldRiderTweak()) {
                grab = chooseRandomTweakGrab(airTime);
            }
            if (grab == -1) {
                if (shouldRiderGrab()) {
                    grab = chooseRandomGrab(airTime);
                }
            }
        }
    }
    return grab;
}
#endif

INCLUDE_ASM("ai/computer", chooseRandomGrab__9cComputerf);
#ifdef SKIP_ASM
// A random plain grab, if there is air time left to hold it; notes when to start and end it.
int cComputer::chooseRandomGrab(float airTime)
{
    mIsUber = false;
    mIsTweak = false;
    mGrabStartTime = airTime;

    int grab = AIrand() % 15;
    cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
    tAIAnimID anim = bagt->getGrabAnim(getAIIndex(), grab);
    float speed = getGrabAnimSpeedScale();
    float grabTime = RiderAnim->getAIAnimEventTime(anim, 2) / speed;
    float holdTime = RiderAnim->getAIAnimEventTime(anim, 1) / speed;

    if (airTime < grabTime) {
        return -1;
    }
    mGrabEndTime = airTime - grabTime;
    mHoldToLandTime = grabTime - holdTime;
    if (grab != -1 && grab < 15) {
        GrabHistoryCounter[grab]++;
    }
    return grab;
}
#endif

INCLUDE_ASM("ai/computer", chooseRandomTweakGrab__9cComputerf);
#ifdef SKIP_ASM
// The tweak used least that fits in the air time, or -1.
int cComputer::chooseRandomTweakGrab(float airTime)
{
    mIsUber = false;
    mGrabStartTime = airTime;
    int best = -1;
    int bestCount = 10000;
    cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
    float speed = getGrabAnimSpeedScale();
    for (int grab = 1; grab < 15; grab++) {
        tAIAnimID anim = bagt->getTweakAnim(getAIIndex(), grab);
        if (anim == static_cast<tAIAnimID>(0x1B6)) { // no tweak
            continue;
        }
        tAIAnimID uber = (UbersAllowed & 1)
            ? bagt->getUberAnim(getAIIndex(), grab, UberState >= eUS_SuperUberCapable)
            : static_cast<tAIAnimID>(0x1B6);
        if (UberStateSec > 0.0f && uber != static_cast<tAIAnimID>(0x1B6)) {
            continue;
        }
        tAIAnimID grabAnim = bagt->getGrabAnim(getAIIndex(), grab);
        float grabTime = RiderAnim->getAIAnimEventTime(grabAnim, 1) / speed;
        float holdTime = RiderAnim->getAIAnimEventTime(anim, 1) / speed;
        float animTime = RiderAnim->getAIAnimEventTime(anim, 2) / speed;
        if (animTime + grabTime < airTime && TweakHistoryCounter[grab] < bestCount) {
            mIsTweak = true;
            best = grab;
            mHoldToLandTime = animTime - holdTime;
            mGrabEndTime = airTime - (animTime + grabTime);
            bestCount = TweakHistoryCounter[grab];
        }
    }
    if (best != -1 && best < 15) {
        TweakHistoryCounter[best]++;
    }
    return best;
}
#endif

INCLUDE_ASM("ai/computer", chooseRandomUberGrab__9cComputerf);
#ifdef SKIP_ASM
// The uber grab used least that fits in the air time, or -1. Only during the uber state.
int cComputer::chooseRandomUberGrab(float airTime)
{
    mIsTweak = false;
    if (UberStateSec <= 0.0f) {
        return -1;
    }
    mGrabStartTime = airTime;
    int best = -1;
    int bestCount = 10000;
    cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
    float speed = getGrabAnimSpeedScale();
    for (int grab = 0; grab < 15; grab++) {
        tAIAnimID anim = bagt->getUberAnim(getAIIndex(), grab, UberState >= eUS_SuperUberCapable);
        if (anim == static_cast<tAIAnimID>(0x1B6)) { // no uber
            continue;
        }
        tAIAnimID grabAnim = bagt->getGrabAnim(getAIIndex(), grab);
        float grabTime = RiderAnim->getAIAnimEventTime(grabAnim, 1) / speed;
        float holdTime = RiderAnim->getAIAnimEventTime(anim, 1) / speed;
        float animTime = RiderAnim->getAIAnimEventTime(anim, 2) / speed;
        if (animTime + grabTime < airTime && UberHistoryCounter[grab] < bestCount) {
            mIsUber = true;
            best = grab;
            mHoldToLandTime = animTime - holdTime;
            mGrabEndTime = airTime - (animTime + grabTime);
            bestCount = UberHistoryCounter[grab];
        }
    }
    if (best != -1 && best < 15) {
        UberHistoryCounter[best]++;
    }
    return best;
}
#endif

INCLUDE_ASM("ai/computer", resetCounters__9cComputer);
#ifdef SKIP_ASM
// Forgets which grabs, uber grabs and tweaks were used recently.
void cComputer::resetCounters()
{
    for (int i = 0; i < 15; i++) {
        GrabHistoryCounter[i] = 0;
        UberHistoryCounter[i] = 0;
        TweakHistoryCounter[i] = 0;
    }
}
#endif

INCLUDE_ASM("ai/computer", checkForReset__9cComputer);
#ifdef SKIP_ASM
// Whether the computer rider should be reset: after more than a second of facing over 60 degrees away from the path
// while it has no target, or after wandering (not in the air and away from the path) for 223 frames. A rider in the
// air too long, or on a rail while facing the wrong way, is reset at once.
bool cComputer::checkForReset()
{
    float heading = EA::Math::fATan2(getFront().y, getFront().x); // the inlined cRider::getHeading
    float headingDiff = minradian(PathHeading - heading);
    if (mTargetID < 0) {
        // fabsf (the compiler builtin): EA::Math::fAbs schedules differently here
        if (fabsf(headingDiff) > deg2rad(60.0f)) {
            mBadHeadingTime++;
        } else {
            mBadHeadingTime = 0;
        }
    } else {
        mBadHeadingTime = 0;
    }
    bool wrongWay = mBadHeadingTime > 60;
    if (getMotionState() == MS_Wipeout) {
        wrongWay = false;
        mWanderTime++;
    } else if (getMotionState() == MS_Railslide && mBadHeadingTime > 0) {
        return true;
    } else if (getMotionState() == MS_Air || PathDistXY < 1000.0f) {
        mWanderTime = 0;
        wrongWay = false;
        if (getMotionState() == MS_Air && getAirPredictor()->getCurrentAirTime() > 30.0f) {
            return true;
        }
    } else {
        mWanderTime++;
    }
    bool reset = wrongWay || mWanderTime >= 223;
    if (getControlState() != CS_Wipeout) {
        reset = reset && mTargetID < 0;
    }
    return reset;
}
#endif

INCLUDE_ASM("ai/computer", scorePath__9cComputerP7cAIPath);
#ifdef SKIP_ASM
// Scores an AI path for this rider: 0 when it can't or shouldn't take it, -1 when it is too far away, 100 for
// the path of the rider it is angry with, otherwise a weighted sum of how close, how empty and how suitable it is.
float cComputer::scorePath(cAIPath* path)
{
    float scores[7];
    cAI* ai = SSXApp->getGame()->getAI();
    int pathSpeed;
    int speedRule;
    int speedLimit;
    bool isEasy;
    bool isMedium;
    bool isHard;
    bool isShortcut;
    decodePathAttributes(path->PathAttributes, pathSpeed, speedRule, speedLimit, isEasy, isMedium, isHard, isShortcut);
    float difficulty = calculateDifficultyScore(isEasy, isMedium, isHard);
    if (difficulty <= 0.0f) {
        return 0.0f;
    }
    if (!mShouldTakeShortcuts && isShortcut) {
        return 0.0f;
    }
    float speed = cps2kph(~Velocity);
    if (speedRule == 0) {
        if (SpeedLimitConvert(speedLimit) < speed) {
            return 0.0f;
        }
    } else if (speedRule == 3) {
        if (speed < SpeedLimitConvert(speedLimit)) {
            return 0.0f;
        }
    }
    float velocity = ~Velocity;
    float totalWeight = 22.0f;
    if (totalWeight <= 0.0f) {
        totalWeight = 1.0f;
    }
    float aheadTime = calculateAheadDist(true) / velocity;
    t4Vector ahead = Orientation.P + aheadTime * Velocity;
    t4Vector point;
    float dist;
    path->intersectPath(ahead, point, dist, true);
    float falloff = 100.0f / ((25.0f * 100.0f) * (25.0f * 100.0f));
    float distScore = 100.0f - dist * dist * falloff;
    if (distScore < 0.0f) {
        distScore = 0.0f;
    }
    if (dist > 50.0f * 100.0f) {
        return -1.0f;
    }
    scores[0] = distScore * (5.0f / totalWeight);
    if (PissedOff && ai->getRider(PissedAIIndex)->getAIPath() == path) {
        return 100.0f;
    }
    float zero = 0.0f;
    scores[1] = zero; // the path speed term, which has no weight
    float weight = 1.0f / totalWeight;
    scores[2] = speedRule * (weight * (1.0f / 3.0f));
    int numRiders = ai->aiRidersOnPath(path) - (path == getAIPath());
    float emptyScore;
    if (numRiders < 1) {
        emptyScore = 100.0f;
    } else if (numRiders == 1) {
        emptyScore = 25.0f;
    } else {
        emptyScore = zero;
    }
    weight = 5.0f / totalWeight;
    scores[3] = emptyScore * weight;
    weight = difficulty / totalWeight;
    scores[4] = weight;
    weight = 5.0f / totalWeight;
    if (mShouldTakeShortcuts && isShortcut) {
        scores[5] = weight * 100.0f;
    } else {
        scores[5] = 0.0f;
    }
    weight = 2.0f / totalWeight;
    if (mShouldBeRandom) {
        scores[6] = static_cast<float>(AIrand() % 100) * weight;
    } else {
        scores[6] = 0.0f;
    }
    float total = 0.0f;
    for (int i = 0; i < 7; i++) {
        total += scores[i];
    }
    return total;
}
#endif

INCLUDE_ASM("ai/computer", calculateDifficultyScore__9cComputerbN21);
#ifdef SKIP_ASM
// 0 if the flags don't suit the path difficulty; otherwise 33.3 for each flag that's clear, plus one.
float cComputer::calculateDifficultyScore(bool first, bool second, bool third)
{
    if (mPathDifficulty == 0) {
        if (!first) {
            return 0.0f;
        }
    } else if (mPathDifficulty == 1) {
        if (!second) {
            return 0.0f;
        }
    } else if (mPathDifficulty == 2) {
        if (!third) {
            return 0.0f;
        }
    } else if ((first == second) != third) {
        return 0.0f;
    }
    int score = 4;
    if (first) {
        score--;
    }
    if (second) {
        score--;
    }
    if (third) {
        score--;
    }
    return score * 33.3f;
}
#endif

INCLUDE_ASM("ai/computer", myOpponentIndex__9cComputer);
#ifdef SKIP_ASM
// The rider's opponent slot that holds a human, or -1.
int cComputer::myOpponentIndex()
{
    for (int i = 0; i < 6; i++) {
        if (Opponents[i].IsValid && Opponents[i].IsHuman) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("ai/computer", isFarBehind__9cComputer);
#ifdef SKIP_ASM
bool cComputer::isFarBehind()
{
    cRider* rival = getRival();
    if (rival != 0 && rival->getDistanceLeft() - DistanceLeft < LoCheckOffset) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", isFarAhead__9cComputer);
#ifdef SKIP_ASM
bool cComputer::isFarAhead()
{
    cRider* rival = getRival();
    if (rival != 0 && rival->getDistanceLeft() - DistanceLeft > HiCheckOffset) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForAttack__9cComputeri);
#ifdef SKIP_ASM
// Whether the rider is angry at the given AI.
bool cComputer::checkForAttack(int aiIndex)
{
    return PissedOff && PissedAIIndex == aiIndex;
}
#endif

INCLUDE_ASM("ai/computer", checkForBlock__9cComputer);
#ifdef SKIP_ASM
// When a nearby human rider is punching, decides (now and then) whether to block, and keeps that answer for
// two seconds.
bool cComputer::checkForBlock()
{
    if (mBlockTimer < 0.0f) {
        mBlockTimer = 0.0f;
        return false;
    }
    if (mBlockTimer > 0.0f) {
        mBlockTimer -= 1.0f / 60.0f;
        return mShouldIBlock;
    }
    if (AITick() % 6 != 0) {
        return false;
    }
    cAI* ai = SSXApp->getGame()->getAI();
    for (int i = 0; i < ai->getNumRiders(); i++) {
        if (i != getAIIndex()) {
            if (ai->getRider(i)->isHuman() && Opponents[i].XYDist < 200.0f &&
                ai->getRider(i)->RiderAnim->getCurrentAnimCategory(kSEQR_Graft) == kANCAT_Punch) {
                mShouldIBlock = AIrand() % 100 < 25.0f;
                mBlockTimer = 2.0f;
                return mShouldIBlock;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", checkForPunching__9cComputerRb);
#ifdef SKIP_ASM
// Every sixth tick, looks for a rider beside this one that it is angry enough to punch.
bool cComputer::checkForPunching(bool& right)
{
    if (AITick() % 6 == 0) {
        cAI* ai = SSXApp->getGame()->getAI();
        for (int i = 0; i < ai->getNumRiders(); i++) {
            if (i != getAIIndex() && Opponents[i].XYDist < 200.0f) {
                float heading = EA::Math::fATan2(getFront().y, getFront().x);
                float angle = minradian(heading - Opponents[i].Theta);
                float side = EA::Math::fAbs(angle);
                if (side > deg2rad(30.0f) && side < deg2rad(150.0f)) {
                    bool isAngry = cBEAggressionInterface::getThis()->getAggression(getAIIndex(), i) >= 3;
                    if (isAngry && LastPunchTick + 120 < AITick()) {
                        right = angle > 0.0f;
                        LastPunchTick = AITick();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/computer", getRival__9cComputer);
#ifdef SKIP_ASM
cRider* cComputer::getRival()
{
    int index = myOpponentIndex();
    if (index < 0) {
        return 0;
    }
    return SSXApp->getGame()->getAI()->getRider(index);
}
#endif

INCLUDE_ASM("ai/computer", setupWarp__9cComputer);
#ifdef SKIP_ASM
// The rubber-band speed factor: above 1 when the rival is far ahead, below 1 when far behind. Which side
// applies depends on the glue strength level (levels 2 and 3 catch up, 1 and 3 wait).
float cComputer::setupWarp()
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cRider* rival = getRival();
    if (rival == 0 || mGlueStrengthLevel == 0 || race->getGamePath() == kGAMEPATH_MULTIPLAYER
        || DistanceLeft < 50000.0f) {
        return 1.0f;
    }
    float lead = rival->getDistanceLeft() - DistanceLeft;
    float warp;
    if (lead < LoCheckOffset && (mGlueStrengthLevel == 2 || mGlueStrengthLevel == 3)) {
        warp = ((lead - LoCheckOffset) / LoCheckOffset + 1.0f) * 1.1f;
    } else if (lead > HiCheckOffset && (mGlueStrengthLevel == 1 || mGlueStrengthLevel == 3)) {
        warp = 1.0f / ((lead - HiCheckOffset) / HiCheckOffset + 1.0f);
        warp *= 1.0f / 1.1f;
    } else {
        warp = 1.0f;
    }
    return warp;
}
#endif

INCLUDE_ASM("ai/computer", flagEventReaction__6cRider13eReactionTypef);
#ifdef SKIP_ASM
// Schedules a reaction delay seconds from now (60 ticks a second); none clears it.
void cRider::flagEventReaction(eReactionType type, float delay)
{
    if (type == kREACT_None) {
        ReactionEventType = kREACT_None;
        ReactionEventTick = -1;
    } else {
        int ticks = static_cast<int>(delay * 60.0f);
        int now = AITick();
        ReactionEventType = type;
        ReactionEventTick = now + ticks;
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventBoostPowerUp__6cRiderfi);
#ifdef SKIP_ASM
// Fills (or drains) the boost bar from an allowed source. Filling it with ubers allowed starts the uber state.
void cRider::flagEventBoostPowerUp(float amount, int source)
{
    if (mBoostMode == 3) {
        return;
    }
    if (amount == 0.0f) {
        return;
    }
    if (amount > 0.0f) {
        static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))->getTrickAttrib(AIIndex, mForcedAttribLevel);
        if ((source & mAllowedBoostPowerSources) == 0) {
            return;
        }
    }
    cAudioInterface::bxAudio()->BoostBar(this, BoostPowerBar, amount);
    BoostPowerBar = bracket(0.0f, BoostPowerBar + amount, 1.0f);
    if (BoostPowerBar == 1.0f && amount > 0.0f && UbersAllowed) {
        if (UberStateSec == 0.0f) {
            flagEventReaction(kREACT_UberOn, 0.0f);
        }
        if (UberState <= eUS_None) {
            UberState = static_cast<eUberState>(UberState + 1);
        }
        if (UberState >= eUS_UberCapable && UberState <= eUS_SuperUberFour) {
            UberStateSec = UberStateSec >? 20.0f; // g++ max operator; fMax doesn't match here
        }
    } else if (amount < 0.0f && UberState < eUS_SuperUberMax) {
        UberStateSec = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventBump__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was bumped by other.
void cRider::flagEventBump(cRider* other)
{
    cAudioInterface::bxAudio()->RiderCollision(this, other);
    cAudioInterface::bxAudio()->func_002A0A30(other, this, 1, 0);
    cBEAggressionInterface::getThis()->applyAggression(other->getAIIndex(), getAIIndex(), kAGG_MILDCONTACT);
}
#endif

INCLUDE_ASM("ai/computer", flagEventBumpKnockdown__6cRiderP6cRider);
#ifdef SKIP_ASM
void cRider::flagEventBumpKnockdown(cRider* other)
{
    cAudioInterface::bxAudio()->RiderCollision(this, other);
    cAudioInterface::bxAudio()->func_002A0A30(other, this, 1, 1);
    cBEAggressionInterface::getThis()->applyAggression(other->getAIIndex(), getAIIndex(), kAGG_MODCONTACT);
}
#endif

INCLUDE_ASM("ai/computer", flagEventPunch__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was punched by puncher.
void cRider::flagEventPunch(cRider* puncher)
{
    cAudioInterface::bxAudio()->Punch(puncher, this);
    cAudioInterface::bxAudio()->func_002A0A30(puncher, this, 0, 0);
    cBEAggressionInterface::getThis()->applyAggression(puncher->getAIIndex(), getAIIndex(), kAGG_HARDCONTACT);
}
#endif

INCLUDE_ASM("ai/computer", flagEventPunchKnockdown__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was knocked down by puncher, who scores a frag and the boost that comes with it.
void cRider::flagEventPunchKnockdown(cRider* puncher)
{
    cAudioInterface::bxAudio()->Punch(puncher, this);
    cAudioInterface::bxAudio()->func_002A0A30(puncher, this, 0, 1);
    cAudioInterface::bxAudio()->KnockdownSFX(puncher);
    cBEAggressionInterface::getThis()->applyAggression(puncher->getAIIndex(), getAIIndex(), kAGG_BERTUZZI);
    puncher->flagEventBoostPowerUp(puncher->RiderMetrix->evFrag(), 2);
}
#endif

INCLUDE_ASM("ai/computer", flagEventPathCheckpoint__6cRiderPC15tPathCheckpoint);
#ifdef SKIP_ASM
void cRider::flagEventPathCheckpoint(const tPathCheckpoint* checkpoint)
{
    PrevRanking = RaceRanking;
    if (!cBERules::getNoCheckPoints()) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGameEvent() == kGAMEEVENT_SLOPESTYLE) {
            RiderMetrix->evCheckpoint(checkpoint->TimeBonusSec);
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventPathEvent__6cRiderPC14tPathEventNodebT2);
#ifdef SKIP_ASM
// A finish line ends the rider's race when this mode or location uses it; a chapter event marks the replay.
void cRider::flagEventPathEvent(const tPathEventNode* event, bool, bool)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int location = race->getLocation()->locationID;
    bool isFinish = false;
    if (race->getGameMode() == kGAMEMODE_RACE || race->getGameMode() == kGAMEMODE_SLOPESTYLE
        || race->getGameMode() == kGAMEMODE_TIMETRIAL || race->getGameMode() == kGAMEMODE_BIGAIR
        || (race->getGameMode() == kGAMEMODE_FREERIDE && gameModeMan->bIsLastHeat)
        || (race->getGameMode() == kGAMEMODE_TIMECHALLENGE && gameModeMan->bIsLastHeat)
        || location == kLOCATION_ASS1 || location == kLOCATION_DSS2 || location == kLOCATION_ESS3
        || location == kLOCATION_ABA1 || location == kLOCATION_CBA2 || location == kLOCATION_EBA3
        || location == kLOCATION_BHP1 || location == kLOCATION_CHP2 || location == kLOCATION_EHP3
        || location == kLOCATION_BRA2 || race->getGamePath() != kGAMEPATH_WORLDCIRCUIT) {
        isFinish = true;
    }
    if (event->Type == PE_FinishLine && isFinish) {
        if (!isPastFinishLine()) {
            doFinishEvent();
        }
    }
    if (event->Type == PE_Chapter) {
        SSXApp->getGame()->getReplay()->eventChapter(getAIIndex(), event->Arg);
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventSpeedBoost__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventSpeedBoost(float seconds)
{
    SpeedBoostSec += seconds;
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_SpeedBoost, this, 1.0f);
    cAudioInterface::bxAudio()->func_002A3B18(this, 1);
}
#endif

INCLUDE_ASM("ai/computer", flagEventTrickBoost__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventTrickBoost(float seconds)
{
    TrickBoostSec += seconds;
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_TrickBoost, this, 1.0f);
    cAudioInterface::bxAudio()->func_002A3B18(this, 2);
}
#endif

INCLUDE_ASM("ai/computer", flagEventTrickMultiplier__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventTrickMultiplier(float multiplier)
{
    if (getMotionState() == 1 || getMotionState() == 4) {
        flagEventBoostPowerUp(getMetrix()->evCollectMultiplier(multiplier), 4);
        cAudioInterface::bxAudio()->PlayIconSound(keIcon_TrickMultiplier, this, multiplier);
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventAddPoints__6cRideri);
#ifdef SKIP_ASM
void cRider::flagEventAddPoints(int points)
{
    flagEventBoostPowerUp(getMetrix()->evAddPoints(points), 0x10);
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_Points, this, 1.0f);
}
#endif

INCLUDE_ASM("ai/computer", flagEventLand__6cRiderb14eRailslideMode10ePressModeRC14tIntersectInfof);
#ifdef SKIP_ASM
// Scores the landing and logs it to the replay; landed uber tricks fill the uber meter. Sprays snow, has a human
// rider react to a combo, an uber trick or a trick worth celebrating, then boosts, rumbles and plays the sound.
void cRider::flagEventLand(bool isPipe, eRailslideMode railMode, ePressMode pressMode, const tIntersectInfo& info,
                           float speed)
{
    int prevUberTricks = RiderMetrix->getTotals().NumUberTricks;
    int prevComboLinks = RiderMetrix->getTotals().NumComboChainLinks;
    int prevPoints = RiderMetrix->getTotals().TotalPoints;
    float boost = RiderMetrix->evLand(IsRidingFakie != IsGoofyStance, isPipe, railMode, pressMode);
    int uberTricks = RiderMetrix->getTotals().NumUberTricks;
    int comboLinks = RiderMetrix->getTotals().NumComboChainLinks;
    int points = RiderMetrix->getTotals().TotalPoints;
    SSXApp->getGame()->getReplay()->eventLand(AIIndex, RiderMetrix->getTotals());
    if (prevUberTricks < uberTricks && UberState < 10) {
        int gained = uberTricks - prevUberTricks;
        int room = 10 - UberState;
        UberState = static_cast<eUberState>(UberState + (gained < room ? gained : room));
        if (UberState == 10) {
            UberStateSec = 60.0f;
        }
    }
    RiderHandler->func_00111AA0(info.Ipos, info.Inorm, info.Stype, speed);
    if (isHuman()) {
        if (prevComboLinks < comboLinks) {
            flagEventReaction(kREACT_EarnComboPos, 0.0f);
        } else if (prevUberTricks < uberTricks) {
            flagEventReaction(kREACT_UberPos, 0.0f);
        } else {
            cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
            if (stats->shouldCelebrateTrick(AIIndex, points - prevPoints)) {
                flagEventReaction(kREACT_Pos, 0.0f);
            }
        }
    }
    flagEventBoostPowerUp(boost, 1);
    if (boost > 0.0f) {
        TrickBoostSec = 0.0f;
    }
    vibrationBump(speed * 0.5f);
    gSSXAudio->Land(this, boost);
}
#endif

INCLUDE_ASM("ai/computer", flagEventWipeout__6cRider9tAIAnimIDb12eSurfaceTypeRC12tCollideInfo);

INCLUDE_ASM("ai/computer", flagEventWorld__6cRiderif);
#ifdef SKIP_ASM
// A world trigger's effect on the rider; amount's meaning depends on the event.
void cRider::flagEventWorld(int event, float amount)
{
    switch (event) {
    case 1:
        flagEventSpeedBoost(amount);
        break;
    case 2:
        flagEventTrickBoost(amount);
        break;
    case 3:
        flagEventTrickMultiplier(amount);
        break;
    case 4:
        flagEventBoostPowerUp(amount, 8);
        break;
    case 6:
        flagEventAddPoints(static_cast<int>(amount));
        break;
    case 5:
        checkForReset(false, static_cast<eAutoReset>(4));
        break;
    case 0:
    case 7:
        break;
    }
}
#endif

INCLUDE_ASM("ai/computer", flagEventWipeoutRecover__6cRiderb);
#ifdef SKIP_ASM
// The boost the metrics award for the recovery goes in as a power-up from source 1.
void cRider::flagEventWipeoutRecover(bool forced)
{
    flagEventBoostPowerUp(RiderMetrix->evWipeoutRecover(forced), 1);
}
#endif

INCLUDE_ASM("ai/computer", flagEventMissionStart__6cRider);
#ifdef SKIP_ASM
void cRider::flagEventMissionStart()
{
    RiderMetrix->evMissionStart();
}
#endif

INCLUDE_ASM("ai/computer", flagEventMissionSuccess__6cRiderii);
#ifdef SKIP_ASM
void cRider::flagEventMissionSuccess(int peak, int cash)
{
    RiderMetrix->evMissionSuccess(cash, cash);
    static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))->awardUserBigChallenge(AIIndex, peak);
}
#endif

INCLUDE_ASM("ai/computer", flagEventAddCollectible__6cRiderii);
#ifdef SKIP_ASM
// Adds the collectible's cash to the rider's metrics and awards it.
void cRider::flagEventAddCollectible(int collectible, int cash)
{
    RiderMetrix->evAddCash(kCashSource_Collectible, cash);
    static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
        ->awardUserCollectible(AIIndex, collectible);
}
#endif

INCLUDE_ASM("ai/computer", InitGroupAI__3cAI);
#ifdef SKIP_ASM
void cAI::InitGroupAI()
{
    RefreshGroupAI();
}
#endif

INCLUDE_ASM("ai/computer", RefreshGroupAI__3cAI);
#ifdef SKIP_ASM
// Resets what every rider knows about the others.
void cAI::RefreshGroupAI()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        for (int j = 0; j < 6; j++) {
            Riders[i]->Opponents[j].IsValid = i != j && j < NumberOfRidersAllocated && Riders[i]->isLoaded();
            if (j < NumberOfRidersAllocated) {
                Riders[i]->Opponents[j].IsHuman = Riders[j]->isHuman();
            }
            Riders[i]->Opponents[j].XYDist = 1.0e10f;
            Riders[i]->Opponents[j].Theta = 0.0f;
            Riders[i]->Opponents[j].CollideTick = 0;
            Riders[i]->Opponents[j].OverlapTick = 0;
            Riders[i]->Opponents[j].PunchTick = 0;
            Riders[i]->Opponents[j].ShouldTaunt = false;
            Riders[i]->Opponents[j].LastTauntTick = 0;
        }
        int ranking = -1;
        Riders[i]->TotalPathDistance = Riders[i]->getDistanceLeft();
        Riders[i]->PrevRanking = ranking;
    }
}
#endif

INCLUDE_ASM("ai/computer", UpdateGroupAI__3cAI);
#ifdef SKIP_ASM
// Every sixth tick: updates the race placings, then gives each pair of riders their distance and bearing to each
// other and whether one is aggressive towards the other, and updates who is angry with whom.
void cAI::UpdateGroupAI()
{
    if (AITick % 6 != 0) {
        return;
    }
    UpdateRankingPlacement();
    int numRiders = getNumRiders() - NumberOfActorsAllocated;
    if (numRiders < 2) {
        return;
    }
    for (int i = 0; i < numRiders; i++) {
        Riders[i]->LoCheckOffset = -50000.0f;
        Riders[i]->HiCheckOffset = 50000.0f;
        for (int j = i + 1; j < numRiders; j++) {
            if (!Riders[i]->Opponents[j].IsValid) {
                continue;
            }
            t4Vector delta = Riders[i]->getPosition() - Riders[j]->getPosition();
            float dist = EA::Math::fSqrt(delta.x * delta.x + delta.y * delta.y);
            float heading = EA::Math::fATan2(delta.y, delta.x);
            Riders[i]->Opponents[j].XYDist = dist;
            Riders[j]->Opponents[i].XYDist = dist;
            Riders[i]->Opponents[j].Theta = minradian(heading + EA::Math::kPi);
            Riders[j]->Opponents[i].Theta = heading;
            if (cBEAggressionInterface::getThis()->getAggression(i, j) >= 2) {
                Riders[i]->Opponents[j].ShouldTaunt = true;
            } else {
                Riders[i]->Opponents[j].ShouldTaunt = false;
            }
        }
    }
    UpdateAggression();
}
#endif

INCLUDE_ASM("ai/computer", UpdateAggression__3cAI);
#ifdef SKIP_ASM
// Works out which rider, if any, each rider is angry with.
void cAI::UpdateAggression()
{
    if (NumberOfComputersAllocated <= 0) {
        return;
    }
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Riders[i]->PissedOff = false;
        Riders[i]->PissedAIIndex = -1;
        for (int j = 0; j < NumberOfRidersAllocated; j++) {
            if (i != j) {
                int level = cBEAggressionInterface::getThis()->getAggression(i, j);
                if (level == 4) {
                    Riders[i]->PissedOff = true;
                    Riders[i]->PissedAIIndex = j;
                }
                Riders[i]->PissedOffType = level;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/computer", UpdateRankingPlacement__3cAI);

INCLUDE_ASM("ai/computer", ridersOnPath__3cAIP7cAIPath);
#ifdef SKIP_ASM
int cAI::ridersOnPath(cAIPath* path)
{
    int count = 0;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (Riders[i]->getAIPath() == path) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("ai/computer", aiRidersOnPath__3cAIP7cAIPath);
#ifdef SKIP_ASM
int cAI::aiRidersOnPath(cAIPath* path)
{
    int count = 0;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (Riders[i]->isComputer() && Riders[i]->getAIPath() == path) {
            count++;
        }
    }
    return count;
}
#endif

