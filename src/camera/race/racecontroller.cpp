#include "common.h"
#include "camera/cameracontroller.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "eamath.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "replay/replay.h"
#include "camera/cameraalgolist.h"

// 3x^2 - 2x^3, capped at 1 (PSP name; inlined here, and its assertFloat range check is compiled out).
inline float smoothStep_0_to_1(const float x)
{
    float sq = x * x;
    float result = 3.0f * sq - 2.0f * sq * x;
    if (1.0f < result) {
        result = 1.0f;
    }
    return result;
}

INCLUDE_ASM("camera/race/racecontroller", switchCamera_HardReset__22cChaseCameraControlleri);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_HardReset(int viewIndex)
{
    PreferredChaseAlgoLastFrame = getPreferredChaseAlgorithm();
    TimeSinceLastSuggestedVolumeTrigger = 0.0f;
    GoingSlow = false;
    NumFramesSlowGround = 0;
    CamSwitchRecord.IsInReplay = 0;
    CamSwitchRecord.IsInVolume = 0;
    CamSwitchRecord.IsSlow = 0;
    CamSwitchRecord.LatestReplayType = getPreferredChaseAlgorithm();
    CamSwitchRecord.PlayerChoiceType = persistentPlayerChoiceType[viewIndex];
    CamSwitchRecord.TriggerAction = 0;
    CamSwitchRecord.VolumeType = getPreferredChaseAlgorithm();
}
#endif

INCLUDE_ASM("camera/race/racecontroller", __22cChaseCameraControlleriP7cCamera);
#ifdef SKIP_ASM
cChaseCameraController::cChaseCameraController(int viewIndex, cCamera* camera)
    : cCameraController(camera)
{
    Type = CAMERA_CONTROLLER_CHASE;
    BlendType = CAMERA_BLEND_LOCK_ON_TARGET;
    Target = 0;
    switchCamera_HardReset(viewIndex);
}
#endif

INCLUDE_ASM("camera/race/racecontroller", _$_22cChaseCameraController);
#ifdef SKIP_ASM
cChaseCameraController::~cChaseCameraController()
{
    delete Target;
}
#endif

INCLUDE_ASM("camera/race/racecontroller", setTarget__22cChaseCameraControllerP18cRiderCameraTarget);
#ifdef SKIP_ASM
void cChaseCameraController::setTarget(cRiderCameraTarget* target)
{
    if (Target) {
        delete Target;
    }
    Target = target;
}
#endif

INCLUDE_ASM("camera/race/racecontroller", getRider__22cChaseCameraController);
#ifdef SKIP_ASM
cRider* cChaseCameraController::getRider()
{
    return Target->getRider();
}
#endif

INCLUDE_ASM("camera/race/racecontroller", processInput__22cChaseCameraController);
#ifdef SKIP_ASM
// Follows the player's preferred camera. A handplant switches to the slow camera until the rider is fast again.
void cChaseCameraController::processInput()
{
    eCamAlgoType preferred = getPreferredChaseAlgorithm();
    if (preferred != PreferredChaseAlgoLastFrame && LatestAlgoType != CAMERA_ALGORITHM_CHASE_REPLAY) {
        switchCamera_UserChange(preferred);
    }
    PreferredChaseAlgoLastFrame = preferred;

    float fastSpeed = 35.0f;
    float speed = cps2kph(~Target->getVelocity());
    bool handplanting = Target->getRider()->getMotionState() == MS_Handplant;

    if (!GoingSlow && handplanting) {
        GoingSlow = true;
        switchCamera_Slow();
    } else if (GoingSlow && fastSpeed < speed) {
        GoingSlow = false;
        switchCamera_EndSlow();
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", update__22cChaseCameraController);
#ifdef SKIP_ASM
// Blends the newest algorithm in at its blend rate and the older ones out at the same rate, dropping those that
// have faded out (and any replay chase camera). In a replay, a webcam shot hands back to the player's choice after
// ten seconds.
void cChaseCameraController::update()
{
    if (!cPauseState::isPaused(1)) {
        processInput();
        cCameraAlgoListNode* node = getAlgorithmList()->begin();
        node->Algorithm->updateAlgorithm(false);
        float rate = node->BlendRate;
        node->Weight = rateslide(node->Weight, 1.0f, rate);
        node->SmoothWeight = smoothStep_0_to_1(node->Weight);
        node = node->getNext();
        while (node != 0) {
            // rateslide towards 0 (the zero target folded in).
            float weight = node->Weight;
            float result;
            if (rate < weight) {
                result = weight - rate;
            } else if (weight < -rate) {
                result = weight + rate;
            } else {
                result = 0.0f;
            }
            node->Weight = result;
            node->SmoothWeight = smoothStep_0_to_1(node->Weight);
            if (node->Algorithm->getType() == CAMERA_ALGORITHM_CHASE_REPLAY) {
                node->Weight = 0.0f;
            }
            if (node->Weight <= 0.0f || node->SmoothWeight <= 0.0f) {
                node = getAlgorithmList()->remove(node);
            } else {
                node->Algorithm->updateAlgorithm(true);
                node = node->getNext();
            }
        }
    }

    cReplay* replay = SSXApp->getGame()->getReplay();
    if (replay->isStartOfPlayback()) {
        TimeSinceLastSuggestedVolumeTrigger = 0.0f;
    }
    if (replay->isPlayback() && CamSwitchRecord.LatestReplayType == CAMERA_ALGORITHM_WEBCAM &&
        LatestAlgoType != CamSwitchRecord.PlayerChoiceType) {
        TimeSinceLastSuggestedVolumeTrigger += 1.0f / 60.0f;
        if (10.0f < TimeSinceLastSuggestedVolumeTrigger) {
            TimeSinceLastSuggestedVolumeTrigger = 0.0f;
            switchCamera_Volume(CamSwitchRecord.PlayerChoiceType, 0, 1.0f);
        }
    } else {
        TimeSinceLastSuggestedVolumeTrigger = 0.0f;
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", addAlgorithm__22cChaseCameraControllerP16cCameraAlgorithmf);
#ifdef SKIP_ASM
// Blends the algorithm in; a full blend time first drops the others, and the only algorithm is cut to.
void cChaseCameraController::addAlgorithm(cCameraAlgorithm* algorithm, float blendRate)
{
    LatestAlgoType = algorithm->getType();
    if (getAlgorithmList()->length() == 0) {
        getAlgorithmList()->insert(algorithm, 1.0f, true);
    } else {
        if (blendRate == 1.0f) {
            getAlgorithmList()->removeAll();
        }
        getAlgorithmList()->insert(algorithm, blendRate, true);
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_UserChange__22cChaseCameraController12eCamAlgoType);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_UserChange(eCamAlgoType type)
{
    CamSwitchRecord.PlayerChoiceType = type;
    persistentPlayerChoiceType[Target->getRider()->getViewIndex()] = type;
    if (!CamSwitchRecord.IsInVolume && !CamSwitchRecord.IsInReplay && !CamSwitchRecord.IsSlow) {
        createChaseAlgorithmCut(type, 0);
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_EndReplay__22cChaseCameraController);
#ifdef SKIP_ASM
// Leaves the replay: back to the spoke camera if the slow flag is set, else the player's own choice.
void cChaseCameraController::switchCamera_EndReplay()
{
    CamSwitchRecord.IsInReplay = 0;
    CamSwitchRecord.IsInVolume = 0;
    eCamAlgoType type = CamSwitchRecord.IsSlow ? CAMERA_ALGORITHM_CHASE_SPOKE : CamSwitchRecord.PlayerChoiceType;
    createChaseAlgorithmCut(type, CamSwitchRecord.TriggerAction);
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_ReplayToggle__22cChaseCameraController12eCamAlgoType);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_ReplayToggle(eCamAlgoType type)
{
    CamSwitchRecord.IsInReplay = 1;
    if (type == CAMERA_ALGORITHM_CHASE_PREFERRED) {
        type = CamSwitchRecord.PlayerChoiceType;
        createChaseAlgorithmCut(type, 0);
    } else if (type == CAMERA_ALGORITHM_WEBCAM) {
        if (CamSwitchRecord.IsInVolume) {
            createChaseAlgorithmCut(CamSwitchRecord.VolumeType, CamSwitchRecord.TriggerAction);
        } else if (CamSwitchRecord.IsSlow) {
            createChaseAlgorithmCut(CAMERA_ALGORITHM_CHASE_SPOKE, 0);
        } else {
            createChaseAlgorithmCut(CamSwitchRecord.PlayerChoiceType, 0);
        }
    } else {
        createChaseAlgorithmCut(type, 0);
    }
    CamSwitchRecord.LatestReplayType = type;
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_Volume__22cChaseCameraController12eCamAlgoTypeP9cCTActionf);
#ifdef SKIP_ASM
// A camera trigger volume picks an algorithm, or hands back to the player's choice. Replays other than the
// webcam keep their own camera.
void cChaseCameraController::switchCamera_Volume(eCamAlgoType type, cCTAction* action, float blendRate)
{
    if (type == CAMERA_ALGORITHM_CHASE_PREFERRED) {
        type = CamSwitchRecord.PlayerChoiceType;
        CamSwitchRecord.IsInVolume = 0;
    } else {
        CamSwitchRecord.IsInVolume = 1;
        CamSwitchRecord.VolumeType = type;
        CamSwitchRecord.TriggerAction = action;
    }
    bool doSwitch = CamSwitchRecord.IsInReplay ? CamSwitchRecord.LatestReplayType == CAMERA_ALGORITHM_WEBCAM : true;
    if (doSwitch) {
        createChaseAlgorithmBlend(type, action, blendRate);
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_Chapter__22cChaseCameraController);
#ifdef SKIP_ASM
// Blends back to the latest replay camera at a replay chapter, or to the player's choice if that is the webcam.
void cChaseCameraController::switchCamera_Chapter()
{
    CamSwitchRecord.IsInVolume = 0;
    eCamAlgoType type = CamSwitchRecord.LatestReplayType == CAMERA_ALGORITHM_WEBCAM
        ? CamSwitchRecord.PlayerChoiceType
        : CamSwitchRecord.LatestReplayType;
    cCamera::invalidateSafePosition();
    createChaseAlgorithmBlend(type, 0, 1.0f);
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_SoftReset__22cChaseCameraController);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_SoftReset()
{
    CamSwitchRecord.IsInReplay = 0;
    CamSwitchRecord.IsInVolume = 0;
    CamSwitchRecord.IsSlow = 0;
    CamSwitchRecord.VolumeType = CamSwitchRecord.PlayerChoiceType;
    GoingSlow = 0;
    NumFramesSlowGround = 0;
    CamSwitchRecord.TriggerAction = 0;
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_Restart__22cChaseCameraController);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_Restart()
{
    switchCamera_SoftReset();
    createChaseAlgorithmCut(CamSwitchRecord.PlayerChoiceType, 0);
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_Slow__22cChaseCameraController);
#ifdef SKIP_ASM
// Blends to the spoke camera, unless in a volume or replay; slower on a handplant.
void cChaseCameraController::switchCamera_Slow()
{
    CamSwitchRecord.IsSlow = 1;
    if (!CamSwitchRecord.IsInVolume && !CamSwitchRecord.IsInReplay) {
        float blendSec = Target->getRider()->getMotionState() == MS_Handplant ? 1.2f : 0.6f;
        createChaseAlgorithmBlend(CAMERA_ALGORITHM_CHASE_SPOKE, 0, blendSec * (1.0f / 60.0f));
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_EndSlow__22cChaseCameraController);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_EndSlow()
{
    CamSwitchRecord.IsSlow = 0;
    if (!CamSwitchRecord.IsInVolume && !CamSwitchRecord.IsInReplay) {
        createChaseAlgorithmBlend(CamSwitchRecord.PlayerChoiceType, 0, 0.4f * (1.0f / 60.0f));
    }
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_EndRace__22cChaseCameraController);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_EndRace()
{
    if (!CamSwitchRecord.IsInVolume)
        createChaseAlgorithmBlend(CAMERA_ALGORITHM_CHASE_POST_RACE_1, 0, 0.016793445f);
}
#endif

INCLUDE_ASM("camera/race/racecontroller", switchCamera_EndPostRace__22cChaseCameraController);
#ifdef SKIP_ASM
void cChaseCameraController::switchCamera_EndPostRace()
{
    createChaseAlgorithmCut(CamSwitchRecord.PlayerChoiceType, 0);
}
#endif
