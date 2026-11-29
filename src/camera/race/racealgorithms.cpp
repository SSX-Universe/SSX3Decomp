#include "common.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "ai/ai.h"
#include "animation/animmodel.h"

INCLUDE_ASM("camera/race/racealgorithms", setTarget__15cChaseAlgorithmP18cRiderCameraTarget);
#ifdef SKIP_ASM
void cChaseAlgorithm::setTarget(cRiderCameraTarget* target)
{
    Target = target;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", __21cLookAtChaseAlgorithm);

INCLUDE_ASM("camera/race/racealgorithms", _$_21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
cLookAtChaseAlgorithm::~cLookAtChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateAlgorithm__21cLookAtChaseAlgorithmb);
#ifdef SKIP_ASM
// Runs the chase camera for a frame, snapping it into place first if asked to.
void cLookAtChaseAlgorithm::updateAlgorithm(bool ignoreCollisions)
{
    if (DoSnap)
    {
        snapCurrent();
    }
    update();
    doRaceCamFinalPhase(ignoreCollisions);
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00162560__Fv);
#ifdef SKIP_ASM
void func_00162560() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setupChaseData__21cLookAtChaseAlgorithmR11cChaseSetupffffffff);

INCLUDE_ASM("camera/race/racealgorithms", setupHandplantBlend__21cLookAtChaseAlgorithmR11cChaseSetup);
#ifdef SKIP_ASM
// Blends out the handplant camera: 1 while handplanting and for 120 frames after, then down to 0 over 700.
void cLookAtChaseAlgorithm::setupHandplantBlend(cChaseSetup& setup)
{
    float blend;
    if (!setup.Handplanting) {
        if (FramesSinceHandplant < 820) {
            FramesSinceHandplant++;
        }
        blend = 1.0f;
        if (FramesSinceHandplant >= 120) {
            blend -= (FramesSinceHandplant - 120.0f) * (1.0f / 700.0f);
        }
        if (blend < 0.0f) {
            blend = 0.0f;
        }
    } else {
        blend = 1.0f;
        FramesSinceHandplant = 0;
    }
    setup.HandplantBlendOut = blend;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setupHalfPipeCam__21cLookAtChaseAlgorithmR11cChaseSetup);
#ifdef SKIP_ASM
// Notes the start of a jump; a fast, steep take-off from a wall starts the half pipe camera.
void cLookAtChaseAlgorithm::setupHalfPipeCam(cChaseSetup& setup)
{
    if (setup.Airborne && !AirborneLastFrame) {
        t4Vector velocity = setup.TVel;
        if (setup.TargetSpeed > 0.0f) {
            velocity.normalizeInPlace();
            if (velocity.z > 0.85f) {
                t4Vector groundNormal = Target->getLastGroundNormal();
                if (groundNormal.z < 0.1f) {
                    HalfPipeInitWait = 0.0f;
                    DoingHalfPipeCam = true;
                }
            }
        }
        AirborneLastFrame = true;
        const int kMinGroundFrames = 30;
        bool longEnough = AITick() - LastAirFrame > kMinGroundFrames;
        if (!ApplyingAirFunc && longEnough) {
            AirCamSetupCountdown = 15;
        }
    } else if (!setup.Airborne && AirborneLastFrame) {
        AirborneLastFrame = false;
        DoingHalfPipeCam = false;
        HalfPipeCamInitialized = false;
    }
    if (setup.Airborne) {
        LastAirFrame = AITick();
    }
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateCamTarget__21cLookAtChaseAlgorithmRC11cChaseSetup);
#ifdef SKIP_ASM
void cLookAtChaseAlgorithm::updateCamTarget(const cChaseSetup& setup)
{
    CamTargetPos = setup.TPos;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateCamTargetLate__21cLookAtChaseAlgorithmRC11cChaseSetupfffff);

INCLUDE_ASM("camera/race/racealgorithms", setupCamDirection__21cLookAtChaseAlgorithmR11cChaseSetup);

INCLUDE_ASM("camera/race/racealgorithms", updateFollowDistance__21cLookAtChaseAlgorithmRC11cChaseSetupffffffff);

INCLUDE_ASM("camera/race/racealgorithms", updateLateralShift__21cLookAtChaseAlgorithmRC11cChaseSetupff);

INCLUDE_ASM("camera/race/racealgorithms", updateDropWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupfffff);

INCLUDE_ASM("camera/race/racealgorithms", updateFOVWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupffff);
#ifdef SKIP_ASM
// Widens the view with speed and boost, smoothed: not at all in the air, and heavily in states other than
// riding on the ground.
void cLookAtChaseAlgorithm::updateFOVWithSpeed(const cChaseSetup& setup, float speedScalar, float defaultViewScalar,
                                               float boostScalar, float smoothness)
{
    float viewScalar = speedScalar * (setup.TargetSpeed * 1.0e-7f) * setup.TargetSpeed + 1.0f
        + (boostScalar - 1.0f) * setup.Boost;
    if (setup.MotionState == MS_Air) {
        smoothness = 1.0f;
    } else if (setup.MotionState != MS_Ground) {
        smoothness = 0.999f;
    }
    LastViewScalar = smoothness * LastViewScalar + (1.0f - smoothness) * viewScalar;
    View = defaultViewScalar * (EA::Math::kPi / 4.0f) * LastViewScalar;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateHandplant__21cLookAtChaseAlgorithmRC11cChaseSetupffffffff);

INCLUDE_ASM("camera/race/racealgorithms", func_001635C0__Fv);
#ifdef SKIP_ASM
void func_001635C0() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001635C8);

INCLUDE_ASM("camera/race/racealgorithms", func_001635D8);

INCLUDE_ASM("camera/race/racealgorithms", func_001635E0);

INCLUDE_ASM("camera/race/racealgorithms", func_001635E8);

INCLUDE_ASM("camera/race/racealgorithms", func_001635F0);

INCLUDE_ASM("camera/race/racealgorithms", updateAirCam__21cLookAtChaseAlgorithmRC11cChaseSetupffff);

INCLUDE_ASM("camera/race/racealgorithms", updateViewCam__21cLookAtChaseAlgorithmRC11cChaseSetupffff);

INCLUDE_ASM("camera/race/racealgorithms", updateSlowSpeedCam__21cLookAtChaseAlgorithmRC11cChaseSetupfff);

INCLUDE_ASM("camera/race/racealgorithms", updateRailCam__21cLookAtChaseAlgorithmRC11cChaseSetupff);

INCLUDE_ASM("camera/race/racealgorithms", func_00164868);

INCLUDE_ASM("camera/race/racealgorithms", func_00164870);

INCLUDE_ASM("camera/race/racealgorithms", updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf);

INCLUDE_ASM("camera/race/racealgorithms", updateRotation__21cLookAtChaseAlgorithmf);
#ifdef SKIP_ASM
// 98.48%: register choice in two 128-bit copies. See docs/problematic_functions.md.
// Swings the camera around the target about the vertical axis, keeping its distance and height.
void cLookAtChaseAlgorithm::updateRotation(float angle)
{
    const t4Vector& xAxis = t4Vector::XAxis;
    t4Vector offset = CamTargetPos - Position;
    t4Vector direction = xAxis;
    float height = offset.z;
    offset.z = 0.0f;
    float distance = ~offset;
    if (offset.z < distance) {
        direction *= distance;
        direction.z = height;
        tquat rotation;
        {
            tquat turn;
            turn.setAxisAngle(t4Vector::ZAxis, angle);
            rotation = turn;
        }
        t4Vector rotated = rotation.xform(direction);
        Position = CamTargetPos - rotated;
    }
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setupCameraShake__21cLookAtChaseAlgorithmfff);
#ifdef SKIP_ASM
void cLookAtChaseAlgorithm::setupCameraShake(float time, float timeRange, float size)
{
    ShakeNextXTime = time + timeRange * frand(1.0f);
    ShakeNextYTime = time + timeRange * frand(1.0f);
    ShakeNextZTime = time + timeRange * frand(1.0f);
    float zSize = size * 1.6f;
    ShakeXTarget = frand(-size, size);
    ShakeYTarget = frand(-size, size);
    ShakeZTarget = frand(-zSize, zSize);
    ShakeLastXTarget = 0.0f;
    ShakeLastYTarget = 0.0f;
    ShakeLastZTarget = 0.0f;
    ShakeXCounter = 0.0f;
    ShakeYCounter = 0.0f;
    ShakeZCounter = 0.0f;
    time *= 0.5f;
    timeRange *= 0.5f;
    size *= 0.5f;
    zSize *= 0.5f;
    SecondaryShakeNextXTime = time + timeRange * frand(1.0f);
    SecondaryShakeNextYTime = time + timeRange * frand(1.0f);
    SecondaryShakeNextZTime = time + timeRange * frand(1.0f);
    SecondaryShakeXTarget = frand(-size, size);
    SecondaryShakeYTarget = frand(-size, size);
    SecondaryShakeZTarget = frand(-zSize, zSize);
    SecondaryShakeLastXTarget = 0.0f;
    SecondaryShakeLastYTarget = 0.0f;
    SecondaryShakeLastZTarget = 0.0f;
    SecondaryShakeXCounter = 0.0f;
    SecondaryShakeYCounter = 0.0f;
    SecondaryShakeZCounter = 0.0f;
    ShakingLastFrame = false;
    ShakeBlendOutTime = 0.0f;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateCameraShake__21cLookAtChaseAlgorithmbT1fff);

INCLUDE_ASM("camera/race/racealgorithms", doRaceCamFinalPhase__21cLookAtChaseAlgorithmb);
#ifdef SKIP_ASM
void cLookAtChaseAlgorithm::doRaceCamFinalPhase(bool snap)
{
    cRaceCamFinalPhaseData data;
    getRaceCamFinalPhaseData(&data);
    calcPitchHeading(false);
    if (data.DoPitchBlending) {
        updatePitchBlending(data.PitchBlendingMaxAngleUp, data.PitchBlendingMaxAngleDown,
                            data.PitchBlendingSmoothnessUp, data.PitchBlendingSmoothnessDown);
    }
    updateDebugCam();
    calcPose();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updatePitchBlending__21cLookAtChaseAlgorithmffff);
#ifdef SKIP_ASM
// The angle between two directions, 0 when either is too short (t4vect::angleInRadians in the PSP build,
// inlined here).
static inline float angleInRadians(const t4Vector& a, const t4Vector& b)
{
    float len = EA::Math::fSqrt((a * a) * (b * b));
    if (len < 0.001f) {
        return 0.0f;
    }
    float c = (a * b) / len;
    return 1.5707964f - EA::Math::fASin(-1.0f <= c ? EA::Math::fMin(c, 1.0f) : -1.0f);
}

// 95.44%: float register allocation only (see docs/problematic_functions.md).
// Eases Pitch toward its last value, using the up or the down smoothness. When the camera turns further than the
// allowed angle from where it looked at its target, the blend is weakened so it can catch up. The camera target is
// then moved to the point on the new look line nearest the rider.
void cLookAtChaseAlgorithm::updatePitchBlending(float maxAngleUp, float maxAngleDown, float smoothnessUp,
                                                float smoothnessDown)
{
    bool up = LastPitch < Pitch;
    float smoothness, maxAngle;
    if (up) {
        smoothness = smoothnessDown;
        maxAngle = maxAngleDown;
    } else {
        smoothness = smoothnessUp;
        maxAngle = maxAngleUp;
    }
    float oldPitch = Pitch;
    Pitch = smoothness * LastPitch + (1.0f - smoothness) * oldPitch;

    t4Vector toTarget = CamTargetPos - Position;
    t4Vector look;
    calcLookVectorFromPitchAndHeading(&look);
    float angle = angleInRadians(toTarget, look);

    float limit = maxAngle * 0.017453294f;
    float historyFactor;
    if (limit < angle) {
        historyFactor = smoothness / (angle / limit);
    } else {
        historyFactor = smoothness;
    }
    LastPitch = Pitch = historyFactor * LastPitch + (1.0f - historyFactor) * oldPitch;

    t4Vector newLook;
    calcLookVectorFromPitchAndHeading(&newLook);
    t4Vector offset = Target->getPosition() - Position;
    t4Vector along = newLook * ((offset * newLook) / (newLook * newLook));
    CamTargetPos = Position + along;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateDebugCam__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
void cLookAtChaseAlgorithm::updateDebugCam()
{
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setupInitialCamDir__21cLookAtChaseAlgorithmff);

INCLUDE_ASM("camera/race/racealgorithms", calcPitchHeading__21cLookAtChaseAlgorithmb);

INCLUDE_ASM("camera/race/racealgorithms", calcLookVectorFromPitchAndHeading__21cLookAtChaseAlgorithmP8t4Vector);

INCLUDE_ASM("camera/race/racealgorithms", snap__21cLookAtChaseAlgorithmi);

INCLUDE_ASM("camera/race/racealgorithms", snapCurrent__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// Snaps the camera onto the rider it is following.
void cLookAtChaseAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", calcPose__21cLookAtChaseAlgorithm);

INCLUDE_ASM("camera/race/racealgorithms", getPose__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
tPose cLookAtChaseAlgorithm::getPose()
{
    return CalculatedPose;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001673B8);

INCLUDE_ASM("camera/race/racealgorithms", func_001673F8);

INCLUDE_ASM("camera/race/racealgorithms", func_00167D88);

INCLUDE_ASM("camera/race/racealgorithms", func_00167D98);

INCLUDE_ASM("camera/race/racealgorithms", func_00167DA8);

INCLUDE_ASM("camera/race/racealgorithms", func_00167DB8);

