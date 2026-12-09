// Out-of-line copies of the inlines in rider.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/being_140680.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "rider.h"
#endif
#include "ai/rider.h"

INCLUDE_ASM("inline/rider_140738", __11cRiderState);

INCLUDE_ASM("inline/rider_140738", setLocal__6cRiderb);

INCLUDE_ASM("inline/rider_140738", isLocal__C6cRider);

INCLUDE_ASM("inline/rider_140738", getVerticalJump__6cRider);

INCLUDE_ASM("inline/rider_140738", didPop__6cRider);

INCLUDE_ASM("inline/rider_140738", isRidingFlexRail__6cRider);

INCLUDE_ASM("inline/rider_140738", getAudioBraking_0_to_1__C6cRider);

INCLUDE_ASM("inline/rider_140738", getAudioEdging_0_to_1__C6cRider);

INCLUDE_ASM("inline/rider_140738", getAudioPressure_0_to_1__C6cRider);

INCLUDE_ASM("inline/rider_140738", getAudioSpeed_0_to_1__6cRider);

INCLUDE_ASM("inline/rider_140738", getBoundBox__6cRider);

INCLUDE_ASM("inline/rider_140738", getSphereTree__6cRider);

INCLUDE_ASM("inline/rider_140738", getFront__C6cRider);

INCLUDE_ASM("inline/rider_140738", getSide__C6cRider);

INCLUDE_ASM("inline/rider_140738", getUp__C6cRider);

INCLUDE_ASM("inline/rider_140738", getPosition__6cRider);

INCLUDE_ASM("inline/rider_140738", getPositionPointer__C6cRider);

INCLUDE_ASM("inline/rider_140738", getRotation__C6cRider);

INCLUDE_ASM("inline/rider_140738", getVelocity__C6cRider);
// const t4Vector& cRider::getVelocity() const { return Velocity; } (name from July 17). Not declared: it would hide
// cBeing's non-const virtual getVelocity, which the callers use.

INCLUDE_ASM("inline/rider_140738", setVelocity__6cRiderRC8t4Vector);

INCLUDE_ASM("inline/rider_140738", getRoot__C6cRider);

INCLUDE_ASM("inline/rider_140738", getGroundNormal__C6cRider);

INCLUDE_ASM("inline/rider_140738", getHeading__6cRider);

INCLUDE_ASM("inline/rider_140738", getAnimModel__6cRider);

INCLUDE_ASM("inline/rider_140738", getRiderAnim__6cRider);

INCLUDE_ASM("inline/rider_140738", getRiderHandler__6cRider);

INCLUDE_ASM("inline/rider_140738", getPatchRID__6cRider);

INCLUDE_ASM("inline/rider_140738", getSectionID__6cRider);

INCLUDE_ASM("inline/rider_140738", isOnRaceCourse__6cRider);

INCLUDE_ASM("inline/rider_140738", isOnHalfPipeCourse__6cRider);

INCLUDE_ASM("inline/rider_140738", getPatchUV__6cRider);

INCLUDE_ASM("inline/rider_140738", getPathPos__6cRider);

INCLUDE_ASM("inline/rider_140738", getIntersectPos__6cRider);

INCLUDE_ASM("inline/rider_140738", getTrackPath__6cRider);

INCLUDE_ASM("inline/rider_140738", setTrackPath__6cRiderP10cTrackPath);

INCLUDE_ASM("inline/rider_140738", getAIPath__6cRider);

INCLUDE_ASM("inline/rider_140738", setAIPath__6cRiderP7cAIPath);

INCLUDE_ASM("inline/rider_140738", setTotalPathDistance__6cRiderf);

INCLUDE_ASM("inline/rider_140738", setPreviousRanking__6cRideri);

INCLUDE_ASM("inline/rider_140738", getPreviousRanking__6cRider);

INCLUDE_ASM("inline/rider_140738", setRaceUnfinished__6cRider);

INCLUDE_ASM("inline/rider_140738", setFinishedRace__6cRider);

INCLUDE_ASM("inline/rider_140738", isPastFinishLine__C6cRider);

INCLUDE_ASM("inline/rider_140738", isFinishedRace__C6cRider);

INCLUDE_ASM("inline/rider_140738", setStartTick__6cRideri);

INCLUDE_ASM("inline/rider_140738", getStartTick__6cRider);

INCLUDE_ASM("inline/rider_140738", setFinishTick__6cRideri);

INCLUDE_ASM("inline/rider_140738", getFinishTick__6cRider);

INCLUDE_ASM("inline/rider_140738", setPenaltyTicks__6cRideri);

INCLUDE_ASM("inline/rider_140738", getPenaltyTicks__6cRider);

INCLUDE_ASM("inline/rider_140738", setDidNotFinish__6cRiderb);

INCLUDE_ASM("inline/rider_140738", getDidNotFinish__C6cRider);

INCLUDE_ASM("inline/rider_140738", getAIIndex__C6cRider);

INCLUDE_ASM("inline/rider_140738", setAIIndex__6cRideri);

INCLUDE_ASM("inline/rider_140738", getViewIndex__C6cRider);

INCLUDE_ASM("inline/rider_140738", setViewIndex__6cRideri);

INCLUDE_ASM("inline/rider_140738", setHuman__6cRider);

INCLUDE_ASM("inline/rider_140738", setActor__6cRider);

INCLUDE_ASM("inline/rider_140738", isHuman__C6cRider);

INCLUDE_ASM("inline/rider_140738", isComputer__C6cRider);

INCLUDE_ASM("inline/rider_140738", isActor__C6cRider);

INCLUDE_ASM("inline/rider_140738", isLocalHuman__C6cRider);

INCLUDE_ASM("inline/rider_140738", getRenderFlag__C6cRider);

INCLUDE_ASM("inline/rider_140738", setRenderFlag__6cRiderb);

INCLUDE_ASM("inline/rider_140738", getSafeRenderTick__C6cRider);

INCLUDE_ASM("inline/rider_140738", setSafeRenderTick__6cRideri);

INCLUDE_ASM("inline/rider_140738", isInTunnel__6cRider);

INCLUDE_ASM("inline/rider_140738", setInTunnel__6cRiderb);

INCLUDE_ASM("inline/rider_140738", getMetrix__6cRider);

INCLUDE_ASM("inline/rider_140738", getAirPredictor__6cRider);

INCLUDE_ASM("inline/rider_140738", GetWipeoutSlideHandle__6cRider);

INCLUDE_ASM("inline/rider_140738", SetWipeoutSlideHandle__6cRideri);

INCLUDE_ASM("inline/rider_140738", GetWipeoutTumbleHandle__6cRider);

INCLUDE_ASM("inline/rider_140738", SetWipeoutTumbleHandle__6cRideri);

INCLUDE_ASM("inline/rider_140738", vibrationReset__6cRider);

INCLUDE_ASM("inline/rider_140738", vibrationBump__6cRiderf);

INCLUDE_ASM("inline/rider_140738", vibrationRumble__6cRiderf);

INCLUDE_ASM("inline/rider_140738", vibrationUpdate__6cRider);

INCLUDE_ASM("inline/rider_140738", getRiderLOD__6cRider);

INCLUDE_ASM("inline/rider_140738", getFocusBox__6cRider);

INCLUDE_ASM("inline/rider_140738", getBoarderShadow__6cRider);

INCLUDE_ASM("inline/rider_140738", getVertAngle__6cRider);

INCLUDE_ASM("inline/rider_140738", DoForceBoardVisualFXForNIS__6cRider);

INCLUDE_ASM("inline/rider_140738", IsOnGroundInNIS__6cRider);

INCLUDE_ASM("inline/rider_140738", IsInNIS__6cRider);

INCLUDE_ASM("inline/rider_140738", GetAttachedRider__6cRider);

INCLUDE_ASM("inline/rider_140738", isRiderOnScreen__6cRider);

INCLUDE_ASM("inline/rider_140738", setBoostMode__6cRideri);

INCLUDE_ASM("inline/rider_140738", setWipeoutRecoveryMode__6cRideri);

INCLUDE_ASM("inline/rider_140738", setInitialBoost__6cRiderf);

INCLUDE_ASM("inline/rider_140738", setBoostPowerSource__6cRideri);

INCLUDE_ASM("inline/rider_140738", setLaunchDelaySecs__6cRideri);

INCLUDE_ASM("inline/rider_140738", setForcedAttribLevel__6cRideri);

INCLUDE_ASM("inline/rider_140738", setAllowNaturalAir__6cRideri);

INCLUDE_ASM("inline/rider_140738", getBoostMode__6cRider);

INCLUDE_ASM("inline/rider_140738", getWipeoutRecoveryMode__6cRider);

INCLUDE_ASM("inline/rider_140738", isUberGrabAllowed__6cRider);

INCLUDE_ASM("inline/rider_140738", isUberRailAllowed__6cRider);

INCLUDE_ASM("inline/rider_140738", getLaunchDelaySecs__6cRider);

INCLUDE_ASM("inline/rider_140738", getAllowNaturalAir__6cRider);
