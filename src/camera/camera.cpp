#include "common.h"
#ifdef SKIP_ASM
#include "camera/race/fromfrontchasealgo.h"
#include "fe/fe.h"
#endif
#include "bx/memman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "camera/camera.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "eamath.h"
#include "intersect/bxnash.h"
#include "intersect/worldinttypes.h"
#include "intersect/intersectinfo.h"
#include "replay/replay.h"
#include "camera/cameracontroller.h"
#include "camera/cameratarget.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"
#include "ai/riderhandler.h"
#include "camera/trigger/cameratriggerman.h"
#include "visualfx/renderstateman.h"

// camera/race/racealgorithms: the static axis-swap matrix a view matrix starts from.
extern t4Matrix CamAxisFlip;

INCLUDE_ASM("camera/camera", __13cSimpleCamera);
#ifdef SKIP_ASM
cSimpleCamera::cSimpleCamera()
{
    {
        t4Vector position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        position.w = 0.0f;
        setPosition(position);
    }
    {
        t4Vector orientation;
        orientation.w = 1.0f;
        orientation.x = 0.0f;
        orientation.y = 1.0f;
        orientation.z = 0.0f;
        setOrientation(orientation);
    }
    Direction = t4Vector::XAxis;
}
#endif

INCLUDE_ASM("camera/camera", init__13cSimpleCamerafffi);
#ifdef SKIP_ASM
void cSimpleCamera::init(float view, float nearPlane, float farPlane, int viewIndex)
{
    MaxView = view;
    MinNear = nearPlane;
    MaxFar = farPlane;
    View = view;
    Near = nearPlane;
    Far = farPlane;
    {
        t4Vector position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        position.w = 0.0f;
        setPosition(position);
    }
    {
        t4Vector orientation;
        orientation.w = 1.0f;
        orientation.x = 0.0f;
        orientation.y = 1.0f;
        orientation.z = 0.0f;
        setOrientation(orientation);
    }
    Direction = t4Vector::XAxis;
    updateCamMat();
}
#endif

INCLUDE_ASM("camera/camera", getHeading__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getHeading()
{
    // the pose rotation's Y axis
    const t4Vector& q = Pose.Q;
    t4Vector axis;
    axis.x = 2.0f * (q.y * q.x - q.w * q.z);
    axis.y = 1.0f - 2.0f * (q.z * q.z + q.x * q.x);
    axis.z = 2.0f * (q.y * q.z + q.w * q.x);
    axis.w = 0.0f;
    return EA::Math::fATan2(axis.y, axis.x);
}
#endif

INCLUDE_ASM("camera/camera", getPitch__13cSimpleCamera);
#ifdef SKIP_ASM
float cSimpleCamera::getPitch()
{
    // the pose rotation's Y axis
    const t4Vector& q = Pose.Q;
    t4Vector axis;
    axis.x = 2.0f * (q.y * q.x - q.w * q.z);
    axis.y = 1.0f - 2.0f * (q.z * q.z + q.x * q.x);
    axis.z = 2.0f * (q.y * q.z + q.w * q.x);
    axis.w = 0.0f;
    return EA::Math::fASin(axis.z / ~axis);
}
#endif

INCLUDE_ASM("camera/camera", updateCamMat__13cSimpleCamera);
#ifdef SKIP_ASM
// The view matrix: the rotation of Pose.Q, then the position moved to the camera's origin.
void cSimpleCamera::updateCamMat()
{
    CamMat = CamAxisFlip;
    t4Matrix rotation;
    static_cast<const tquat&>(Pose.Q).matrix(rotation);
    CamMat *= rotation;
    CamMat.translate(t4Vector(-t3Vector(Pose.P), 1.0f));
}
#endif

INCLUDE_ASM("camera/camera", invalidateSafePosition__7cCamera);
#ifdef SKIP_ASM
void cCamera::invalidateSafePosition()
{
    SSXApp->getGame()->getGameView(0)->LastSafePositionInvalid = true;
}
#endif

INCLUDE_ASM("camera/camera", snapChaseControllers__7cCamera);
#ifdef SKIP_ASM
void cCamera::snapChaseControllers()
{
    cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
    int numPlayers = viewMan->getNumPlayers();
    viewMan->getView(0)->getChaseController()->snapCurrent();
    if (numPlayers > 1) {
        viewMan->getView(1)->getChaseController()->snapCurrent();
    }
}
#endif

INCLUDE_ASM("camera/camera", onRestart__7cCamera);
#ifdef SKIP_ASM
void cCamera::onRestart()
{
    gCamTriggerMan.initOnRestart();
    gCamTriggerMan.setInGameTriggers();
    cGameViewMan* viewMan = SSXApp->getGame()->getViewMan();
    int numPlayers = viewMan->getNumPlayers();
    viewMan->getView(0)->getChaseController()->switchCamera_Restart();
    viewMan->getView(0)->getChaseController()->snapCurrent();
    viewMan->getView(0)->LastGroundMove = 0.0f;
    viewMan->getView(0)->LastSafePositionInvalid = true;
    if (numPlayers > 1) {
        viewMan->getView(1)->getChaseController()->switchCamera_Restart();
        viewMan->getView(1)->getChaseController()->snapCurrent();
        viewMan->getView(1)->LastGroundMove = 0.0f;
    }
}
#endif

INCLUDE_ASM("camera/camera", resetChaseControllerSwitches__7cCamera);
#ifdef SKIP_ASM
// Soft-resets the chase camera of each player's view.
void cCamera::resetChaseControllerSwitches()
{
    cGameViewMan* viewMan = SSXApp->getGame()->ViewMan;
    if (viewMan != 0) {
        viewMan->PlayerCamera[0]->ChaseController->switchCamera_SoftReset();
        int numPlayers = viewMan->m_uiNumPlayers;
        if (numPlayers >= 2) {
            viewMan->PlayerCamera[1]->ChaseController->switchCamera_SoftReset();
        }
    }
}
#endif

INCLUDE_ASM("camera/camera", __7cCamerai);
#ifdef SKIP_ASM
cCamera::cCamera(int viewIndex)
{
    ManualController = new ("Manual Cam Controller", 0, 0) cManualCameraController(this);
    ChaseController = new ("Chase Cam Controller", 0, 0) cChaseCameraController(viewIndex, this);
    ScriptController = new ("Script Cam Controller", 0, 0) cScriptCameraController(viewIndex, this);
    StreamFocusID = -1;
    bStreamIsReady = false;
    MaxShakeVariance = 0.0f;
    DoingCamShake = false;
    DoingCamShakeLastFrame = false;
    DominantCamShakeType = eCST_Avalanche;
    LastGroundMove = 0.0f;
    LastGroundNormal = t4Vector::ZAxis;
    LastSafePosition = t4Vector::Origin;
    UsingSafePositionLastFrame = false;
    LastSafePositionInvalid = true;
}
#endif

INCLUDE_ASM("camera/camera", _$_7cCamera);
#ifdef SKIP_ASM
cCamera::~cCamera()
{
    ManualController->clearAlgorithms();
    ChaseController->clearAlgorithms();
    ScriptController->clearAlgorithms();
    delete ManualController;
    delete ChaseController;
    delete ScriptController;
}
#endif

INCLUDE_ASM("camera/camera", init__7cCamerafffi);
#ifdef SKIP_ASM
// Sets the view's limits and puts its chase camera on the view's rider.
void cCamera::init(float view, float nearPlane, float farPlane, int viewIndex)
{
    MaxView = view;
    MinNear = nearPlane;
    MaxFar = farPlane;
    ViewIndex = viewIndex;
    LastGroundMove = 0.0f;
    ManualController->setInput(SSXApp->getInput(0));
    ManualController->setCurrentAlgorithmType(CAMERA_ALGORITHM_MANUAL);
    ChaseController->setInput(SSXApp->getInput(viewIndex));
    cRiderCameraTarget* target = new ("RiderCameraTarget", 0, 0) cRiderCameraTarget;
    target->setRider(SSXApp->getGame()->getAI()->getRider(viewIndex));
    ChaseController->setTarget(target);
    ChaseController->switchCamera_Volume(CAMERA_ALGORITHM_CHASE_PREFERRED, 0, 1.0f);
    ResultAlgorithm.setTarget(target);
    snapResultAlgorithm();
    MaxShakeVariance = 0.0f;
    DoingCamShake = false;
    DoingCamShakeLastFrame = false;
    switch (viewIndex) {
    case 0:
        StreamFocusID = 0;
        break;
    case 1:
        StreamFocusID = 1;
        break;
    }
    bStreamIsReady = false;
    ScriptController->setInput(SSXApp->getInput(0));
}
#endif

INCLUDE_ASM("camera/camera", update__7cCamera);
#ifdef SKIP_ASM
void cCamera::update()
{
    Controller->update();
    updateCamMat();
}
#endif

INCLUDE_ASM("camera/camera", setCurrentController__7cCamera18eCamControllerType);
#ifdef SKIP_ASM
void cCamera::setCurrentController(eCamControllerType type)
{
    switch (type)
    {
    case CAMERA_CONTROLLER_MANUAL:
        Controller = (cCameraController*)ManualController;
        break;
    case CAMERA_CONTROLLER_CHASE:
        Controller = (cCameraController*)ChaseController;
        break;
    case CAMERA_CONTROLLER_SCRIPT:
        Controller = (cCameraController*)ScriptController;
        break;
    }
}
#endif

INCLUDE_ASM("camera/camera", snapResultAlgorithm__7cCamera);
#ifdef SKIP_ASM
void cCamera::snapResultAlgorithm()
{
    ResultAlgorithm.snapCurrent();
}
#endif

INCLUDE_ASM("camera/camera", func_0015E050__16tUnknownFECameraRC8t4VectorT1);
#ifdef SKIP_ASM
void tUnknownFECamera::func_0015E050(const t4Vector& eye, const t4Vector& target)
{
    cDEFAULT_3ChaseAlgorithm algorithm;
    algorithm.CamTargetPos = target;
    algorithm.Position = eye;
    algorithm.Position.w = 1.0f;
    algorithm.CamTargetPos.w = 1.0f;
    algorithm.calcPitchHeading(true);
    algorithm.calcPose();
    Pose = algorithm.getPose();
    // updateCamMat() inlined by retail.
    const tquat& orientation = static_cast<const tquat&>(Pose.Q);
    CamMat = CamAxisFlip;
    t4Matrix rotation;
    orientation.matrix(rotation);
    CamMat *= rotation;
    CamMat.translate(t4Vector(-t3Vector(Pose.P), 1.0f));
    Direction.x = CamMat.Unknown00[0][2];
    Direction.y = CamMat.Unknown00[1][2];
    Direction.z = CamMat.Unknown00[2][2];
    Direction.w = 0.0f;
}
#endif

INCLUDE_ASM("camera/camera", func_0015E2A8__Fv);
#ifdef SKIP_ASM
void func_0015E2A8()
{
    kCamShakeValues[eCST_Avalanche][0] = 0.05f;
    kCamShakeValues[eCST_Avalanche][1] = 0.01f;
    kCamShakeValues[eCST_Avalanche][2] = 0.4f;
    kCamShakeValues[eCST_Avalanche][3] = 20000.0f;
    kCamShakeDependsOnDistance[eCST_Avalanche] = false;
    kCamShakeValues[eCST_MinBoost][0] = 0.02f;
    kCamShakeValues[eCST_MinBoost][1] = 0.01366f;
    kCamShakeValues[eCST_MinBoost][2] = 0.07f;
    kCamShakeValues[eCST_MinBoost][3] = -1.0f;
    kCamShakeDependsOnDistance[eCST_MinBoost] = true;
    kCamShakeValues[eCST_MedBoost][0] = 0.02f;
    kCamShakeValues[eCST_MedBoost][1] = 0.01366f;
    kCamShakeValues[eCST_MedBoost][2] = 0.08f;
    kCamShakeValues[eCST_MedBoost][3] = -1.0f;
    kCamShakeDependsOnDistance[eCST_MedBoost] = true;
    kCamShakeValues[eCST_MaxBoost][0] = 0.02f;
    kCamShakeValues[eCST_MaxBoost][1] = 0.01366f;
    kCamShakeValues[eCST_MaxBoost][2] = 0.09f;
    kCamShakeValues[eCST_MaxBoost][3] = -1.0f;
    kCamShakeDependsOnDistance[eCST_MaxBoost] = true;
    kCamShakeValues[eCST_Wipeout][0] = 0.1f;
    kCamShakeValues[eCST_Wipeout][1] = 0.03f;
    kCamShakeValues[eCST_Wipeout][2] = 1.4f;
    kCamShakeValues[eCST_Wipeout][3] = -1.0f;
    kCamShakeDependsOnDistance[eCST_Wipeout] = true;
}
#endif

INCLUDE_ASM("camera/camera", shakeCamera__7cCamera13eCamShakeTypeff);
#ifdef SKIP_ASM
// Starts a shake unless a stronger one is running; during playback only the avalanche shakes. With a time
// given, the strength fades from full at half the type's duration to nothing at all of it.
void cCamera::shakeCamera(eCamShakeType type, float intensity, float time)
{
    if (SSXApp->getGame()->getReplay()->isPlayback() &&
        (type == eCST_MinBoost || type == eCST_MedBoost || type == eCST_MaxBoost || type == eCST_Wipeout)) {
        return;
    }
    float duration = kCamShakeValues[type][3];
    float scale;
    if (time > 0.0f && duration > 0.0f) {
        float fade = 2.0f - 2.0f * time / duration;
        scale = (0.0f <= (fade <= 1.0f ? fade : 1.0f)) ? (fade <= 1.0f ? fade : 1.0f) : 0.0f;
    } else {
        scale = 1.0f;
    }
    float variance = intensity * scale * kCamShakeValues[type][2];
    if (MaxShakeVariance < variance) {
        DominantCamShakeType = type;
        MaxShakeVariance = variance;
    }
    DoingCamShake = true;
}
#endif

INCLUDE_ASM("camera/camera", applyCameraShake__7cCamera);
#ifdef SKIP_ASM
// Outside pause, a boosting target shakes the camera harder the faster it goes (from 60 to 120 km/h). Then
// this frame's strongest shake is passed to the result algorithm.
void cCamera::applyCameraShake()
{
    cRiderCameraTarget* target = ChaseController->getTarget();
    float boost = target->getBoostWarp();
    bool running = !cPauseState::isPaused(1);
    if (running && boost > 0.1f) {
        float speed = ~target->getVelocity() * 0.036f;
        float intensity;
        if (speed >= 60.0f) {
            if (speed <= 120.0f) {
                intensity = (speed - 60.0f) / 60.0f;
            } else {
                intensity = 1.0f;
            }
        } else {
            intensity = 0.0f;
        }
        if (boost > 0.7f) {
            shakeCamera(eCST_MaxBoost, intensity, 0.0f);
        } else if (boost > 0.4f) {
            shakeCamera(eCST_MedBoost, intensity, 0.0f);
        } else {
            shakeCamera(eCST_MinBoost, intensity, 0.0f);
        }
    }

    eCamShakeType type = DominantCamShakeType;
    float base = kCamShakeValues[type][0];
    bool useDistance = kCamShakeDependsOnDistance[type];
    float spread = kCamShakeValues[type][1];
    float variance = MaxShakeVariance;
    if (DoingCamShake && !DoingCamShakeLastFrame) {
        ResultAlgorithm.setupCameraShake(base, spread, variance);
    }
    ResultAlgorithm.updateCameraShake(DoingCamShake, useDistance, base, spread, variance);
    DoingCamShakeLastFrame = DoingCamShake;
    DoingCamShake = false;
    MaxShakeVariance = 0.0f;
}
#endif

INCLUDE_ASM("camera/camera", updateCamMat__7cCamera);
#ifdef SKIP_ASM
// The pose comes from the controller's only algorithm (or a replay chase camera); otherwise the result algorithm
// blends every algorithm's position and target by smoothed weight. A chase camera then avoids the ground and
// shakes. The lens blends by weight too, and the far plane is limited by the draw distance.
void cCamera::updateCamMat()
{
    float totalWeight = 0.0f;
    {
        t4Vector identity;
        identity.x = 0.0f;
        identity.w = 1.0f;
        identity.y = 0.0f;
        identity.z = 0.0f;
        Pose.Q = identity;
    }
    Pose.P = t4Vector::Origin;

    cCameraAlgoListNode* head = Controller->getAlgorithmList()->begin();
    cCameraAlgorithm* algorithm = head->Algorithm;
    bool single = Controller->getAlgorithmList()->length() == 1;
    if (single || algorithm->getType() == CAMERA_ALGORITHM_CHASE_REPLAY) {
        Pose = algorithm->getPose();
        if (Controller == ChaseController) {
            ResultAlgorithm.Position = Pose.P;
            ResultAlgorithm.CamTargetPos = algorithm->getTargetPos();
        }
    } else {
        ResultAlgorithm.CamTargetPos = t4Vector::Zero;
        ResultAlgorithm.Position = t4Vector::Zero;
        tPose pose;
        for (cCameraAlgoListNode* node = Controller->getAlgorithmList()->begin(); node; node = node->getNext()) {
            float weight = node->SmoothWeight;
            if (weight > 0.0001f) {
                totalWeight += weight;
                weight /= totalWeight;
                pose = node->Algorithm->getPose();
                {
                    t4Vector position = pose.P;
                    t4Vector current = ResultAlgorithm.Position;
                    ResultAlgorithm.Position = weight * position + (1.0f - weight) * current;
                }
                {
                    t4Vector target = node->Algorithm->getTargetPos();
                    t4Vector current = ResultAlgorithm.CamTargetPos;
                    ResultAlgorithm.CamTargetPos = weight * target + (1.0f - weight) * current;
                }
            }
        }
        ResultAlgorithm.CamTargetPos.w = 1.0f;
        ResultAlgorithm.Position.w = 1.0f;
        ResultAlgorithm.calcPitchHeading(true);
        ResultAlgorithm.calcPose();
        Pose = ResultAlgorithm.getPose();
    }

    if (Controller == ChaseController) {
        avoidGround();
        applyCameraShake();
        ResultAlgorithm.calcPitchHeading(false);
        ResultAlgorithm.calcPose();
        Pose = ResultAlgorithm.getPose();
    }

    // cSimpleCamera::updateCamMat, inlined.
    const tquat& orientation = static_cast<const tquat&>(Pose.Q);
    CamMat = CamAxisFlip;
    t4Matrix rotation;
    orientation.matrix(rotation);
    CamMat *= rotation;
    t3Vector position(Pose.P.x, Pose.P.y, Pose.P.z);
    t3Vector negated(-position.x, -position.y, -position.z);
    CamMat.translate(t4Vector(negated, 1.0f));
    Direction = t4Vector(CamMat.Unknown00[0][2], CamMat.Unknown00[1][2], CamMat.Unknown00[2][2], 0.0f);

    View = 0.0f;
    Near = 0.0f;
    Far = 0.0f;
    totalWeight = 0.0f;
    for (cCameraAlgoListNode* node = Controller->getAlgorithmList()->begin(); node; node = node->getNext()) {
        float weight = node->Weight;
        if (weight != 0.0f) {
            totalWeight += weight;
            weight /= totalWeight;
            float keep = 1.0f - weight;
            View = weight * node->Algorithm->View + keep * View;
            Near = weight * node->Algorithm->Near + keep * Near;
            Far = weight * node->Algorithm->Far + keep * Far;
        }
    }

    // The view camera ids (eRSCamera0, eRSCamera1) follow the six player ids.
    cRenderStateMan::update(static_cast<eRenderStateQueryId>(ViewIndex + eRSCamera0), Pose.P.x, Pose.P.y, -99999.0f);
    Far = bracket(MinNear, Far, cRenderStateMan::DrawDistance(static_cast<eRenderStateQueryId>(ViewIndex + eRSCamera0)));
    cRenderStateMan::setFarPlane(Far);
    View = bracket(0.0f, View, MaxView);
    Near = bracket(MinNear, Near, MaxFar);
    Far = bracket(MinNear, Far, MaxFar);
}
#endif

INCLUDE_ASM("camera/camera", updateStreamFocus__7cCamera);
#ifdef SKIP_ASM
// Keeps the world loaded around the camera and records whether enough of it is in.
void cCamera::updateStreamFocus()
{
    float distance;
    if (SSXApp->getGame()->getViewMan()->getNumView() == 1) {
        distance = Far;
    } else {
        float clamped = bracket(0.0f, Far, 15000.0f);
        distance = clamped;
    }
    float radius = distance * 1.5f;
    float safeDistance = bracket(15000.0f, distance * (2.0f / 3.0f), 30000.0f);

    cWorld* world = cWorld::getTheWorld();
    world->enableStreamFocus(static_cast<eStreamFocusID>(StreamFocusID), true);
    world->setStreamFocus(static_cast<eStreamFocusID>(StreamFocusID), getPosition(), radius);
    bStreamIsReady = false;

    t4Vector focusPosition;
    float focusRadius;
    if (world->getStreamFocus(static_cast<eStreamFocusID>(StreamFocusID), focusPosition, focusRadius)) {
        if (safeDistance <= focusRadius || distance <= focusRadius) {
            bStreamIsReady = true;
        }
    }
}
#endif

INCLUDE_ASM("camera/camera", switchChaseControllerTargetRider__7cCameraP6cRider);
#ifdef SKIP_ASM
void cCamera::switchChaseControllerTargetRider(cRider* rider)
{
    ChaseController->getTarget()->setRider(rider);
    ChaseController->snapCurrent();
}
#endif

INCLUDE_ASM("camera/camera", avoidGround__7cCamera);
#ifdef SKIP_ASM
void cCamera::avoidGround()
{
    tIntersectInfo info;
    cBXNash* nash = SSXApp->Game->getNash();
    float lowest = 0.0f;
    float one = 1.0f;
    t4Vector raised = ResultAlgorithm.Position + t4Vector::ZAxis * LastGroundMove;
    t4Vector toTarget = ResultAlgorithm.CamTargetPos - raised;
    float fullLength = ~toTarget;
    float fullSq = fullLength * fullLength;
    t4Vector flat = toTarget;
    flat.z = lowest;
    float flatLength = ~flat;
    float flatSq = flatLength * flatLength;
    float distance = ~(ResultAlgorithm.CamTargetPos - ResultAlgorithm.Position);
    float ratio = flatLength / (flatSq + fullSq);
    t4Vector middle = ResultAlgorithm.Position + t4Vector::ZAxis * LastGroundMove;
    ratio = EA::Math::fMax(ratio, 0.05f);
    ratio = one / ratio;
    float reach = ratio * 300.0f;
    float margin = ratio * 50.0f;
    t4Vector vertical = t4Vector::ZAxis * reach;
    t4Vector bottom = middle - vertical;
    t4Vector top = middle + vertical;
    t4Vector sideways = toTarget % t4Vector::ZAxis;
    float sign = one;
    if (!(lowest < LastGroundNormal * sideways)) {
        sign = -1.0f;
    }
    float sideLength = ~sideways;
    float scale = sign * 50.0f / sideLength;
    sideways = sideways * scale;
    t4Vector start = top + sideways;
    t4Vector end = bottom + sideways;
    cWorldLine line(start, end, 0.5f, kIntPrecision_High);
    float overlap = nash->terrainIntersect(line, info, reinterpret_cast<tIntHint*>(Unknown480));
    if (lowest < overlap) {
        float adjust;
        if (0.5f < LastGroundMove) {
            float depth = reach * (LastGroundMove + LastGroundMove - one);
            if (lowest < info.Inorm.z) {
                adjust = lowest;
                if (depth < margin) {
                    adjust = margin - depth;
                }
                LastGroundMove = LastGroundMove + adjust;
            } else {
                adjust = depth + margin;
                if (150.0f < adjust) {
                    adjust = lowest;
                }
                LastGroundMove = LastGroundMove - adjust;
            }
        } else {
            float depth = reach * (one - (LastGroundMove + LastGroundMove));
            if (lowest < info.Inorm.z) {
                adjust = depth + margin;
                if (150.0f < adjust) {
                    adjust = lowest;
                }
                LastGroundMove = LastGroundMove + adjust;
            } else {
                adjust = lowest;
                if (depth < margin) {
                    adjust = margin - depth;
                }
                LastGroundMove = LastGroundMove - adjust;
            }
        }
        LastGroundNormal = info.Inorm;
    }
    t4Vector lift = t4Vector::ZAxis * LastGroundMove;
    ResultAlgorithm.Position = ResultAlgorithm.Position + lift;
    t4Vector back = ResultAlgorithm.CamTargetPos - ResultAlgorithm.Position;
    back = back * (distance / ~back);
    ResultAlgorithm.Position = ResultAlgorithm.CamTargetPos - back;
    LastGroundMove = LastGroundMove * 0.97f;
    if (ChaseController->shouldDoExtraGroundTest()) {
        t4Vector above = t4Vector::ZAxis * 100.0f;
        t4Vector probeStart = ResultAlgorithm.CamTargetPos + above;
        cWorldLine probe(probeStart, ResultAlgorithm.Position, 0.5f, kIntPrecision_High);
        tIntersectInfo probeInfo;
        if (lowest < SSXApp->Game->getNash()->terrainIntersect(probe, probeInfo, 0)) {
            if (LastSafePositionInvalid) {
                ResultAlgorithm.Position = ResultAlgorithm.CamTargetPos + t4Vector::ZAxis * 180.0f
                    + t4Vector::XAxis * 180.0f;
            } else {
                ResultAlgorithm.Position = LastSafePosition;
            }
            if (!UsingSafePositionLastFrame) {
                ResultAlgorithm.Position = ResultAlgorithm.Position + probeInfo.Inorm * 50.0f;
            }
            UsingSafePositionLastFrame = true;
            t4Vector gap = ResultAlgorithm.CamTargetPos - ResultAlgorithm.Position;
            if (~gap < 2.0f || (fabsf(gap.x) < 1.0f && fabsf(gap.y) < 1.0f)) {
                ResultAlgorithm.Position = ResultAlgorithm.CamTargetPos + t4Vector::ZAxis * 150.0f
                    + t4Vector::XAxis * 100.0f;
            }
        } else {
            UsingSafePositionLastFrame = false;
        }
        LastSafePosition = ResultAlgorithm.Position;
    } else {
        UsingSafePositionLastFrame = false;
    }
    LastSafePositionInvalid = false;
}
#endif

INCLUDE_ASM("camera/camera", getPosition__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getPosition() const
{
    return Rider->getHipPosition();
}
#endif

INCLUDE_ASM("camera/camera", getRotation__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getRotation() const
{
    return Rider->getRotation();
}
#endif

INCLUDE_ASM("camera/camera", getVelocity__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getVelocity() const
{
    return Rider->getVelocity();
}
#endif

INCLUDE_ASM("camera/camera", getFront__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getFront() const
{
    return Rider->getFront();
}
#endif

INCLUDE_ASM("camera/camera", getSide__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getSide() const
{
    return Rider->getSide();
}
#endif

INCLUDE_ASM("camera/camera", getUp__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getUp() const
{
    return Rider->getUp();
}
#endif

INCLUDE_ASM("camera/camera", getLean__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getLean() const
{
    return Rider->Lean.Value;
}
#endif

INCLUDE_ASM("camera/camera", getNormal__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getNormal() const
{
    return Rider->getGroundNormal();
}
#endif

INCLUDE_ASM("camera/camera", getLastGroundNormal__C18cRiderCameraTarget);
#ifdef SKIP_ASM
t4Vector cRiderCameraTarget::getLastGroundNormal() const
{
    return Rider->LastGroundNormal;
}
#endif

INCLUDE_ASM("camera/camera", getHandplantSplineTangent__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getHandplantSplineTangent() const
{
    return Rider->getRiderHandler()->SplineDir;
}
#endif

INCLUDE_ASM("camera/camera", getHandplantTarget__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getHandplantTarget() const
{
    return Rider->getRiderHandler()->SplinePos;
}
#endif

INCLUDE_ASM("camera/camera", getTotalAirTime__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getTotalAirTime() const
{
    return Rider->getAirPredictor()->TotalAirTime;
}
#endif

INCLUDE_ASM("camera/camera", getRemainingAirTime__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getRemainingAirTime() const
{
    return Rider->getAirPredictor()->getAirTimeLeft();
}
#endif

INCLUDE_ASM("camera/camera", getApexTime__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getApexTime() const
{
    cAirPredictor* predictor = Rider->getAirPredictor();
    return predictor->ApexTime - predictor->CurAirTime;
}
#endif

INCLUDE_ASM("camera/camera", getApexPos__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getApexPos() const
{
    return Rider->getAirPredictor()->ApexPos;
}
#endif

INCLUDE_ASM("camera/camera", getHalfPipeNormal__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getHalfPipeNormal() const
{
    return Rider->HalfPipeNormal;
}
#endif

INCLUDE_ASM("camera/camera", getBoostWarp__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getBoostWarp() const
{
    return Rider->BoostWarp;
}
#endif

INCLUDE_ASM("camera/camera", getCrouch__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getCrouch() const
{
    return Rider->Crouch.Value;
}
#endif

INCLUDE_ASM("camera/camera", isAirPredictorDone__C18cRiderCameraTarget);
#ifdef SKIP_ASM
bool cRiderCameraTarget::isAirPredictorDone() const
{
    return Rider->getAirPredictor()->isSimDone();
}
#endif

INCLUDE_ASM("camera/camera", getSurfaceType__C18cRiderCameraTarget);
#ifdef SKIP_ASM
eSurfaceType cRiderCameraTarget::getSurfaceType() const
{
    return Rider->SurfaceType;
}
#endif

INCLUDE_ASM("camera/camera", getVerticalJump__C18cRiderCameraTarget);
#ifdef SKIP_ASM
float cRiderCameraTarget::getVerticalJump() const
{
    return Rider->getVerticalJump();
}
#endif

INCLUDE_ASM("camera/camera", didPop__C18cRiderCameraTarget);
#ifdef SKIP_ASM
bool cRiderCameraTarget::didPop() const
{
    return Rider->didPop();
}
#endif

INCLUDE_ASM("camera/camera", getLandingAngle__C18cRiderCameraTarget);
#ifdef SKIP_ASM
// 98.6%: the square root lands in another register (docs/problematic_functions.md).
float cRiderCameraTarget::getLandingAngle() const
{
    cAirPredictor* predictor = Rider->getAirPredictor();
    t4Vector normal = predictor->getLandNormal();
    t4Vector velocity = predictor->getLandVelocity();
    bool valid = false;
    if (normal * normal > 0.0f && velocity * velocity > 0.0f) {
        valid = true;
    }
    if (valid) {
        t4Vector dir = velocity * -1.0f;
        float dirSq = dir * dir;
        float normalSq = normal * normal;
        float length = EA::Math::fSqrt(normalSq * dirSq);
        if (length < 0.001f) {
            return 0.0f;
        }
        float sine = (normal * dir) / length;
        if (-1.0f <= sine) {
            sine = sine <? 1.0f;
        } else {
            sine = -1.0f;
        }
        return EA::Math::kPi / 2.0f - EA::Math::fASin(sine);
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/camera", isRidingFlexRail__C18cRiderCameraTarget);
#ifdef SKIP_ASM
bool cRiderCameraTarget::isRidingFlexRail() const
{
    return Rider->isRidingFlexRail();
}
#endif

INCLUDE_ASM("camera/camera", getLandingNormal__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getLandingNormal() const
{
    return Rider->getAirPredictor()->getLandNormal();
}
#endif

INCLUDE_ASM("camera/camera", getLandingVelocity__C18cRiderCameraTarget);
#ifdef SKIP_ASM
const t4Vector& cRiderCameraTarget::getLandingVelocity() const
{
    return Rider->getAirPredictor()->getLandVelocity();
}
#endif

INCLUDE_RODATA("camera/camera", D_0045B748);

INCLUDE_RODATA("camera/camera", D_0045B760);

INCLUDE_RODATA("camera/camera", D_0045B778);

INCLUDE_RODATA("camera/camera", D_0045B790);

INCLUDE_RODATA("camera/camera", _vt$18cRiderCameraTarget);

INCLUDE_RODATA("camera/camera", _vt$7cCamera);

