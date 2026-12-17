#include "common.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "camera/cameraalgorithms.h"
#include "camera/race/lazychasealgo.h"
#include "ai/rider.h"
#include "camera/cameratarget.h"
#include "eamath.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "confman/cmcamera.h"

INCLUDE_ASM("camera/race/lazychasealgo", __19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
cLazyChaseAlgorithm::cLazyChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_LAZY;
}
#endif

INCLUDE_ASM("camera/race/lazychasealgo", _$_19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
cLazyChaseAlgorithm::~cLazyChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/lazychasealgo", getRestDrop__19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
float cLazyChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/lazychasealgo", getRaceCamFinalPhaseData__19cLazyChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cLazyChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data_outArg)
{
    data_outArg->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/lazychasealgo", update__19cLazyChaseAlgorithm);
#ifdef SKIP_ASM
// The eye trails the target on a loose leash: it eases toward a point a fixed distance back, faster the farther off it is.
void cLazyChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, cfm_sav::Camera_Chase_Common_Setup_knormalVelMinSmoothness_COMMON, 0.9f, cfm_sav::Camera_Chase_Common_Setup_knormalVelStartSlope_COMMON, cfm_sav::Camera_Chase_Common_Setup_knormalVelEndSlope_COMMON, 0.85f, 0.97f, 0.1f, 0.6f);
    CamTargetPos = setup.TPos + t4Vector::ZAxis * cfm_sav::Camera_Chase_Lazy_Lazy_kLazyTargetRise_LAZY;
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance > 0.0f) {
        float nearDistance = cfm_sav::Camera_Chase_Lazy_Lazy_kLazynessMinDist_LAZY;
        offset *= cfm_sav::Camera_Chase_Lazy_Lazy_kLazyIdealDist_LAZY / distance;
        t4Vector eye = CamTargetPos - offset;
        float blend;
        if (distance >= nearDistance) {
            if (distance <= cfm_sav::Camera_Chase_Lazy_Lazy_kLazynessMaxDist_LAZY) {
                blend = (distance - nearDistance) / 587.385f;
            } else {
                blend = 1.0f;
            }
        } else {
            blend = 0.0f;
        }
        float keep = (1.0f - blend) * cfm_sav::Camera_Chase_Lazy_Lazy_kLazynessMax_LAZY + blend * cfm_sav::Camera_Chase_Lazy_Lazy_kLazynessMin_LAZY;
        Position = Position * keep + eye * (1.0f - keep);
    }
}
#endif

INCLUDE_ASM("camera/race/lazychasealgo", snap__19cLazyChaseAlgorithmi);
#ifdef SKIP_ASM
void cLazyChaseAlgorithm::snap(int subjectID)
{
    if (subjectID == Target->getRider()->getAIIndex()) {
        Position = Target->getPosition() + t4Vector::ZAxis * 100.0f - Target->getFront() * 200.0f;
        cLookAtChaseAlgorithm::snap(subjectID);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

INCLUDE_RODATA("camera/race/lazychasealgo", _vt$19cLazyChaseAlgorithm);

