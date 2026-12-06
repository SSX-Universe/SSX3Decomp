#include "common.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("camera/race/idlechasealgo", __19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
cIdleChaseAlgorithm::cIdleChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_IDLE;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", _$_19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
cIdleChaseAlgorithm::~cIdleChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", getRestDrop__19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
float cIdleChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", getRaceCamFinalPhaseData__19cIdleChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cIdleChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", update__19cIdleChaseAlgorithm);
#ifdef SKIP_ASM
// 98.0%: only the float registers of the zoom differ (see docs/problematic_functions.md).
// The eye stays put and only zooms: the field of view narrows as the target gets farther away.
void cIdleChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    CamTargetPos = Target->getPosition() + t4Vector::ZAxis * 13.495581f;
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance > 0.0f) {
        View = ((531.66046f / distance) <? 1.0f) * 0.78539819f; // <? because EA::Math::fMin does not match
    }
}
#endif

INCLUDE_ASM("camera/race/idlechasealgo", snap__19cIdleChaseAlgorithmi);
#ifdef SKIP_ASM
void cIdleChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        Position = Target->getPosition() + t4Vector::ZAxis * 100.05f + t4Vector::XAxis;
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/idlechasealgo", _vt$19cIdleChaseAlgorithm);

