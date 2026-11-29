#include "common.h"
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
#include "be/be.h"
#include "be/beintstat.h"
#include "be/beintreward.h"
#include "be/beintbagt.h"
#include "ai/rideranim.h"

INCLUDE_ASM("ai/computer", __9cComputerib);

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

INCLUDE_ASM("ai/computer", func_00108F88);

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
        t4Vector side = Side;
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

INCLUDE_ASM("ai/computer", getNaturalAirCmd__9cComputerR14tNaturalAirCmd);

INCLUDE_ASM("ai/computer", getWipeoutCmd__9cComputerR11tWipeoutCmd);
#ifdef SKIP_ASM
void cComputer::getWipeoutCmd(tWipeoutCmd& cmd)
{
    cmd.Reset = checkForReset();
}
#endif

INCLUDE_ASM("ai/computer", getGateCmd__9cComputerR8tGateCmd);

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

INCLUDE_ASM("ai/computer", func_0010BC98);

INCLUDE_ASM("ai/computer", checkForTargets__9cComputerRb);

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

INCLUDE_ASM("ai/computer", updateRiderDifficulty__9cComputer);

INCLUDE_ASM("ai/computer", func_0010C9A8__9cComputer);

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

INCLUDE_ASM("ai/computer", chooseRandomUberGrab__9cComputerf);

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

INCLUDE_ASM("ai/computer", scorePath__9cComputerP7cAIPath);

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

INCLUDE_ASM("ai/computer", checkForPunching__9cComputerRb);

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

INCLUDE_ASM("ai/computer", func_0010E770);

INCLUDE_ASM("ai/computer", func_0010E7D0);

INCLUDE_ASM("ai/computer", func_0010E830);

INCLUDE_ASM("ai/computer", func_0010E8B8);

INCLUDE_ASM("ai/computer", func_0010E910);

INCLUDE_ASM("ai/computer", func_0010EB30);

INCLUDE_ASM("ai/computer", func_0010F1C0);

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
    static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))->func_00159B08(AIIndex, peak);
}
#endif

INCLUDE_ASM("ai/computer", flagEventAddCollectible__6cRiderii);

INCLUDE_ASM("ai/computer", InitGroupAI__3cAI);
#ifdef SKIP_ASM
void cAI::InitGroupAI()
{
    RefreshGroupAI();
}
#endif

INCLUDE_ASM("ai/computer", RefreshGroupAI__3cAI);

INCLUDE_ASM("ai/computer", func_0010F560);

INCLUDE_ASM("ai/computer", func_0010F878);

INCLUDE_ASM("ai/computer", func_0010F998);

INCLUDE_ASM("ai/computer", func_0010FBF0);

INCLUDE_ASM("ai/computer", func_0010FC30);

