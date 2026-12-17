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
#include "animation/animmodel.h"
#include "animation/gameanimmap.h"
#include "ai/airpredictor.h"
#include "main/gamemodeman.h"
#include "replay/replay.h"
#include "ai/control/gatecontrol.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/control/railslidecontrol.h"
#include "ai/control/prewindcontrol.h"
#include "ai/control/spincontrol.h"

INCLUDE_ASM("ai/riderevent", flagEventReaction__6cRider13eReactionTypef);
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

INCLUDE_ASM("ai/riderevent", flagEventBoostPowerUp__6cRiderfi);
#ifdef SKIP_ASM
// Fills (or drains) the boost bar from an allowed source. Filling it with ubers allowed starts the uber state.
void cRider::flagEventBoostPowerUp(float amount, int source)
{
    if (mBoostMode == kBOOST_Off) {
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

INCLUDE_ASM("ai/riderevent", flagEventBump__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was bumped by other.
void cRider::flagEventBump(cRider* other)
{
    cAudioInterface::bxAudio()->RiderCollision(this, other);
    cAudioInterface::bxAudio()->PlayBumpSpeech(other, this, 1, 0);
    cBEAggressionInterface::getThis()->applyAggression(other->getAIIndex(), getAIIndex(), kAGG_MILDCONTACT);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventBumpKnockdown__6cRiderP6cRider);
#ifdef SKIP_ASM
void cRider::flagEventBumpKnockdown(cRider* other)
{
    cAudioInterface::bxAudio()->RiderCollision(this, other);
    cAudioInterface::bxAudio()->PlayBumpSpeech(other, this, 1, 1);
    cBEAggressionInterface::getThis()->applyAggression(other->getAIIndex(), getAIIndex(), kAGG_MODCONTACT);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventPunch__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was punched by puncher.
void cRider::flagEventPunch(cRider* puncher)
{
    cAudioInterface::bxAudio()->Punch(puncher, this);
    cAudioInterface::bxAudio()->PlayBumpSpeech(puncher, this, 0, 0);
    cBEAggressionInterface::getThis()->applyAggression(puncher->getAIIndex(), getAIIndex(), kAGG_HARDCONTACT);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventPunchKnockdown__6cRiderP6cRider);
#ifdef SKIP_ASM
// This rider was knocked down by puncher, who scores a frag and the boost that comes with it.
void cRider::flagEventPunchKnockdown(cRider* puncher)
{
    cAudioInterface::bxAudio()->Punch(puncher, this);
    cAudioInterface::bxAudio()->PlayBumpSpeech(puncher, this, 0, 1);
    cAudioInterface::bxAudio()->KnockdownSFX(puncher);
    cBEAggressionInterface::getThis()->applyAggression(puncher->getAIIndex(), getAIIndex(), kAGG_BERTUZZI);
    puncher->flagEventBoostPowerUp(puncher->RiderMetrix->evFrag(), 2);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventPathCheckpoint__6cRiderPC15tPathCheckpoint);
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

INCLUDE_ASM("ai/riderevent", flagEventPathEvent__6cRiderPC14tPathEventNodebT2);
#ifdef SKIP_ASM
// A finish line ends the rider's race when this mode or location uses it; a chapter event marks the replay.
void cRider::flagEventPathEvent(const tPathEventNode* event, bool, bool)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cGameModeMan* gameModeMan = SSXApp->getGameManager();
    int location = race->getLocation()->locationID;
    bool isFinish = false;
    if (race->getGameMode() == kGAMEMODE_RACE || race->getGameMode() == kGAMEMODE_SLOPESTYLE
        || race->getGameMode() == kGAMEMODE_HALFPIPE || race->getGameMode() == kGAMEMODE_BIGAIR
        || (race->getGameMode() == kGAMEMODE_TIMECHALLENGE && gameModeMan->bIsLastHeat)
        || (race->getGameMode() == kGAMEMODE_PNTSCHALLENGE && gameModeMan->bIsLastHeat)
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

INCLUDE_ASM("ai/riderevent", flagEventSpeedBoost__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventSpeedBoost(float seconds)
{
    SpeedBoostSec += seconds;
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_SpeedBoost, this, 1.0f);
    cAudioInterface::bxAudio()->PlayBoostSpeech(this, 1);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventTrickBoost__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventTrickBoost(float seconds)
{
    TrickBoostSec += seconds;
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_TrickBoost, this, 1.0f);
    cAudioInterface::bxAudio()->PlayBoostSpeech(this, 2);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventTrickMultiplier__6cRiderf);
#ifdef SKIP_ASM
void cRider::flagEventTrickMultiplier(float multiplier)
{
    if (getMotionState() == 1 || getMotionState() == 4) {
        flagEventBoostPowerUp(getMetrix()->evCollectMultiplier(multiplier), 4);
        cAudioInterface::bxAudio()->PlayIconSound(keIcon_TrickMultiplier, this, multiplier);
    }
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventAddPoints__6cRideri);
#ifdef SKIP_ASM
void cRider::flagEventAddPoints(int points)
{
    flagEventBoostPowerUp(getMetrix()->evAddPoints(points), 0x10);
    cAudioInterface::bxAudio()->PlayIconSound(keIcon_Points, this, 1.0f);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventLand__6cRiderb14eRailslideMode10ePressModeRC14tIntersectInfof);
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
    if (prevUberTricks < uberTricks && UberState < eUS_SuperUberMax) {
        int gained = uberTricks - prevUberTricks;
        int room = 10 - UberState;
        UberState = static_cast<eUberState>(UberState + (gained < room ? gained : room));
        if (UberState == eUS_SuperUberMax) {
            UberStateSec = 60.0f;
        }
    }
    RiderHandler->addLandingSpray(info.Ipos, info.Inorm, info.Stype, speed);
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

INCLUDE_ASM("ai/riderevent", flagEventWipeout__6cRider9tAIAnimIDb12eSurfaceTypeRC12tCollideInfo);
#ifdef SKIP_ASM
// Rumbles, scores and sounds the wipeout and sprays snow where the rider hit. A rider in a front-side or back-side
// rail stance is turned back a quarter turn first; then the leans are cleared and the wipeout animation plays,
// with its root moved so the hips stay where they are.
void cRider::flagEventWipeout(tAIAnimID anim, bool death, eSurfaceType surface, const tCollideInfo& collide)
{
    vibrationBump(collide.Vel * 5.0f);
    float boost = RiderMetrix->evWipeout(death);
    flagEventBoostPowerUp(boost, 1);
    cAudioInterface::bxAudio()->WipeoutHit(this);
    cAudioInterface::bxAudio()->PlayGrunt(this, keCharGruntLength_Short, 0);
    cAudioInterface::bxAudio()->Wipeout(this, boost);
    RiderHandler->addLandingSpray(collide.Pos, collide.Reflect, surface, collide.Vel);
    setControlState(CS_Void);
    if (RailslideMode == kRSM_FS) {
        float turn = EA::Math::kPi * 0.5f;
        rotateOrientation(getUp(), turn);
        RiderAnim->changeHeadingOffset(turn);
        RiderAnim->setHeadingOffset(0.0f);
    } else if (RailslideMode == kRSM_BS) {
        float turn = EA::Math::kPi * -0.5f;
        rotateOrientation(getUp(), turn);
        RiderAnim->changeHeadingOffset(turn);
        RiderAnim->setHeadingOffset(0.0f);
    }
    RailslideMode = kRSM_None;
    verifyRailslideModeDEBUG();
    doLeanPoseAdjust(Orientation);
    updateOrientationImplicit();
    Lean.Set(0.0f);
    TiltBwd.Set(0.0f);
    HandplantTilt.Set(0.0f);
    PressMode = kPM_None;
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
    setControlState(CS_Wipeout);
    setMotionState(MS_Wipeout);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventWorld__6cRiderif);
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
        checkForReset(false, eAR_Scripted);
        break;
    case 0:
    case 7:
        break;
    }
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventWipeoutRecover__6cRiderb);
#ifdef SKIP_ASM
// The boost the metrics award for the recovery goes in as a power-up from source 1.
void cRider::flagEventWipeoutRecover(bool forced)
{
    flagEventBoostPowerUp(RiderMetrix->evWipeoutRecover(forced), 1);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventMissionStart__6cRider);
#ifdef SKIP_ASM
void cRider::flagEventMissionStart()
{
    RiderMetrix->evMissionStart();
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventMissionSuccess__6cRiderii);
#ifdef SKIP_ASM
void cRider::flagEventMissionSuccess(int peak, int cash)
{
    RiderMetrix->evMissionSuccess(cash, cash);
    static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))->awardUserBigChallenge(AIIndex, peak);
}
#endif

INCLUDE_ASM("ai/riderevent", flagEventAddCollectible__6cRiderii);
#ifdef SKIP_ASM
// Adds the collectible's cash to the rider's metrics and awards it.
void cRider::flagEventAddCollectible(int collectible, int cash)
{
    RiderMetrix->evAddCash(kCashSource_Collectible, cash);
    static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward))
        ->awardUserCollectible(AIIndex, collectible);
}
#endif

