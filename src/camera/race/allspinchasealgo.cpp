#include "common.h"
#include "camera/cameraalgorithms.h"
#include "camera/cameratarget.h"
#include "ai/rider.h"

INCLUDE_ASM("camera/race/allspinchasealgo", update__20cSPOKEChaseAlgorithm);

INCLUDE_ASM("camera/race/allspinchasealgo", func_001783E0);

INCLUDE_ASM("camera/race/allspinchasealgo", __24cSUPERPIPEChaseAlgorithmRC8t4VectorT1);
#ifdef SKIP_ASM
cSUPERPIPEChaseAlgorithm::cSUPERPIPEChaseAlgorithm(const t4Vector& point1, const t4Vector& point2)
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_SUPERPIPE;
    Point1 = point1;
    Point2 = point2;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", _$_24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
cSUPERPIPEChaseAlgorithm::~cSUPERPIPEChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRestDrop__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
float cSUPERPIPEChaseAlgorithm::getRestDrop()
{
    return 61.68796f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRaceCamFinalPhaseData__24cSUPERPIPEChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->PitchBlendingMaxAngleDown = 6.6548877f;
    data->PitchBlendingMaxAngleUp = 16.140757f;
    data->PitchBlendingSmoothnessDown = 0.84256876f;
    data->PitchBlendingSmoothnessUp = 0.9264263f;
    data->DoPitchBlending = true;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getIdealPosition__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
// 98.68%: retail's frame is 0x10 bigger, so the stack slots differ (see docs/problematic_functions.md).
// The target projected onto the pipe's axis (Point1 to Point2), then 1500 back along it.
t4Vector cSUPERPIPEChaseAlgorithm::getIdealPosition()
{
    t4Vector axis = !(Point1 - Point2);
    t4Vector offset = Target->getPosition() - Point1;
    float t = (offset * axis) / (axis * axis);
    t4Vector projection = axis * t;
    t4Vector along = Point1 + projection;
    t4Vector back = axis * 1500.0f;
    return along - back;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getIdealTargetPos__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
t4Vector cSUPERPIPEChaseAlgorithm::getIdealTargetPos()
{
    return Target->getPosition() + t4Vector::ZAxis * -100.0f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", update__24cSUPERPIPEChaseAlgorithm);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::update()
{
    cChaseSetup setup;
    setupChaseData(setup, 0.27136135f, 0.9f, 0.29420722f, 0.851393f, 0.85f, 0.97f, 0.1f, 0.6f);
    View = 0.7853982f;
    Position = getIdealPosition();
    CamTargetPos = getIdealTargetPos();
    t4Vector offset = CamTargetPos - Position;
    float distance = ~offset;
    if (distance < 1.0f) {
        offset = t4Vector::XAxis * 600.0f;
    } else if (600.0f < distance) {
        offset *= 600.0f / distance;
        Position = CamTargetPos - offset;
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", snap__24cSUPERPIPEChaseAlgorithmi);
#ifdef SKIP_ASM
void cSUPERPIPEChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        Position = getIdealPosition();
        CamTargetPos = getIdealTargetPos();
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(559.744f, 300.0f);
        update();
    }
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", __26cPOST_RACE_1ChaseAlgorithmP18cRiderCameraTarget);

INCLUDE_ASM("camera/race/allspinchasealgo", _$_26cPOST_RACE_1ChaseAlgorithm);
#ifdef SKIP_ASM
cPOST_RACE_1ChaseAlgorithm::~cPOST_RACE_1ChaseAlgorithm()
{
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRestDrop__26cPOST_RACE_1ChaseAlgorithm);
#ifdef SKIP_ASM
float cPOST_RACE_1ChaseAlgorithm::getRestDrop()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", getRaceCamFinalPhaseData__26cPOST_RACE_1ChaseAlgorithmP22cRaceCamFinalPhaseData);
#ifdef SKIP_ASM
void cPOST_RACE_1ChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData* data)
{
    data->DoPitchBlending = false;
}
#endif

INCLUDE_ASM("camera/race/allspinchasealgo", update__26cPOST_RACE_1ChaseAlgorithm);

INCLUDE_ASM("camera/race/allspinchasealgo", snap__26cPOST_RACE_1ChaseAlgorithmi);
#ifdef SKIP_ASM
void cPOST_RACE_1ChaseAlgorithm::snap(int viewIndex)
{
    if (viewIndex == Target->getRider()->getAIIndex()) {
        cLookAtChaseAlgorithm::snap(viewIndex);
        setupInitialCamDir(100.0f, 100.0f);
        update();
    }
}
#endif

