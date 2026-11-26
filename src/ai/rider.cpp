#include "common.h"
#include "be/beintstat.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "realmem.h"
#include "animation/animmodel.h"
#include "ai/rideranim.h"
#include "bx/memman.h"
#include "ai/ridermetrix.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/rider.h"
#include "ai/ai.h"
#include "ai/focusbox.h"
#include "ai/riderhandler.h"

INCLUDE_ASM("ai/rider", evDangerLevelChange__12cRiderMetrixi);
#ifdef SKIP_ASM
// A danger level change is worth nothing (compare evAutoResetSurface).
float cRiderMetrix::evDangerLevelChange(int level)
{
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", func_0011A0D0);

INCLUDE_ASM("ai/rider", evMissionStart__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::evMissionStart()
{
    addHUDfx(kHFX_MissionStart, 0, 1.0f, 0);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", evMissionSuccess__12cRiderMetrixii);
#ifdef SKIP_ASM
float cRiderMetrix::evMissionSuccess(int points, int cash)
{
    addHUDfx(kHFX_MissionSuccess, points, 1.5f, 0);
    evAddCash(kCashSource_Mission, points);
    return 0.0f;
}
#endif

INCLUDE_ASM("ai/rider", earnName__12cRiderMetrixbT1ii);

INCLUDE_ASM("ai/rider", earnNameAndPoints__12cRiderMetrixbT1iiT1);

INCLUDE_ASM("ai/rider", losePoints__12cRiderMetrix);
#ifdef SKIP_ASM
// Shows what a wipeout or reset throws away; returns the trick points lost.
int cRiderMetrix::losePoints()
{
    int points = getCurTrickPoints();
    if (points > 0)
    {
        removeHUDfx(kHFX_PotentialPoints);
        addHUDfx(kHFX_LosePoints, points, 1.5f, 0);
    }
    if (ComboPoints > 0)
    {
        removeHUDfx(kHFX_PotentialComboPoints);
        addHUDfx(kHFX_LoseComboBonusPoints, ComboPoints, 1.5f, 0);
    }
    int bonus = CurTrickBonusPoints + getCurTrickStyleSubPoints();
    if (bonus > 0)
    {
        removeHUDfx(kHFX_PotentialBonusPoints);
        removeHUDfx(kHFX_EarnLongRailPoints);
        removeHUDfx(kHFX_EarnAirTimePoints);
        removeHUDfx(kHFX_EarnLongPressPoints);
        removeHUDfx(kHFX_EarnLongHandplantPoints);
        removeHUDfx(kHFX_EarnLongGrabPoints);
        addHUDfx(kHFX_LoseBonusPoints, bonus, 1.5f, 0);
    }
    removeHUDfx(kHFX_TrickMultiplier);
    return points;
}
#endif

INCLUDE_ASM("ai/rider", buildTrickName__12cRiderMetrixR13tTrickNameDefbT2ii);

INCLUDE_ASM("ai/rider", checkForMonsterTrick__12cRiderMetrixR13tTrickNameDef);
#ifdef SKIP_ASM
// A named "monster" trick: the parts a trick needs to count as it, and its points. Size 0x10.
struct tMonsterTrick {
    /* 0x0 */ int monster;
    /* 0x4 */ int points;
    /* 0x8 */ unsigned char orient;
    /* 0x9 */ unsigned char spin;
    /* 0xA */ unsigned char reps;
    /* 0xB */ unsigned char flip;
    /* 0xC */ unsigned char postSpin;
    /* 0xD */ unsigned char grab;
    /* 0xE */ unsigned char lateGrab;
};

extern tMonsterTrick D_0043D608[24]; // see docs/unnamed_symbols.md

// A trick that is a monster trick is renamed to it; returns its points, or 0.
int cRiderMetrix::checkForMonsterTrick(tTrickNameDef& trick)
{
    for (int i = 0; i < 24; i++)
    {
        if (trick.orient == D_0043D608[i].orient && trick.spin == D_0043D608[i].spin
            && trick.reps == D_0043D608[i].reps && trick.flip == D_0043D608[i].flip
            && trick.postSpin == D_0043D608[i].postSpin && trick.grab == D_0043D608[i].grab
            && trick.lateGrab == D_0043D608[i].lateGrab)
        {
            MEM_fill(&trick, 0, sizeof(trick));
            trick.monster = D_0043D608[i].monster;
            return D_0043D608[i].points;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/rider", func_0011B2C0);

INCLUDE_ASM("ai/rider", updateTerminalVelocity__6cRider);

INCLUDE_ASM("ai/rider", func_0011B678);

INCLUDE_ASM("ai/rider", __6cRider);

INCLUDE_ASM("ai/rider", func_0011B978);

INCLUDE_ASM("ai/rider", addFocusBox__6cRider);
#ifdef SKIP_ASM
void cRider::addFocusBox()
{
    FocusBox = new ("FocusBox", 0, 0) cFocusBox;
    SSXApp->getGame()->getAI()->FocusMan->addbox(FocusBox);
}
#endif

INCLUDE_ASM("ai/rider", addRiderMetrix__6cRider);
#ifdef SKIP_ASM
void cRider::addRiderMetrix()
{
    RiderMetrix = new ("RiderMetrix", 0, 0) cRiderMetrix;
    RiderMetrix->linkToRider(this);
}
#endif

INCLUDE_ASM("ai/rider", func_0011BBE8);

INCLUDE_ASM("ai/rider", func_0011BD60);

INCLUDE_ASM("ai/rider", func_0011BE88);

INCLUDE_ASM("ai/rider", isSafeToDelete__6cRider);

INCLUDE_ASM("ai/rider", parsePartsFromBuf__6cRiderPv);

INCLUDE_ASM("ai/rider", initOnce__6cRiderb);

INCLUDE_ASM("ai/rider", loadRider__6cRider);

INCLUDE_ASM("ai/rider", initAlways__6cRider);

INCLUDE_ASM("ai/rider", isLoaded__6cRider);
#ifdef SKIP_ASM
bool cRider::isLoaded()
{
    // The PSP build tests the same state twice, so this is how the source read.
    if (LoadingState == 7) {
        return true;
    }
    return LoadingState == 7;
}
#endif

INCLUDE_ASM("ai/rider", putAt__6cRiderRC8t4VectorT1f9tAIAnimID);

INCLUDE_ASM("ai/rider", func_0011DD98);

INCLUDE_ASM("ai/rider", putAtStartpoint__6cRideri14tPathStartType);

INCLUDE_ASM("ai/rider", cleanupAfterPutAt__6cRiderb);

INCLUDE_ASM("ai/rider", rotateOrientation__6cRiderRC8t4Vectorf);

INCLUDE_ASM("ai/rider", updateOrientationImplicit__6cRider);

INCLUDE_ASM("ai/rider", updateBoundBox__6cRiderP8t4Vector);

INCLUDE_ASM("ai/rider", updateAnimation__6cRiderf);
#ifdef SKIP_ASM
void cRider::updateAnimation(float timeWarp)
{
    RiderAnim->updateAnimation(timeWarp, mUpdateMinAnimOnly);
    RiderAnim->expireAnimation();
}
#endif

INCLUDE_ASM("ai/rider", updateSkeleton__6cRider);

INCLUDE_ASM("ai/rider", doLegIK__6cRiderRQ26cRider8tLegInfoRC5tPosef);

INCLUDE_ASM("ai/rider", doLeanPoseAdjust__6cRiderR5tPose);

INCLUDE_ASM("ai/rider", setMotionState__6cRider12eMotionState);
#ifdef SKIP_ASM
void cRider::setMotionState(eMotionState state)
{
    RiderHandler->_setMotionState(state);
}
#endif

INCLUDE_ASM("ai/rider", getMotionState__C6cRider);
#ifdef SKIP_ASM
eMotionState cRider::getMotionState() const
{
    return RiderHandler->_getMotionState();
}
#endif

INCLUDE_ASM("ai/rider", func_0011FEA8);

INCLUDE_ASM("ai/rider", setControlState__6cRider13eControlState);
#ifdef SKIP_ASM
void cRider::setControlState(eControlState state)
{
    RiderHandler->_setControlState(state);
}
#endif

INCLUDE_ASM("ai/rider", getControlState__C6cRider);
#ifdef SKIP_ASM
eControlState cRider::getControlState() const
{
    return RiderHandler->_getControlState();
}
#endif

INCLUDE_ASM("ai/rider", getControlStateName__C6cRider);
#ifdef SKIP_ASM
const char* cRider::getControlStateName() const
{
    return RiderHandler->_getControlStateName();
}
#endif

INCLUDE_ASM("ai/rider", func_0011FF18);

INCLUDE_ASM("ai/rider", getHipPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHipPosition() const
{
    return AnimModel->getSkelPose()[HipSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", func_0011FF70);

INCLUDE_ASM("ai/rider", getMass__C6cRider);

INCLUDE_ASM("ai/rider", getGrabAnimSpeedScale__C6cRider);
#ifdef SKIP_ASM
// The PSP build reads the scale from a tweak variable; here it is a constant.
float cRider::getGrabAnimSpeedScale() const
{
    cBEStatInterface* stat = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    return stat->getTrickAttrib(AIIndex, mForcedAttribLevel) * 0.29988325f + 1.0f;
}
#endif

INCLUDE_ASM("ai/rider", updateTimeWarp__6cRiderf);
#ifdef SKIP_ASM
// Moves TimeWarp toward the target by at most 1/1200 per call.
void cRider::updateTimeWarp(float target)
{
    const float step = 0.00083333341f;
    if (target + step < TimeWarp) {
        target = TimeWarp - step;
    } else if (TimeWarp < target - step) {
        target = TimeWarp + step;
    }
    TimeWarp = target;
}
#endif

INCLUDE_ASM("ai/rider", updateBoost__6cRider);

INCLUDE_ASM("ai/rider", func_00120378);

INCLUDE_ASM("ai/rider", initBoost__6cRider);
#ifdef SKIP_ASM
void cRider::initBoost()
{
    BoostPowerBar = mInitialBoostPower;
    if (mBoostMode == 3) { // kBOOST_Off
        BoostPowerBar = 0.0f;
    } else if (mBoostMode == 0) { // kBOOST_Unlimited
        BoostPowerBar = 1.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateLegIK__6cRider);

INCLUDE_ASM("ai/rider", updateFocus__6cRider);
#ifdef SKIP_ASM
void cRider::updateFocus()
{
    if (FocusBox != 0) {
        FocusBox->setPosition(Position);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateOverlapList__6cRider);
#ifdef SKIP_ASM
void cRider::updateOverlapList()
{
    OverlapList->geteverything(BoundBox);
    updateActiveLights();
}
#endif

INCLUDE_ASM("ai/rider", updateSplitMiscFX__6cRider);

INCLUDE_ASM("ai/rider", func_00120EB8);

INCLUDE_ASM("ai/rider", updateSplitPaused__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplitPaused()
{
    updateOrientationImplicit();
    if (!mPlayingNIS) {
        updateAnimation(1.0f);
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit1__6cRider);

INCLUDE_ASM("ai/rider", updateSplit2__6cRider);

INCLUDE_ASM("ai/rider", updateSplit3__6cRider);

INCLUDE_ASM("ai/rider", updateSplit4__6cRider);

INCLUDE_ASM("ai/rider", updateSplit5__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit5()
{
    RiderHandler->stepMotion();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit6__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit6()
{
    if (!mPlayingNIS) {
        updateAnimation(TimeWarp);
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit7__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit7()
{
    if (!mPlayingNIS) {
        updateSkeleton();
    }
}
#endif

INCLUDE_ASM("ai/rider", updateSplit8__6cRider);

INCLUDE_ASM("ai/rider", updateSplit9__6cRider);
#ifdef SKIP_ASM
void cRider::updateSplit9()
{
    AnimModel->buildSkelMatrices();
}
#endif

INCLUDE_ASM("ai/rider", updateSplit10__6cRider);

INCLUDE_ASM("ai/rider", updateSplit11__6cRider);

INCLUDE_ASM("ai/rider", updateSplit12__6cRider);

INCLUDE_ASM("ai/rider", alignRiderAxis__6cRiderRC8t4VectorT1ff);

INCLUDE_ASM("ai/rider", func_00121F30);

INCLUDE_ASM("ai/rider", func_00122048);

INCLUDE_ASM("ai/rider", updateActiveLights__6cRider);
#ifdef SKIP_ASM
// Picks the world lights that light the rider, scored from the hip position.
void cRider::updateActiveLights()
{
    t4Vector hip = getHipPosition();
    SSXApp->Game->WorldLightMan->IntersectLights(hip, OverlapList, ActiveLights, 8);
}
#endif

INCLUDE_ASM("ai/rider", SetRiderLights__6cRider);

INCLUDE_ASM("ai/rider", renderClip__6cRider);

INCLUDE_ASM("ai/rider", renderBody__6cRider);

INCLUDE_ASM("ai/rider", renderLights__6cRider);
#ifdef SKIP_ASM
// 74.58% (same behaviour): see docs/problematic_functions.md.
bool cRider::renderLights()
{
    bool onScreen = mIsRiderOnScreen;
    if (onScreen) {
        SetRiderLights();
        onScreen = true;
    }
    return onScreen;
}
#endif

INCLUDE_ASM("ai/rider", renderShadow__6cRider);
#ifdef SKIP_ASM
void cRider::renderShadow()
{
    if (mIsRiderOnScreen) {
        RenderShadow();
    }
}
#endif

INCLUDE_ASM("ai/rider", func_00122618);

INCLUDE_ASM("ai/rider", func_00122638);

INCLUDE_ASM("ai/rider", flushActiveLights__6cRider);
#ifdef SKIP_ASM
void cRider::flushActiveLights()
{
    MEM_fill(ActiveLights, 0, sizeof(ActiveLights));
}
#endif

INCLUDE_ASM("ai/rider", func_00122680);

INCLUDE_ASM("ai/rider", RenderShadow__6cRider);

INCLUDE_ASM("ai/rider", getEventStartPos__6cRider);

INCLUDE_ASM("ai/rider", func_00122C88);

INCLUDE_ASM("ai/rider", isInVertZone__6cRider);

INCLUDE_ASM("ai/rider", isVertZoneApplicable__6cRider);
#ifdef SKIP_ASM
bool cRider::isVertZoneApplicable()
{
    return isGroundNormalValid();
}
#endif

INCLUDE_ASM("ai/rider", updateDangerLevel__6cRider);

INCLUDE_ASM("ai/rider", estimateFinishTick__6cRider);

INCLUDE_ASM("ai/rider", estimateFinishScore__6cRider);

INCLUDE_ASM("ai/rider", getMissionInt__C6cRider13eMissionQuery);

INCLUDE_ASM("ai/rider", getIdentity__C6cRider);
#ifdef SKIP_ASM
int cRider::getIdentity() const
{
    cBENewPlayerInterface* player = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    return player->getRiderCharID(AIIndex);
}
#endif

INCLUDE_ASM("ai/rider", func_00123168);

INCLUDE_ASM("ai/rider", isGroundNormalValid__C6cRider);

INCLUDE_ASM("ai/rider", transport__6cRiderRC8t4Matrix);

INCLUDE_ASM("ai/rider", initForMission__6cRiderRC8t4Matrix);

INCLUDE_ASM("ai/rider", resetForMission__6cRider);

INCLUDE_ASM("ai/rider", OnStartObjectUse__6cRideri);

INCLUDE_ASM("ai/rider", OnEndObjectUse__6cRideri);

INCLUDE_ASM("ai/rider", OnInSeqUpdate__6cRiderP19cScriptPlayerEntityiffi);

INCLUDE_ASM("ai/rider", OnInSeqKeyEvent__6cRiderP19cScriptPlayerEntityifi);

INCLUDE_ASM("ai/rider", GetNISEndPosition__6cRider);

INCLUDE_ASM("ai/rider", EulerToQuat__6cRiderR11tQuaternionfff);

INCLUDE_ASM("ai/rider", SetNISGroundVectors__6cRiderP8t4Vector);

INCLUDE_ASM("ai/rider", DoInSeqAnimUpdate__6cRiderP14tSSXFrameActorffi);

INCLUDE_ASM("ai/rider", cancelRiderTransitions__6cRider);

INCLUDE_ASM("ai/rider", applyBoost__6cRiderRC8t4Vector);

INCLUDE_ASM("ai/rider", doFinishEvent__6cRider);

INCLUDE_ASM("ai/rider", updateFinishTest__6cRider);

INCLUDE_ASM("ai/rider", quitEvent__6cRider);

INCLUDE_ASM("ai/rider", DoInSeqSoundUpdate__6cRiderP14tSSXFrameActorffi);

INCLUDE_ASM("ai/rider", setUbersAllowed__6cRideri);
#ifdef SKIP_ASM
void cRider::setUbersAllowed(int allowed)
{
    UbersAllowed = allowed;
    if (!allowed) {
        UberState = eUS_None;
        UberStateSec = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/rider", updateWind__6cRider);

INCLUDE_ASM("ai/rider", func_00125AD0__Fv);
#ifdef SKIP_ASM
void func_00125AD0() {}
#endif

