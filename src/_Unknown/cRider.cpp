#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "rider.h"
#endif
#include "ai/rider.h"
#include "eamath.h"

// Out-of-line copies of the inlines in ai/rider.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cRider", setLocal__6cRiderb);

INCLUDE_ASM("_Unknown/cRider", isLocal__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getVerticalJump__6cRider);

INCLUDE_ASM("_Unknown/cRider", didPop__6cRider);

INCLUDE_ASM("_Unknown/cRider", isRidingFlexRail__6cRider);

INCLUDE_ASM("_Unknown/cRider", getAudioBraking_0_to_1__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getAudioEdging_0_to_1__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getAudioPressure_0_to_1__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getAudioSpeed_0_to_1__6cRider);

INCLUDE_ASM("_Unknown/cRider", getBoundBox__6cRider);

INCLUDE_ASM("_Unknown/cRider", getSphereTree__6cRider);

INCLUDE_ASM("_Unknown/cRider", getFront__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getSide__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getUp__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getPosition__6cRider);

INCLUDE_ASM("_Unknown/cRider", getPositionPointer__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getRotation__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getVelocity__C6cRider);
// const t4Vector& cRider::getVelocity() const { return Velocity; } (name from July 17). Not declared: it would hide
// cBeing's non-const virtual getVelocity, which the callers use.

INCLUDE_ASM("_Unknown/cRider", setVelocity__6cRiderRC8t4Vector);

INCLUDE_ASM("_Unknown/cRider", getRoot__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getGroundNormal__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getHeading__6cRider);
#ifdef SKIP_ASM
float cRider::getHeading()
{
    return EA::Math::fATan2(getFront().y, getFront().x);
}
#endif

INCLUDE_ASM("_Unknown/cRider", getAnimModel__6cRider);

INCLUDE_ASM("_Unknown/cRider", getRiderAnim__6cRider);

INCLUDE_ASM("_Unknown/cRider", getRiderHandler__6cRider);

INCLUDE_ASM("_Unknown/cRider", getPatchRID__6cRider);

INCLUDE_ASM("_Unknown/cRider", getSectionID__6cRider);

INCLUDE_ASM("_Unknown/cRider", isOnRaceCourse__6cRider);

INCLUDE_ASM("_Unknown/cRider", isOnHalfPipeCourse__6cRider);

INCLUDE_ASM("_Unknown/cRider", getPatchUV__6cRider);

INCLUDE_ASM("_Unknown/cRider", getPathPos__6cRider);

INCLUDE_ASM("_Unknown/cRider", getIntersectPos__6cRider);

INCLUDE_ASM("_Unknown/cRider", getTrackPath__6cRider);

INCLUDE_ASM("_Unknown/cRider", setTrackPath__6cRiderP10cTrackPath);

INCLUDE_ASM("_Unknown/cRider", getAIPath__6cRider);

INCLUDE_ASM("_Unknown/cRider", setAIPath__6cRiderP7cAIPath);

INCLUDE_ASM("_Unknown/cRider", setTotalPathDistance__6cRiderf);

INCLUDE_ASM("_Unknown/cRider", setPreviousRanking__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getPreviousRanking__6cRider);

INCLUDE_ASM("_Unknown/cRider", setRaceUnfinished__6cRider);

INCLUDE_ASM("_Unknown/cRider", setFinishedRace__6cRider);

INCLUDE_ASM("_Unknown/cRider", isPastFinishLine__C6cRider);

INCLUDE_ASM("_Unknown/cRider", isFinishedRace__C6cRider);

INCLUDE_ASM("_Unknown/cRider", setStartTick__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getStartTick__6cRider);

INCLUDE_ASM("_Unknown/cRider", setFinishTick__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getFinishTick__6cRider);

INCLUDE_ASM("_Unknown/cRider", setPenaltyTicks__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getPenaltyTicks__6cRider);

INCLUDE_ASM("_Unknown/cRider", setDidNotFinish__6cRiderb);

INCLUDE_ASM("_Unknown/cRider", getDidNotFinish__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getAIIndex__C6cRider);

INCLUDE_ASM("_Unknown/cRider", setAIIndex__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getViewIndex__C6cRider);

INCLUDE_ASM("_Unknown/cRider", setViewIndex__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setHuman__6cRider);

INCLUDE_ASM("_Unknown/cRider", setActor__6cRider);

INCLUDE_ASM("_Unknown/cRider", isHuman__C6cRider);

INCLUDE_ASM("_Unknown/cRider", isComputer__C6cRider);
#ifdef SKIP_ASM
bool cRider::isComputer() const
{
    return !Human;
}
#endif

INCLUDE_ASM("_Unknown/cRider", isActor__C6cRider);

INCLUDE_ASM("_Unknown/cRider", isLocalHuman__C6cRider);

INCLUDE_ASM("_Unknown/cRider", getRenderFlag__C6cRider);

INCLUDE_ASM("_Unknown/cRider", setRenderFlag__6cRiderb);

INCLUDE_ASM("_Unknown/cRider", getSafeRenderTick__C6cRider);

INCLUDE_ASM("_Unknown/cRider", setSafeRenderTick__6cRideri);

INCLUDE_ASM("_Unknown/cRider", isInTunnel__6cRider);

INCLUDE_ASM("_Unknown/cRider", setInTunnel__6cRiderb);

INCLUDE_ASM("_Unknown/cRider", getMetrix__6cRider);

INCLUDE_ASM("_Unknown/cRider", getAirPredictor__6cRider);

INCLUDE_ASM("_Unknown/cRider", GetWipeoutSlideHandle__6cRider);

INCLUDE_ASM("_Unknown/cRider", SetWipeoutSlideHandle__6cRideri);

INCLUDE_ASM("_Unknown/cRider", GetWipeoutTumbleHandle__6cRider);

INCLUDE_ASM("_Unknown/cRider", SetWipeoutTumbleHandle__6cRideri);

INCLUDE_ASM("_Unknown/cRider", vibrationReset__6cRider);
#ifdef SKIP_ASM
void cRider::vibrationReset() {}
#endif

INCLUDE_ASM("_Unknown/cRider", vibrationBump__6cRiderf);
#ifdef SKIP_ASM
void cRider::vibrationBump(float speed) {}
#endif

INCLUDE_ASM("_Unknown/cRider", vibrationRumble__6cRiderf);
#ifdef SKIP_ASM
void cRider::vibrationRumble(float amount) {}
#endif

INCLUDE_ASM("_Unknown/cRider", vibrationUpdate__6cRider);
#ifdef SKIP_ASM
void cRider::vibrationUpdate() {}
#endif

INCLUDE_ASM("_Unknown/cRider", getRiderLOD__6cRider);

INCLUDE_ASM("_Unknown/cRider", getFocusBox__6cRider);

INCLUDE_ASM("_Unknown/cRider", getBoarderShadow__6cRider);

INCLUDE_ASM("_Unknown/cRider", getVertAngle__6cRider);

INCLUDE_ASM("_Unknown/cRider", DoForceBoardVisualFXForNIS__6cRider);

INCLUDE_ASM("_Unknown/cRider", IsOnGroundInNIS__6cRider);

INCLUDE_ASM("_Unknown/cRider", IsInNIS__6cRider);

INCLUDE_ASM("_Unknown/cRider", GetAttachedRider__6cRider);
#ifdef SKIP_ASM
cRider* cRider::GetAttachedRider() {
    return this;
}
#endif

INCLUDE_ASM("_Unknown/cRider", isRiderOnScreen__6cRider);

INCLUDE_ASM("_Unknown/cRider", setBoostMode__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setWipeoutRecoveryMode__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setInitialBoost__6cRiderf);

INCLUDE_ASM("_Unknown/cRider", setBoostPowerSource__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setLaunchDelaySecs__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setForcedAttribLevel__6cRideri);

INCLUDE_ASM("_Unknown/cRider", setAllowNaturalAir__6cRideri);

INCLUDE_ASM("_Unknown/cRider", getBoostMode__6cRider);

INCLUDE_ASM("_Unknown/cRider", getWipeoutRecoveryMode__6cRider);

INCLUDE_ASM("_Unknown/cRider", isUberGrabAllowed__6cRider);

INCLUDE_ASM("_Unknown/cRider", isUberRailAllowed__6cRider);

INCLUDE_ASM("_Unknown/cRider", getLaunchDelaySecs__6cRider);

INCLUDE_ASM("_Unknown/cRider", getAllowNaturalAir__6cRider);
