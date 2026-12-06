#include "common.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "camera/cameraalgorithms.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "eamath.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("camera/race/lookbackchasealgo", __23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::cLookBackChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LOOKBACK;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", _$_23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
cLookBackChaseAlgorithm::~cLookBackChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", getRestDrop__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
float cLookBackChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", getRaceCamFinalPhaseData__23cLookBackChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", update__23cLookBackChaseAlgorithm);
#ifdef SKIP_ASM
// Looks back at the rider, then slides the look-at point to the target's projection on the view line.
void cLookBackChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    setupHalfPipeCam(setup);
    updateCamTarget(setup);
    setupCamDirection(setup);
    updateFollowDistance(setup, 193.19983f, 0.0f, 76.68663f, 0.0f, 1.7668397f, 0.92397803f, 0.907415f);
    updateDropWithSpeed(setup, 0.0f, 1.2432045f, 0.0f, 0.0f, 0.97839177f);
    updateFOVWithSpeed(setup, 0.0f, 0.9927758f, 1.0f, 0.95f);
    updateCamTargetLate(setup, 0.72122616f, 0.0108226f, 0.22186217f, 0.54256654f, 0.9241908f);
    updateSlowSpeedCam(setup, 15.0f, 1.5f, 1.5f);
    updateLateralShift(setup, 0.13458502f, 1.766399f);
    t4Vector look = CamTargetPos - Position;
    float length = ~look;
    look *= (length + 294.93588f) / length;
    t4Vector eye = Position + look;
    t4Vector toTarget = Target->getPosition() - eye;
    t4Vector targetPos = look * ((toTarget * look) / (look * look)) + eye;
    CamTargetPos = targetPos;
    Position = eye;
}
#endif

INCLUDE_ASM("camera/race/lookbackchasealgo", snap__23cLookBackChaseAlgorithmi);
#ifdef SKIP_ASM
void cLookBackChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/lookbackchasealgo", _vt$23cLookBackChaseAlgorithm);

