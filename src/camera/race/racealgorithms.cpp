#ifdef SKIP_ASM
#pragma implementation "pidfilter.h"
// The out-of-line copies of these headers' inlines (they follow this unit's static initialiser).
#pragma implementation "cameracontroller.h"
#pragma implementation "camera.h"
#pragma implementation "cameratarget.h"
// Retail also has copies of cameraalgorithms.h inlines here (the destructors at 0x167DE8-0x167F70),
// as well as in camera/trigger/triggeralgorithms.
#pragma implementation "cameraalgorithms.h"
#endif
#include "common.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "path/pathsys.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "ai/ai.h"
#include "animation/animmodel.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "confman/cfm_sav.h"
#include "worldpainter/worldpainterquery.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"
#include "confman/cmcamera.h"

#ifdef SKIP_ASM
// The world-to-camera axis swap that camera/camera's updateCamMat functions start from (unnamed; see
// docs/unnamed_symbols.md).
t4Matrix CamAxisFlip(0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

// Sets up camera.cpp's shake table before main (PSP name and type).
struct cCamShakeValuesTableStaticInitializer {
    cCamShakeValuesTableStaticInitializer() { initCamShakeValues(); }
};
static cCamShakeValuesTableStaticInitializer camShakeValuesTableStaticInitializer;

// The unit's own file static: a region type with every bit set (layer -1 = 0xFF, id 0xFFFFFF), the same as
// animation/gameanimmap's. No source name; a descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(-1, 0xFFFFFF);

eCamAlgoType cChaseCameraController::persistentPlayerChoiceType[2];

// Sets both views' remembered chase camera to the default (PSP type; the variable's name isn't in the debug
// info, see docs/unnamed_symbols.md).
struct cPersistentTypeInitializer {
    cPersistentTypeInitializer()
    {
        cChaseCameraController::persistentPlayerChoiceType[0] = CAMERA_ALGORITHM_CHASE_DEFAULT_3;
        cChaseCameraController::persistentPlayerChoiceType[1] = CAMERA_ALGORITHM_CHASE_DEFAULT_3;
    }
};
static cPersistentTypeInitializer persistentTypeInitializer;
#endif

INCLUDE_ASM("camera/race/racealgorithms", __15cChaseAlgorithm);
#ifdef SKIP_ASM
cChaseAlgorithm::cChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_GENERIC;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setTarget__15cChaseAlgorithmP18cRiderCameraTarget);
#ifdef SKIP_ASM
void cChaseAlgorithm::setTarget(cRiderCameraTarget* target)
{
    Target = target;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", __21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
cLookAtChaseAlgorithm::cLookAtChaseAlgorithm()
{
    Position = t4Vector::Origin;
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LOOKAT_GENERIC;
    Pitch = 0.0f;
    Heading = 0.0f;
    CamRoll = 0.0f;
    LastVelLookahead = t4Vector::Zero;
    LastDrop = 0.0f;
    LastDist = 200.0f;
    LastViewScalar = 1.0f;
    SecondsSinceLastHandplant = 10.0f;
    LastPitch = Pitch;
    LastHeight = Pitch;
    DoingHalfPipeCam = false;
    HalfPipeCamInitialized = false;
    FramesSinceHandplant = 5000;
    LastRailMove = t4Vector::Zero;
    LastHalfPipeMove = t4Vector::Zero;
    LastHalfPipeDistCorrection = t4Vector::Zero;
    View = EA::Math::kPi / 4.0f;
    TurningPIDFilter.setDerrivativeFactor(cfm_sav::Camera_Chase_Common_Direction_kTurningDerrivativeFactor_COMMON);
    TurningPIDFilter.setErrorHistoryFactor(cfm_sav::Camera_Chase_Common_Direction_kTurningErrorHistoryFactor_COMMON);
    TurningPIDFilter.setProportionFactor(cfm_sav::Camera_Chase_Common_Direction_kTurningProportionFactor_COMMON);
}
#endif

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

INCLUDE_ASM("camera/race/racealgorithms", renderDebugInfo__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// Named after the PSP function in this place (cLookAtChaseAlgorithm::renderDebugInfo); retail's debug drawing
// is compiled out.
void cLookAtChaseAlgorithm::renderDebugInfo() {}
#endif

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
    // c <? 1.0f rather than EA::Math::fMin: retail allocates the shared 1.0f like a plain min (updatePitchBlending).
    return 1.5707964f - EA::Math::fASin(-1.0f <= c ? c <? 1.0f : -1.0f);
}

#endif


INCLUDE_ASM("camera/race/racealgorithms", setupChaseData__21cLookAtChaseAlgorithmR11cChaseSetupffffffff);
#ifdef SKIP_ASM
// Fills setup with the rider's state for this frame. The horizontal velocity is smoothed, less so the more the rider
// moves up or down (a..d on most surfaces, e..h on powder, deep powder and impassable surfaces).
void cLookAtChaseAlgorithm::setupChaseData(cChaseSetup& setup, float minSmoothness, float maxSmoothness,
                                           float minVertical, float maxVertical, float powderMinSmoothness,
                                           float powderMaxSmoothness, float powderMinVertical,
                                           float powderMaxVertical)
{
    t4Vector velocity = Target->getVelocity();
    eMotionState motionState = Target->getRider()->getMotionState();
    if (~velocity < kph2cps(1.0f)) {
        velocity = LastOriginalVel;
    }
    LastOriginalVel = velocity;
    t4Vector horizontal = velocity;
    horizontal.z = 0.0f;
    t4Vector vertical = velocity - horizontal;
    t4Vector direction = velocity * velocity > 0.0f ? !velocity : t4Vector::Zero;
    float lo;
    float hi;
    float start;
    float end;
    eSurfaceType surface = Target->getSurfaceType();
    if (surface == eST_Snow_Powder || surface == eST_Snow_DeepPowder || surface == eST_Impassable) {
        lo = powderMinSmoothness;
        hi = powderMaxSmoothness;
        start = powderMinVertical;
        end = powderMaxVertical;
    } else {
        lo = minSmoothness;
        hi = maxSmoothness;
        start = minVertical;
        end = maxVertical;
    }
    float smoothness = lo + (hi - lo) * rampStep(start, end, EA::Math::fAbs(direction.z));
    if (motionState == MS_Air) {
        if (~horizontal < kph2cps(1.0f)) {
            horizontal = LastHorizontalVel;
        }
    }
    t4Vector smoothed;
    asymptote(smoothed, LastHorizontalVel, horizontal, smoothness);
    t4Vector moveVel = smoothed + vertical;
    setup.MotionState = motionState;
    setup.WipedOut = motionState == MS_Wipeout;
    setup.Handplanting = motionState == MS_Handplant;
    setup.Airborne = motionState == MS_Air;
    setup.RailSliding = motionState == MS_Railslide;
    setup.Boost = Target->getBoostWarp();
    setup.Crouch = Target->getCrouch();
    t4Vector velocityOut = moveVel;
    t4Vector position;
    position = Target->getPosition();
    setup.SavedPos = Position;
    setup.TPos = position;
    setup.TVel = velocityOut;
    setup.TargetSpeed = ~setup.TVel;
    float visualBoost;
    if (setup.Boost > 0.0f) {
        visualBoost = (setup.Boost + 1.0f) * 0.5f;
    } else {
        visualBoost = 0.0f;
    }
    setup.VisualBoost = visualBoost;
    Setup_Boost = setup.Boost;
    Setup_VisualBoost = setup.VisualBoost;
    Setup_IsTargetHandplanting = setup.Handplanting;
}
#endif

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
#ifdef SKIP_ASM
// Raises the look-at point: higher with speed (above 50 km/h), boost and crouching, smoothed.
// The smaller of a and b (g++ min operator, min.s). No PSP counterpart; retail needs the min inside an inline call
// to match (bulletin 388): the operator in place or fMin gives 97.90%.
static inline float updateCamTargetLate_min(float a, float b)
{
    return a <? b;
}

void cLookAtChaseAlgorithm::updateCamTargetLate(const cChaseSetup& setup, float baseHeight, float speedHeight,
                                                float crouchHeight, float boostHeight, float smoothness)
{
    float slowSpeed = kph2cps(50.0f);
    float overSpeed = setup.TargetSpeed - slowSpeed;
    overSpeed = 0.0f <= overSpeed ? overSpeed : 0.0f;
    float speed = updateCamTargetLate_min(overSpeed * (3600.0f / (70.0f * 100000.0f)), 1.0f);
    float crouch = setup.Airborne ? LastTargetCrouchFactor : setup.Crouch;
    LastTargetCrouchFactor = crouch;
    float height = smoothness * LastHeight
        + (1.0f - smoothness) * (baseHeight + speed * speedHeight + setup.Boost * boostHeight + crouchHeight * crouch);
    LastHeight = height;
    const t4Vector& zAxis = t4Vector::ZAxis;
    CamTargetPos += height * zAxis;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setupCamDirection__21cLookAtChaseAlgorithmR11cChaseSetup);
#ifdef SKIP_ASM
// Turns the camera towards the rider's direction of travel: the faster the rider turns (filtered), the more
// quickly the camera follows.
void cLookAtChaseAlgorithm::setupCamDirection(cChaseSetup& setup)
{
    t4Vector direction;
    if (setup.TargetSpeed > kph2cps(1.0f)) {
        t4Vector velocity = Target->getVelocity();
        if (velocity * velocity < 1.0f) {
            velocity = LastDirectionVel;
        }
        LastDirectionVel = velocity;
        float angle = angleInRadians(LastCamDir, LastDirectionVel);
        angle -= cfm_sav::Camera_Chase_Common_Direction_kTurningDeadZone_COMMON;
        angle = angle >? 0.0f; // g++ max/min: retail's max.s and min.s
        float turn = TurningPIDFilter.update(angle) * 2.521413f;
        turn = turn <? 1.0f;
        turn = turn >? 0.0f;
        float blend = (1.0f - turn) * 0.039464056f + cfm_sav::Camera_Chase_Common_Direction_kMinDirSmooth_COMMON;
        if (Target->getRider()->isOnHalfPipeCourse()) {
            blend = EA::Math::fSqrt(EA::Math::fSqrt(blend));
        }
        t4Vector travel = (1.0f / setup.TargetSpeed) * setup.TVel;
        asymptote(direction, LastCamDir, travel, blend);
    } else {
        direction = LastCamDir;
    }
    direction.normalizeInPlace();
    setup.CameraDirection = direction;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateFollowDistance__21cLookAtChaseAlgorithmRC11cChaseSetupfffffff);
#ifdef SKIP_ASM
// Puts the camera behind the look-at point: further back the faster the rider goes (1 to 5 times the base distance),
// with a kick when the boost grows, smoothed at one rate closing in and another pulling away.
void cLookAtChaseAlgorithm::updateFollowDistance(const cChaseSetup& setup, float baseDist, float speedDist,
                                                 float minSpeed, float boostKick, float kickDecay,
                                                 float smoothnessAway, float smoothnessCloser)
{
    t4Vector direction = setup.CameraDirection;
    float overSpeed = setup.TargetSpeed;
    overSpeed -= minSpeed;
    if (overSpeed < 0.0f) {
        overSpeed = 0.0f;
    }
    float dist = baseDist + speedDist * (overSpeed * 0.0001f) * EA::Math::fSqrt(overSpeed);
    dist = 5.0f * baseDist <? (dist >? baseDist); // g++ min/max operators; fMin/fMax don't match here
    if (LastBoostWarp < setup.Boost) {
        ExtraBoostDist = boostKick * EA::Math::fSqrt(setup.Boost);
    }
    LastBoostWarp = setup.Boost;
    ExtraBoostDist = (ExtraBoostDist - kickDecay) >? 0.0f; // g++ max operator; fMax does not match here
    dist += ExtraBoostDist;
    const float& smoothness = dist < LastDist ? smoothnessCloser : smoothnessAway;
    LastDist = smoothness * LastDist + (1.0f - smoothness) * dist;
    direction *= LastDist / ~direction;
    Position = CamTargetPos - direction;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateLateralShift__21cLookAtChaseAlgorithmRC11cChaseSetupff);
#ifdef SKIP_ASM
// Slides the camera sideways by a fraction of its distance, taking the look-at point part of the way.
void cLookAtChaseAlgorithm::updateLateralShift(const cChaseSetup& setup, float shift, float targetShift)
{
    float minLength = 0.0f;
    t4Vector look = CamTargetPos - Position;
    const t4Vector& zAxis = t4Vector::ZAxis;
    t4Vector side = zAxis % look;
    float sideLength = ~side;
    if (minLength < sideLength) {
        side *= shift * ~look / sideLength;
        Position += side;
        CamTargetPos += side * targetShift;
    }
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateDropWithSpeed__21cLookAtChaseAlgorithmRC11cChaseSetupfffff);
#ifdef SKIP_ASM
// Lowers the camera with speed, offset by crouching or boost, smoothed.
// 98.20%: float register choice only (docs/problematic_functions.md).
void cLookAtChaseAlgorithm::updateDropWithSpeed(const cChaseSetup& setup, float speedDrop, float baseRise,
                                                float boostDrop, float crouchDrop, float smoothness)
{
    float slowSpeed = kph2cps(50.0f);
    float overSpeed = setup.TargetSpeed - slowSpeed;
    overSpeed = 0.0f <= overSpeed ? overSpeed : 0.0f;
    float factor;
    float fastSpeed = kph2cps(30.0f);
    if (fastSpeed <= setup.TargetSpeed) {
        if (setup.TargetSpeed <= kph2cps(60.0f)) {
            factor = (setup.TargetSpeed - fastSpeed) / fastSpeed;
        } else {
            factor = 1.0f;
        }
    } else {
        factor = 0.0f;
    }
    float curve = factor * factor;
    if (setup.Airborne) {
        crouchDrop = LastCrouchFactor;
    } else {
        crouchDrop = curve * crouchDrop * (setup.Crouch - 0.5f);
    }
    LastCrouchFactor = crouchDrop;
    float drop = speedDrop * (overSpeed * 0.0001f) * EA::Math::fSqrt(overSpeed) - baseRise
        + (crouchDrop >? boostDrop * EA::Math::fSqrt(setup.Boost)); // g++ max operator: 96.2%, fMax 91.2%
    LastDrop = smoothness * LastDrop + (1.0f - smoothness) * drop;
    const t4Vector& zAxis = t4Vector::ZAxis;
    Position -= LastDrop * zAxis;
    verify();
}
#endif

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

#ifdef SKIP_ASM
// Moves current toward target, keeping smoothness of the old value, and returns the new value (a global helper in the
// PSP build).
static inline float asymptote(float& current, float target, float smoothness)
{
    current = smoothness * current + (1.0f - smoothness) * target;
    return current;
}

// 3t^2 - 2t^3, held at 1 (a global helper in the PSP build; scriptcontroller.cpp has the same static copy, to be
// shared once #3292, which edits that file, has landed).
static inline float smoothStep_0_to_1(const float t)
{
    float s = 3.0f * (t * t) - 2.0f * (t * t) * t;
    if (s > 1.0f) {
        s = 1.0f;
    }
    return s;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateHandplant__21cLookAtChaseAlgorithmRC11cChaseSetupffffffff);
#ifdef SKIP_ASM
// Holds the look direction while handplanting, then blends the camera back to its chase position over blendTime
// seconds; raises the camera while handplanting and lets the rise decay afterwards.
void cLookAtChaseAlgorithm::updateHandplant(const cChaseSetup& setup, float a, float b, float c, float blendTime,
                                            float rise, float riseSmoothness, float riseDecay, float h)
{
    if (setup.Handplanting) {
        LastHandplantLook = CamTargetPos - Position;
        SecondsSinceLastHandplant = 0.0f;
    } else if (SecondsSinceLastHandplant < 5.0f) {
        SecondsSinceLastHandplant += 1.0f / 60.0f;
        if (SecondsSinceLastHandplant < blendTime) {
            float blend = smoothStep_0_to_1(SecondsSinceLastHandplant / blendTime);
            Position = (1.0f - blend) * (CamTargetPos - LastHandplantLook) + blend * Position;
        }
    }
    LastRiderPos = setup.TPos;
    float handplantRise;
    if (setup.Handplanting) {
        handplantRise = riseSmoothness * LastHandplantRise + (1.0f - riseSmoothness) * rise;
    } else {
        handplantRise = riseDecay * LastHandplantRise;
    }
    LastHandplantRise = handplantRise;
    Position.z += handplantRise;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001635C0__Fv);
#ifdef SKIP_ASM
void func_001635C0() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001635C8__Fv);
#ifdef SKIP_ASM
float func_001635C8()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001635D8__Fv);
#ifdef SKIP_ASM
int func_001635D8()
{
    return 0;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001635E0__Fv);
#ifdef SKIP_ASM
int func_001635E0()
{
    return 0;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getLastPositionCSI__Fv);
#ifdef SKIP_ASM
// The splines the air and half pipe cameras evaluated last, null when they didn't (debug getters).
extern cCubicSplineInterpolant* positionCSI;
extern cCubicSplineInterpolant* targetCSI;
extern cCubicSplineInterpolant* halfpipeAngleCSI;

cCubicSplineInterpolant* getLastPositionCSI()
{
    return positionCSI;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getLastTargetCSI__Fv);
#ifdef SKIP_ASM
cCubicSplineInterpolant* getLastTargetCSI()
{
    return targetCSI;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateAirCam__21cLookAtChaseAlgorithmRC11cChaseSetupffff);
#ifdef SKIP_ASM
// Set while the air camera's curves run, with the two curves they read (unnamed debug globals; see
// getLastPositionCSI/getLastTargetCSI above).
extern int splineReady;

// Adds the jump camera's vertical swoop: at take-off builds height curves for the look-at point and the eye (13 keys
// over 4 s for a full air, the same keys stretched over the predicted air time once it is known), plays them while
// airborne and lets them decay by AirExitSmoothness after landing. fullScalar scales the full-air curves, blendTime is
// how long the air curves take to take over from them, amplitude scales both and exitSmoothness is the landing decay
// after long airs.
void cLookAtChaseAlgorithm::updateAirCam(const cChaseSetup& setup, float fullScalar, float blendTime, float amplitude,
                                         float exitSmoothness)
{
    float dist = ~(CamTargetPos - Position);
    if (setup.Airborne && !DoingHalfPipeCam) {
        float start = 0.0f;
        if (--AirCamSetupCountdown > 0 && Target->isAirPredictorDone()) {
            start = (16 - AirCamSetupCountdown) * (1.0f / 60.0f);
            AirCamSetupCountdown = 0;
        }
        if (AirCamSetupCountdown == 14) {
            FullAirCamTimeInAir = 1.0f / 60.0f;
            float jump = rampStep(300.0f, 500.0f, Target->getVerticalJump());
            float amp = amplitude * fullScalar * jump;
            VerticalJumpFactor = jump;
            if (0.0f < amp) {
                FullAirTargetSpline.initAsNatural(13);
                FullAirTargetSpline.addPoint(0.0f, 0.0f);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X1, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y1);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X2, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y2);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X3, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y3);
                FullAirTargetSpline.addPoint(1.33f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y4);
                FullAirTargetSpline.addPoint(1.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y5);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X6, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y6);
                FullAirTargetSpline.addPoint(2.33f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y7);
                FullAirTargetSpline.addPoint(2.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y8);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X9, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y9);
                FullAirTargetSpline.addPoint(cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X10, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y10);
                FullAirTargetSpline.addPoint(3.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y11);
                FullAirTargetSpline.addPoint(4.0f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y12);
                FullAirPositionSpline.initAsNatural(13);
                FullAirPositionSpline.addPoint(0.0f, 0.0f);
                FullAirPositionSpline.addPoint(0.33f, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y1);
                FullAirPositionSpline.addPoint(0.66f, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y2);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X3, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y3);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X4, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y4);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X5, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y5);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X6, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y6);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X7, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y7);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X8, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y8);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X9, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y9);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X10, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y10);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X11, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y11);
                FullAirPositionSpline.addPoint(cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X12, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y12);
                AirCamMaxTime = 4.0f;
                ApplyingFullAirFunc = true;
                AirSplineScalar = 1.0f;
                AirTimeScalar = 1.0f;
                HitGroundSinceStartingAirFunc = false;
            }
        }
        if (AirCamSetupCountdown == 0) {
            AirCamTimeInAir = start;
            float totalTime = Target->getTotalAirTime();
            float airTime = totalTime * 0.25f;
            float weight; // smoothStep(1.7, 2.8, totalTime) in the PSP build
            if (1.7f <= totalTime) {
                if (totalTime <= 2.8f) {
                    float t = (totalTime - 1.7f) / (2.8f - 1.7f);
                    float tSquared = t * t;
                    weight = tSquared * 3.0f - (t + t) * tSquared;
                    if (weight > 1.0f) {
                        weight = 1.0f;
                    }
                } else {
                    weight = 1.0f;
                }
            } else {
                weight = 0.0f;
            }
            float amp = weight * amplitude * VerticalJumpFactor;
            if (0.0f < amp) {
                AirTargetSpline.initAsNatural(13);
                AirTargetSpline.addPoint(0.0f, 0.0f);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X1, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y1);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X2, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y2);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X3, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y3);
                AirTargetSpline.addPoint(airTime * 1.33f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y4);
                AirTargetSpline.addPoint(airTime * 1.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y5);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X6, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y6);
                AirTargetSpline.addPoint(airTime * 2.33f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y7);
                AirTargetSpline.addPoint(airTime * 2.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y8);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X9, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y9);
                AirTargetSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_X10, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y10);
                AirTargetSpline.addPoint(airTime * 3.66f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y11);
                AirTargetSpline.addPoint(airTime * 4.0f, amp * cfm_sav::Camera_Chase_Air_AirTarget_airTarget_Y12);
                AirPositionSpline.initAsNatural(13);
                AirPositionSpline.addPoint(0.0f, 0.0f);
                AirPositionSpline.addPoint(airTime * 0.33f, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y1);
                AirPositionSpline.addPoint(airTime * 0.66f, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y2);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X3, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y3);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X4, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y4);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X5, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y5);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X6, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y6);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X7, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y7);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X8, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y8);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X9, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y9);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X10, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y10);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X11, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y11);
                AirPositionSpline.addPoint(airTime * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_X12, amp * cfm_sav::Camera_Chase_Air_AirPosition_airPosition_Y12);
                ApplyingAirFunc = true;
                AirSplineScalar = 1.0f;
                AirTimeScalar = 1.0f;
                AirCamMaxTime = totalTime;
                HitGroundSinceStartingAirFunc = false;
            }
        }
    }
    if (ApplyingFullAirFunc) {
        if (4.0f - 1.0f / 60.0f <= FullAirCamTimeInAir) {
            FullAirCamTimeInAir = 4.0f;
        } else {
            FullAirCamTimeInAir = (FullAirCamTimeInAir + 1.0f / 60.0f) <? 4.0f; // g++ minimum (min.s)
        }
        float position = AirSplineScalar * FullAirPositionSpline.evaluate(AirTimeScalar * FullAirCamTimeInAir);
        float target = AirSplineScalar * FullAirTargetSpline.evaluate(AirTimeScalar * FullAirCamTimeInAir);
        LastFullAirPositionDelta = position;
        LastFullAirTargetDelta = target;
    }
    if (ApplyingAirFunc) {
        if (AirCamMaxTime - 1.0f / 60.0f <= AirCamTimeInAir) {
            AirCamTimeInAir = AirCamMaxTime;
        } else {
            AirCamTimeInAir = (AirCamTimeInAir + 1.0f / 60.0f) <? AirCamMaxTime; // g++ minimum (min.s)
        }
        float position = AirSplineScalar * AirPositionSpline.evaluate(AirTimeScalar * AirCamTimeInAir);
        float target = AirSplineScalar * AirTargetSpline.evaluate(AirTimeScalar * AirCamTimeInAir);
        LastAirPositionDelta = position;
        LastAirTargetDelta = target;
        splineReady = 1;
        positionCSI = &AirPositionSpline;
        targetCSI = &AirTargetSpline;
    } else {
        splineReady = 0;
        positionCSI = 0;
        targetCSI = 0;
    }
    if (!setup.Airborne) {
        if (!HitGroundSinceStartingAirFunc) {
            float fullFraction = rampStep(1.2f, 2.2f, FullAirCamTimeInAir);
            AirExitSmoothness = fullFraction * exitSmoothness + (1.0f - fullFraction) * 0.93f;
            float landingAngle = Target->getLandingAngle();
            float harder = AirExitSmoothness + (1.0f - AirExitSmoothness) * 0.5f;
            float impact = rampStep(1.05f, 1.4f, landingAngle);
            AirExitSmoothness = impact * harder + (1.0f - impact) * AirExitSmoothness;
        }
        ApplyingAirFunc = false;
        HitGroundSinceStartingAirFunc = true;
        ApplyingFullAirFunc = false;
    }
    if (HitGroundSinceStartingAirFunc) {
        LastAirTargetDelta *= AirExitSmoothness;
        LastAirPositionDelta *= AirExitSmoothness;
        LastFullAirTargetDelta *= AirExitSmoothness;
        LastFullAirPositionDelta *= AirExitSmoothness;
    }
    float blend;
    if (ApplyingAirFunc) {
        blend = (AirCamTimeInAir / blendTime) <? 1.0f; // g++ minimum (min.s)
    } else {
        blend = 0.0f;
    }
    float scale = ~(CamTargetPos - Position) * (1.0f / 300.0f);
    float fullTarget = scale * LastFullAirTargetDelta;
    float airTarget = scale * LastAirTargetDelta;
    float targetDelta = blend * airTarget + (1.0f - blend) * fullTarget;
    float fullPosition = scale * LastFullAirPositionDelta;
    float airPosition = scale * LastAirPositionDelta;
    float positionDelta = blend * airPosition + (1.0f - blend) * fullPosition;
    CamTargetPos += targetDelta * t4Vector::ZAxis;
    Position += positionDelta * t4Vector::ZAxis;
    verify();
    t4Vector look = CamTargetPos - Position;
    look *= (dist >? 50.0f) / ~look; // makeLength in the PSP build; g++ maximum
    Position = CamTargetPos - look;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateViewCam__21cLookAtChaseAlgorithmRC11cChaseSetupffff);
#ifdef SKIP_ASM
// Moves the camera smoothly to a view offset while the rider is on a flex rail: back along the look, up, and to the
// side.
void cLookAtChaseAlgorithm::updateViewCam(const cChaseSetup& setup, float sideDist, float backDist, float upDist,
                                          float smoothness)
{
    bool onFlexRail = Target->isRidingFlexRail();
    t4Vector look = Position - CamTargetPos;
    float target = onFlexRail ? 1.0f : 0.0f;
    float factor = asymptote(ViewCamLastFactor, target, smoothness);
    t4Vector move = factor * backDist * !look;
    move.z += factor * upDist;
    const t4Vector& zAxis = t4Vector::ZAxis;
    t4Vector side = zAxis % move;
    if (side * side > 0.0f) {
        side *= factor * sideDist / ~side;
    }
    Position += move + side;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateSlowSpeedCam__21cLookAtChaseAlgorithmRC11cChaseSetupfff);
#ifdef SKIP_ASM
// Below a speed (and not airborne or handplanting), blends the camera toward the look it had when it slowed down,
// over blendInTime seconds, and back out over blendOutTime seconds.
void cLookAtChaseAlgorithm::updateSlowSpeedCam(const cChaseSetup& setup, float slowSpeed, float blendInTime,
                                               float blendOutTime)
{
    bool slow = cps2kph(setup.TargetSpeed) < slowSpeed && !setup.Airborne && !setup.Handplanting;
    if (SlowCamState == CABS_FullyOut && slow) {
        SlowCamState = CABS_BlendingIn;
        SlowCamBlend = 0.0f;
        SlowCamEnterLook = CamTargetPos - Position;
    } else if (SlowCamState == CABS_FullyIn && !slow) {
        SlowCamState = CABS_BlendingOut;
        SlowCamBlend = 1.0f;
    } else if (SlowCamState == CABS_BlendingIn && !slow) {
        SlowCamState = CABS_BlendingOut;
    } else if (SlowCamState == CABS_BlendingOut && slow) {
        SlowCamState = CABS_BlendingIn;
    }
    if (SlowCamState == CABS_BlendingIn) {
        SlowCamBlend = EA::Math::fMin(SlowCamBlend + (1.0f / 60.0f) / blendInTime, 1.0f);
        if (SlowCamBlend == 1.0f) {
            SlowCamState = CABS_FullyIn;
        }
    } else if (SlowCamState == CABS_BlendingOut) {
        SlowCamBlend = EA::Math::fMax(SlowCamBlend - (1.0f / 60.0f) / blendOutTime, 0.0f);
        if (SlowCamBlend == 0.0f) {
            SlowCamState = CABS_FullyOut;
        }
    }
    if (SlowCamState != CABS_FullyOut) {
        float blend = smoothStep_0_to_1(SlowCamBlend);
        t4Vector look = CamTargetPos - Position;
        t4Vector newLook = (1.0f - blend) * look + blend * SlowCamEnterLook;
        newLook *= (0.5f * ~look + 0.5f * ~newLook) / ~newLook; // makeLength in the PSP build
        CamTargetPos = (1.0f - blend) * CamTargetPos + blend * setup.TPos;
        Position = CamTargetPos - newLook;
    }
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateRailCam__21cLookAtChaseAlgorithmRC11cChaseSetupff);
#ifdef SKIP_ASM
// Follows the rider along a rail: moves the camera towards the spot behind the target, smoothing the move.
void cLookAtChaseAlgorithm::updateRailCam(const cChaseSetup& setup, float height, float smoothness)
{
    t4Vector newPos;
    if (setup.TargetSpeed > 0.0f) {
        t4Vector move = CamTargetPos - Position;
        float dist = ~move;
        move = setup.TVel;
        move *= dist / ~move; // makeLength in the PSP build
        move -= height * t4Vector::ZAxis;
        newPos = CamTargetPos - move;
    } else {
        newPos = Position;
    }
    t4Vector move = newPos - Position;
    t4Vector railMove = setup.RailSliding ? move : t4Vector::Zero;
    t4Vector smoothed;
    LastRailMove = smoothed = LastRailMove * smoothness + railMove * (1.0f - smoothness);
    Position += smoothed;
    verify();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00164868__Fv);
#ifdef SKIP_ASM
int func_00164868()
{
    return 0;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getLastHalfpipeAngleCSI__Fv);
#ifdef SKIP_ASM
cCubicSplineInterpolant* getLastHalfpipeAngleCSI()
{
    return halfpipeAngleCSI;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateHalfPipeCam__21cLookAtChaseAlgorithmRC11cChaseSetupf);
#ifdef SKIP_ASM
// Set while the half pipe camera's swing evaluates its curve (unnamed debug global; see func_001635F8 above).
extern int halfpipeSplineReady;

// The part of v along onto (t4vect::projectedOnto in the PSP build, inlined here).
static inline t4Vector projectedOnto(const t4Vector& v, const t4Vector& onto)
{
    return ((v * onto) / (onto * onto)) * onto;
}

// Swings the eye around the rider through a half pipe air, then blends it back to the chase pose over blendOutTime
// seconds. Once the target's air predictor is done it mirrors the inbound look about the half pipe's normal, bends
// it toward the wall and builds the swing's ease curve; during the air the inbound look turns toward the exit look
// along that curve. Afterwards the eye is kept at least 60% of its starting distance from the target.
void cLookAtChaseAlgorithm::updateHalfPipeCam(const cChaseSetup& setup, float blendOutTime)
{
    halfpipeSplineReady = 0;
    t4Vector startLook = CamTargetPos - Position;
    t4Vector startPosition = Position;
    if (DoingHalfPipeCam) {
        if (!HalfPipeCamInitialized) {
            HalfPipeInitWait += 1.0f / 60.0f;
            if (Target->isAirPredictorDone()) {
                HalfPipeInboundLook = CamTargetPos - Position;
                float dist = ~HalfPipeInboundLook;
                HalfPipeTimeToLand = 2.3f <= Target->getTotalAirTime() - HalfPipeInitWait
                                         ? Target->getTotalAirTime() - HalfPipeInitWait
                                         : 2.3f;
                HalfPipeBlendOutTimeLeft = blendOutTime;
                HalfPipeTimeInAir = 0.0f;
                const t4Vector& normal = Target->getHalfPipeNormal();
                t4Vector side = t4Vector::ZAxis % normal;
                side.normalizeInPlace();
                if (side * setup.TVel < 0.0f) {
                    side *= -1.0f;
                }
                side *= dist / ~side; // makeLength in the PSP build
                HalfPipeExitLook = HalfPipeInboundLook - 2.0f * projectedOnto(HalfPipeInboundLook, normal);
                HalfPipeExitLook.z = -HalfPipeExitLook.z;
                if (HalfPipeExitLook * HalfPipeExitLook <= 0.0f) {
                    HalfPipeExitLook = side;
                }
                HalfPipeExitLook *= 0.8f;
                HalfPipeExitLook += 0.2f * side;
                HalfPipeExitLook *= dist / ~HalfPipeExitLook; // makeLength in the PSP build
                HalfPipeFullOut = projectedOnto(HalfPipeExitLook, normal);
                t4Vector lateral = HalfPipeExitLook - HalfPipeFullOut;
                if (lateral * lateral < 40000.0f) {
                    lateral.z = 0.0f;
                    float length = ~lateral;
                    if (1.0f < length) {
                        lateral *= 200.0f / length;
                        HalfPipeExitLook += lateral;
                        HalfPipeExitLook -= 100.0f * t4Vector::ZAxis;
                    }
                }
                HalfPipeRotator = HalfPipeInboundLook % HalfPipeExitLook;
                HalfPipeRotator.normalizeInPlace();
                HalfPipeRotatorAngle = angleInRadians(HalfPipeInboundLook, HalfPipeExitLook);
                HalfPipeAngleSpline.initAsClamped(9, 0.0f, 0.0f);
                HalfPipeAngleSpline.addPoint(0.0f, 0.0f);
                HalfPipeAngleSpline.addPoint(0.125f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y1);
                HalfPipeAngleSpline.addPoint(0.25f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y2);
                HalfPipeAngleSpline.addPoint(0.375f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y3);
                HalfPipeAngleSpline.addPoint(0.5f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y4);
                HalfPipeAngleSpline.addPoint(0.625f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y5);
                HalfPipeAngleSpline.addPoint(0.75f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y6);
                HalfPipeAngleSpline.addPoint(0.875f, cfm_sav::Camera_Chase_Air_Halfpipe_kHalfPipe_Y7);
                HalfPipeAngleSpline.addPoint(1.0f, 1.0f);
                HalfPipeCamInitialized = true;
            }
        }
        if (HalfPipeCamInitialized) {
            HalfPipeTimeInAir += 1.0f / 60.0f;
            if (HalfPipeTimeInAir < HalfPipeTimeToLand) {
                float timeFraction = HalfPipeTimeInAir / HalfPipeTimeToLand;
                halfpipeSplineReady = 1;
                halfpipeAngleCSI = &HalfPipeAngleSpline;
                float fraction = HalfPipeAngleSpline.evaluate(timeFraction);
                tquat rotation;
                {
                    tquat axisAngle;
                    axisAngle.setAxisAngle(HalfPipeRotator, fraction * HalfPipeRotatorAngle);
                    rotation = axisAngle;
                }
                HalfPipeNewLook = rotation.xform(HalfPipeInboundLook);
                HalfPipeOut = fraction * HalfPipeFullOut;
            }
            float blend = (HalfPipeTimeInAir / (HalfPipeTimeToLand * 0.3f)) <? 1.0f >? 0.0f;
            blend = smoothStep_0_to_1(blend);
            CamTargetPos = (1.0f - blend) * CamTargetPos + blend * setup.TPos;
            Position = CamTargetPos - HalfPipeNewLook + HalfPipeOut;
        }
    } else if (0.0f < HalfPipeBlendOutTimeLeft) {
        float timeLeft = (HalfPipeBlendOutTimeLeft - 1.0f / 60.0f) >? 0.0f; // g++ maximum
        float fraction = timeLeft / blendOutTime;
        HalfPipeBlendOutTimeLeft = timeLeft;
        fraction = smoothStep_0_to_1(fraction);
        t4Vector oldTarget = CamTargetPos;
        CamTargetPos = (1.0f - fraction) * CamTargetPos + fraction * setup.TPos;
        Position = (1.0f - fraction) * Position + fraction * (setup.TPos - HalfPipeNewLook + HalfPipeOut);
        HalfPipeBlendOutLastLook = CamTargetPos - Position;
        HalfPipeBlendOutLastTargetDelta = CamTargetPos - oldTarget;
        HalfPipeCrossBlendFullTime = HalfPipeCrossBlendTime = HalfPipeBlendOutTimeLeft;
    }
    if (DoingHalfPipeCam && 0.0f < HalfPipeCrossBlendTime && 0.0f < HalfPipeCrossBlendFullTime) {
        float timeLeft = (HalfPipeCrossBlendTime - 1.0f / 60.0f) >? 0.0f; // g++ maximum
        float fraction = timeLeft / HalfPipeCrossBlendFullTime;
        HalfPipeCrossBlendTime = timeLeft;
        fraction = smoothStep_0_to_1(fraction);
        t4Vector look = CamTargetPos - Position;
        t4Vector blendedLook = fraction * HalfPipeBlendOutLastLook + (1.0f - fraction) * look;
        CamTargetPos += fraction * HalfPipeBlendOutLastTargetDelta;
        Position = CamTargetPos - blendedLook;
    }
    t4Vector look = CamTargetPos - Position;
    float minDist = ~startLook * 0.6f;
    float length = ~look;
    if (length < minDist) {
        if (1.0f < length) {
            look *= minDist / length;
            Position = CamTargetPos - look;
        } else {
            Position = startPosition;
        }
    }
    verify();
}
#endif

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
#ifdef SKIP_ASM
// 0 below lo, 1 above hi, and the smoothed fraction of the way to hi in between (a global helper in the PSP build,
// through smoothTransition). Retail divides by hi alone, so it is only right for lo = 0, which every caller passes.
static inline float smoothStep(const float lo, const float hi, const float x)
{
    if (lo <= x) {
        if (x <= hi) {
            float t = x / hi;
            float s = 3.0f * (t * t) - 2.0f * t * (t * t);
            if (s > 1.0f) {
                s = 1.0f;
            }
            return s;
        }
        return 1.0f;
    }
    return 0.0f;
}

// Shakes the look-at point: each axis blends between random targets picked at random intervals, plus a secondary
// shake at half the time and size. When the shake stops it fades out over two seconds. With useDistance, the size
// grows with the distance to the target, up to 150. On the PS2 only the main shake's counters advance.
void cLookAtChaseAlgorithm::updateCameraShake(bool shaking, bool useDistance, float base, float spread,
                                              float variance)
{
    const float kBlendOutTime = 2.0f;
    if (shaking) {
        ShakeBlendOutTime = 0.0f;
    } else if (ShakingLastFrame) {
        ShakeBlendOutTime = kBlendOutTime;
    }
    ShakingLastFrame = shaking;
    if (ShakeBlendOutTime > 0.0f) {
        ShakeBlendOutTime = (ShakeBlendOutTime - 1.0f / 60.0f) >? 0.0f; // g++ max operator; fMax does not match here
    }
    float blend = ShakeBlendOutTime > 0.0f ? ShakeBlendOutTime / kBlendOutTime : 1.0f;
    if (!shaking && !(ShakeBlendOutTime > 0.0f)) {
        return;
    }
    ShakeXCounter += 1.0f / 60.0f;
    ShakeYCounter += 1.0f / 60.0f;
    ShakeZCounter += 1.0f / 60.0f;
    if (ShakeXCounter > ShakeNextXTime) {
        ShakeNextXTime = base + spread * frand(1.0f);
        ShakeLastXTarget = ShakeXTarget;
        ShakeXTarget = frand(-variance, variance);
        ShakeXCounter -= ShakeNextXTime;
    }
    if (ShakeYCounter > ShakeNextYTime) {
        ShakeNextYTime = base + spread * frand(1.0f);
        ShakeLastYTarget = ShakeYTarget;
        ShakeYTarget = frand(-variance, variance);
        ShakeYCounter -= ShakeNextYTime;
    }
    float zVariance = variance * 1.6f;
    if (ShakeZCounter > ShakeNextZTime) {
        ShakeNextZTime = base + spread * frand(1.0f);
        ShakeLastZTarget = ShakeZTarget;
        ShakeZTarget = frand(-zVariance, zVariance);
        ShakeZCounter -= ShakeNextZTime;
    }
    float secondaryVariance = variance * 0.5f;
    float secondaryBase = base * 0.5f;
    float secondarySpread = spread * 0.5f;
    zVariance *= 0.5f;
    if (SecondaryShakeXCounter > SecondaryShakeNextXTime) {
        SecondaryShakeNextXTime = secondaryBase + secondarySpread * frand(1.0f);
        SecondaryShakeLastXTarget = SecondaryShakeXTarget;
        SecondaryShakeXTarget = frand(-secondaryVariance, secondaryVariance);
        SecondaryShakeXCounter -= SecondaryShakeNextXTime;
    }
    if (SecondaryShakeYCounter > SecondaryShakeNextYTime) {
        SecondaryShakeNextYTime = secondaryBase + secondarySpread * frand(1.0f);
        SecondaryShakeLastYTarget = SecondaryShakeYTarget;
        SecondaryShakeYTarget = frand(-secondaryVariance, secondaryVariance);
        SecondaryShakeYCounter -= SecondaryShakeNextYTime;
    }
    if (SecondaryShakeZCounter > SecondaryShakeNextZTime) {
        SecondaryShakeNextZTime = secondaryBase + secondarySpread * frand(1.0f);
        SecondaryShakeLastZTarget = SecondaryShakeZTarget;
        SecondaryShakeZTarget = frand(-zVariance, zVariance);
        SecondaryShakeZCounter -= SecondaryShakeNextZTime;
    }
    float x = smoothStep(0.0f, ShakeNextXTime, ShakeXCounter);
    float y = smoothStep(0.0f, ShakeNextYTime, ShakeYCounter);
    float z = smoothStep(0.0f, ShakeNextZTime, ShakeZCounter);
    float secondaryX = smoothStep(0.0f, SecondaryShakeNextXTime, SecondaryShakeXCounter);
    float secondaryY = smoothStep(0.0f, SecondaryShakeNextYTime, SecondaryShakeYCounter);
    float secondaryZ = smoothStep(0.0f, SecondaryShakeNextZTime, SecondaryShakeZCounter);
    float shakeX = x * ShakeXTarget + (1.0f - x) * ShakeLastXTarget;
    float shakeY = y * ShakeYTarget + (1.0f - y) * ShakeLastYTarget;
    float shakeZ = z * ShakeZTarget + (1.0f - z) * ShakeLastZTarget;
    shakeX += secondaryX * SecondaryShakeXTarget + (1.0f - secondaryX) * SecondaryShakeLastXTarget;
    shakeY += secondaryY * SecondaryShakeYTarget + (1.0f - secondaryY) * SecondaryShakeLastYTarget;
    shakeZ += secondaryZ * SecondaryShakeZTarget + (1.0f - secondaryZ) * SecondaryShakeLastZTarget;
    float size;
    if (useDistance && ~(CamTargetPos - Position) <= 150.0f) {
        size = ~(CamTargetPos - Position) * 0.1f;
    } else {
        size = 15.0f;
    }
    CamTargetPos += (blend * size) * t4Vector(shakeX, shakeY, shakeZ, 0.0f);
}
#endif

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
#ifdef SKIP_ASM
void cLookAtChaseAlgorithm::setupInitialCamDir(float behind, float above)
{
    LastCamDir = behind * Target->getFront();
    const t4Vector& zAxis = t4Vector::ZAxis;
    LastCamDir -= above * zAxis;
    LastCamDir.normalizeInPlace();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", calcPitchHeading__21cLookAtChaseAlgorithmb);
#ifdef SKIP_ASM
// Sets Pitch and Heading from the direction to the look-at point.
void cLookAtChaseAlgorithm::calcPitchHeading(bool snap)
{
    float& heading = Heading;
    t4Vector toTarget = CamTargetPos - Position;
    t4Vector look = toTarget;
    float height = look.z;
    look.z = 0.0f;
    float length = ~look;
    Pitch = -EA::Math::fATan(height / length);
    if (0.0f < length) {
        heading = 0.0f < look * t4Vector::YAxis ? angleInRadians(look, t4Vector::XAxis)
                                                : 6.2831855f - angleInRadians(look, t4Vector::XAxis);
    } else {
        Heading = 0.0f;
    }
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", calcLookVectorFromPitchAndHeading__21cLookAtChaseAlgorithmP8t4Vector);
#ifdef SKIP_ASM
// The camera's look direction: the X axis turned by the pitch about Y, then by the heading about Z.
void cLookAtChaseAlgorithm::calcLookVectorFromPitchAndHeading(t4Vector* look)
{
    t4Matrix rotation;
    rotation.setIdentity();
    rotation.preRotate(t4Vector::YAxis, -Pitch);
    rotation.preRotate(t4Vector::ZAxis, -Heading);
    *look = rotation.getXAxis();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", snap__21cLookAtChaseAlgorithmi);
#ifdef SKIP_ASM
// Puts the camera straight behind the rider for this view and resets all the smoothing state.
void cLookAtChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex != Target->getRider()->getAIIndex()) {
        return;
    }
    t4Vector front = Target->getFront();
    t4Vector velocity = Target->getVelocity();
    LastViewScalar = 1.0f;
    SecondsSinceLastHandplant = 10.0f;
    FramesSinceHandplant = 5000;
    LastHeight = 0.0f;
    DoingHalfPipeCam = false;
    HalfPipeCamInitialized = false;
    LastRailMove = t4Vector::Zero;
    LastHalfPipeMove = t4Vector::Zero;
    LastHalfPipeDistCorrection = t4Vector::Zero;
    LastCamDir = front;
    LastDrop = getRestDrop();
    ExtraBoostDist = 0.0f;
    LastBoostWarp = 0.0f;
    LastLookaheadSkew = t4Vector::ZAxis % front;
    LastCameraSwing = 0.0f;
    AirCamSetupCountdown = -1;
    JiggleFrameCount = 0;
    BoostingLastFrame = false;
    AirSplineScalar = 0.0f;
    ApplyingAirFunc = false;
    LastCrouchFactor = 0.0f;
    LastTargetCrouchFactor = 0.0f;
    LastAirPositionDelta = 0.0f;
    LastAirTargetDelta = 0.0f;
    LastFullAirPositionDelta = 0.0f;
    LastFullAirTargetDelta = 0.0f;
    HitGroundSinceStartingAirFunc = true;
    ViewCamLastFactor = 0.0f;
    ApplyingFullAirFunc = false;
    AirExitSmoothness = 0.92f;
    VerticalJumpFactor = 1.0f;
    LastAirFrame = 0;
    HalfPipeBlendOutTimeLeft = 0.0f;
    HalfPipeBlendOutLastLook = t4Vector::Zero;
    HalfPipeCrossBlendFullTime = 0.0f;
    HalfPipeCrossBlendTime = 0.0f;
    LastSlowVelocity = velocity;
    SlowCamEnterLook = 250.0f * front;
    SlowCamState = CABS_BlendingOut;
    SlowCamBlend = 0.5f;
    LastHorizontalMoveLen = 0.0f;
    LastEnemyPullback = 0.0f;
    LastOriginalVel = Target->getFront();
    ShakingLastFrame = false;
    ShakeBlendOutTime = 0.0f;
    LastHandplantRise = 0.0f;
    DoSnap = false;
    SteerTime = 0.0f;
    TurningPIDFilter.reset(0.0f);
    LastDirectionVel = 2.0f * Target->getFront();
    LastHorizontalVel = velocity;
    LastHorizontalVel.z = 0.0f; // setz in the PSP build
    update();
    doRaceCamFinalPhase(true);
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", snapCurrent__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// Snaps the camera onto the rider it is following.
void cLookAtChaseAlgorithm::snapCurrent()
{
    snap(Target->getRider()->getAIIndex());
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", calcPose__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// The camera's pose: at Position, turned by the pitch about Y and then the heading about Z. The rotation is stored
// inverted (tquat::invert in the PSP build: the conjugate).
void cLookAtChaseAlgorithm::calcPose()
{
    t4Matrix m;
    // The reference is taken before setIdentity: retail forms &Position first and reads it through that
    // register in translate (combine cannot merge the address back across the volatile asm of setIdentity).
    t4Vector& position = Position;
    position.w = 1.0f;
    m.setIdentity();
    m.translate(position);
    m.preRotate(t4Vector::YAxis, -Pitch);
    m.preRotate(t4Vector::ZAxis, -Heading);
    CalculatedPose = tPose(m);
    tquat q;
    q = tQuaternion(CalculatedPose.Q.w, -CalculatedPose.Q.x, -CalculatedPose.Q.y, -CalculatedPose.Q.z);
    CalculatedPose.Q = q;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPose__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
tPose cLookAtChaseAlgorithm::getPose()
{
    return CalculatedPose;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001673B8__FPve);
#ifdef SKIP_ASM
void* func_001673B8(void* result, ...)
{
    return result;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_001673F8);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the statics at the top of this file, cfm_sav.h's colours and
// worldpainterquery.h's region types. Its symbol and its $I stub (func_00168298) get these names through
// config/static_inits.txt.
#endif

INCLUDE_ASM("camera/race/racealgorithms", getDefaultProportionFactor__10cPIDFilter);
#ifdef SKIP_ASM
// Out-of-line copy of the camera/pidfilter.h inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getDefaultErrorHistoryFactor__10cPIDFilter);
#ifdef SKIP_ASM
// Out-of-line copy of the camera/pidfilter.h inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getDefaultDerrivativeFactor__10cPIDFilter);
#ifdef SKIP_ASM
// Out-of-line copy of the camera/pidfilter.h inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", reset__10cPIDFilterf);
#ifdef SKIP_ASM
// Out-of-line copy of the camera/pidfilter.h inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_16cCameraAlgorithm);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in camera/cameraalgorithms.h (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", snap__21cBasicCameraAlgorithmi);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::snap(int viewIndex)
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", snapCurrent__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::snapCurrent()
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", update__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::update()
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getDefaultView__16cCameraAlgorithm);
#ifdef SKIP_ASM
float cCameraAlgorithm::getDefaultView()
{
    return EA::Math::kPi * 0.25f;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getTargetPos__16cCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cCameraAlgorithm::getTargetPos()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getRaceCamFinalPhaseData__21cBasicCameraAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", doRaceCamFinalPhase__21cBasicCameraAlgorithmb);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::doRaceCamFinalPhase(bool finalPhase)
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", updateAlgorithm__16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cCameraAlgorithm::updateAlgorithm(bool ignoreCollisions)
{
    update();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", notifyMoveZ__16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cCameraAlgorithm::notifyMoveZ(bool moveZ)
{
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", shouldSnapOnUpdate__16cCameraAlgorithm);
#ifdef SKIP_ASM
bool cCameraAlgorithm::shouldSnapOnUpdate()
{
    return false;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in camera/cameraalgorithms.h (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", setPosition__21cBasicCameraAlgorithmRC8t4Vector);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setPosition(const t4Vector& position)
{
    Position = position;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setPitch__21cBasicCameraAlgorithmf);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setPitch(float pitch)
{
    Pitch = pitch;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setHeading__21cBasicCameraAlgorithmf);
#ifdef SKIP_ASM
void cBasicCameraAlgorithm::setHeading(float heading)
{
    Heading = heading;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPosition__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cBasicCameraAlgorithm::getPosition()
{
    return Position;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPitch__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
float cBasicCameraAlgorithm::getPitch()
{
    return Pitch;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getHeading__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
float cBasicCameraAlgorithm::getHeading()
{
    return Heading;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_22cManualCameraAlgorithm);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in camera/cameraalgorithms.h (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_22cEditorCameraAlgorithm);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in camera/cameraalgorithms.h (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_15cChaseAlgorithm);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in camera/cameraalgorithms.h (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getTargetPos__15cChaseAlgorithm);
#ifdef SKIP_ASM
t4Vector cChaseAlgorithm::getTargetPos()
{
    return CamTargetPos;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", shouldSnapOnUpdate__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
bool cLookAtChaseAlgorithm::shouldSnapOnUpdate()
{
    return DoSnap;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", update__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the camera/cameracontroller.h inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", setAlgorithmType__16cCameraAlgorithm12eCamAlgoType);
#ifdef SKIP_ASM
void cCameraAlgorithm::setAlgorithmType(eCamAlgoType type)
{
    AlgorithmType = type;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getAlgorithmType__16cCameraAlgorithm);
#ifdef SKIP_ASM
eCamAlgoType cCameraAlgorithm::getAlgorithmType()
{
    return AlgorithmType;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getType__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getBlendType__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getAlgorithmList__17cCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getLatestAlgoType__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getTarget__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00167FF8__Fv);
#ifdef SKIP_ASM
void func_00167FF8() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00168000__Fv);
#ifdef SKIP_ASM
void func_00168000() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00168008__Fv);
#ifdef SKIP_ASM
void func_00168008() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00168010__Fv);
#ifdef SKIP_ASM
void func_00168010() {}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPreferredChaseAlgorithm__22cChaseCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getManualAlgo__23cManualCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getEditorAlgo__23cManualCameraController);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", _$_13cSimpleCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", update__13cSimpleCamera);
#ifdef SKIP_ASM
void cSimpleCamera::update()
{
    updateCamMat();
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getFOV__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getFOV()
{
    return View;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getNear__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getNear()
{
    return Near;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getFar__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getFar()
{
    return Far;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getCamMat__13cSimpleCamera);
#ifdef SKIP_ASM
const t4Matrix& cSimpleCamera::getCamMat()
{
    return CamMat;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPosition__13cSimpleCamera);
#ifdef SKIP_ASM
const t4Vector& cSimpleCamera::getPosition()
{
    return Pose.P;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getPose__13cSimpleCamera);
#ifdef SKIP_ASM
const tPose& cSimpleCamera::getPose()
{
    return Pose;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getDirection__13cSimpleCamera);
#ifdef SKIP_ASM
t4Vector& cSimpleCamera::getDirection()
{
    return Direction;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setPosition__13cSimpleCameraRC8t4Vector);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", setOrientation__13cSimpleCameraRC8t4Vector);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", setPose__13cSimpleCameraRC5tPose);
#ifdef SKIP_ASM
void cSimpleCamera::setPose(const tPose& pose)
{
    Pose = pose;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setFOV__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setFOV(float view)
{
    View = view;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setMaxFar__13cSimpleCameraf);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", setMinNear__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setMinNear(float nearPlane)
{
    MinNear = nearPlane;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setMaxFOV__13cSimpleCameraf);
#ifdef SKIP_ASM
void cSimpleCamera::setMaxFOV(float maxView)
{
    MaxView = maxView;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getCurrentController__7cCamera);
#ifdef SKIP_ASM
cCameraController* cCamera::getCurrentController()
{
    return Controller;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getManualController__7cCamera);
#ifdef SKIP_ASM
cManualCameraController* cCamera::getManualController()
{
    return ManualController;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", getChaseController__7cCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getScriptController__7cCamera);
#ifdef SKIP_ASM
cScriptCameraController* cCamera::getScriptController()
{
    return ScriptController;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", isStreamReady__7cCamera);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getStreamFocusID__7cCamera);
#ifdef SKIP_ASM
int cCamera::getStreamFocusID()
{
    return StreamFocusID;
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", setRider__18cRiderCameraTargetP6cRider);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", getRider__18cRiderCameraTarget);
#ifdef SKIP_ASM
// Out-of-line copy of the header inline (#pragma implementation).
#endif

INCLUDE_ASM("camera/race/racealgorithms", verify__21cLookAtChaseAlgorithm);
#ifdef SKIP_ASM
// Snaps the camera behind and above its rider when it is too close to the target or far off.
// 97.78%: only the t4Vector::ZAxis address set-up differs (see docs/problematic_functions.md).
void cLookAtChaseAlgorithm::verify()
{
    float minDistance = 20.0f;
    t4Vector delta = CamTargetPos - Position;
    float distance = ~delta;
    if (distance < minDistance || distance > 1.0e20f) {
        t4Vector front = Target->getRider()->getFront();
        t4Vector targetPos = Target->getPosition();
        int one = 1;
        float liftHeight = 50.0f;
        t4Vector position = targetPos - front * 200.0f + t4Vector::ZAxis * liftHeight;
        Position = position;
        CamTargetPos = targetPos;
        DoSnap = one;
    }
}
#endif

INCLUDE_ASM("camera/race/racealgorithms", func_00168298);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("camera/race/racealgorithms", _vt$21cLookAtChaseAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BC38);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$22cEditorCameraAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$22cManualCameraAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$21cBasicCameraAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$16cCameraAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BE88);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BEA0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BEB0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BED0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BEF0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BF10);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BF30);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BF40);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BF58);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045BF68);

INCLUDE_RODATA("camera/race/racealgorithms", jtbl_0045BF80);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C0B0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C0C8);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C0E0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C0F8);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C110);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C128);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C140);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C158);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C170);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C188);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C1A0);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C1B8);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C1D0);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$16cCTBoundObjPoint);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$15cCTBoundObjLine);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$14cCTBoundObjBox);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$18cCTBoundObjEllipse);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C2E8);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$12cCTVolumeBox);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$16cCTVolumeEllipse);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$9cCTVolume);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$9cCTObject);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$23cScriptCameraController);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$17cBoundedAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", D_0045C4C8);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$23cMidRightChaseAlgorithm);

INCLUDE_RODATA("camera/race/racealgorithms", _vt$22cMidLeftChaseAlgorithm);

