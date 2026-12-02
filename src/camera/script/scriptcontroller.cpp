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

INCLUDE_ASM("camera/script/scriptcontroller", __23cScriptCameraControlleriP7cCamera);
#ifdef SKIP_ASM
cScriptCameraController::cScriptCameraController(int viewIndex, cCamera* camera)
    : cCameraController(camera)
{
    Type = CAMERA_CONTROLLER_SCRIPT;
    ScriptObj = new ("ScriptObjCamArray", 0, 0) cScriptObjCamera*[2];
    for (int i = 0; i < 2; i++) {
        ScriptObj[i] = new ("ScriptObjCam", 0, 0) cScriptObjCamera(viewIndex);
        ScriptObj[i]->InitScriptObject();
    }
    IsActive = false;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", _$_23cScriptCameraController);
#ifdef SKIP_ASM
cScriptCameraController::~cScriptCameraController()
{
    for (int i = 0; i < 2; i++) {
        ScriptObj[i]->DeInitScriptObject();
        delete ScriptObj[i];
    }
    delete[] ScriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", addCamera__23cScriptCameraControllerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Makes the algorithm for the script camera's type of entity and adds it to the list.
void cScriptCameraController::addCamera(cScriptObjCamera* scriptCamera)
{
    cScriptAlgorithm* algorithm;
    switch (scriptCamera->GetCameraEntity()->GetPlayer()->GetType()) {
    case 0:
        algorithm = new ("Manual Script Camera Algo", 0x20000000, 0) cScriptManualAlgorithm;
        break;
    case 1:
        algorithm = new ("Target Script Camera Algo", 0x20000000, 0) cScriptPointAlgorithm;
        break;
    case 2:
        algorithm = new ("Subject Script Camera Algo", 0x20000000, 0) cScriptTargetAlgorithm;
        break;
    case 3:
        algorithm = new ("Algorithmic Script Camera Algo", 0x20000000, 0) cScriptRelativeAlgorithm;
        break;
    default:
        return;
    }
    algorithm->setScriptObj(scriptCamera);
    scriptCamera->SetCameraAlgorithm(algorithm);
    addAlgorithm(algorithm, true);
    IsActive = true;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", removeCamera__23cScriptCameraControllerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Takes the script camera's algorithm out of the list; the controller goes inactive when none are left.
void cScriptCameraController::removeCamera(cScriptObjCamera* scriptCamera)
{
    if (IsActive) {
        cCameraAlgoList* list = getAlgorithmList();
        for (cCameraAlgoListNode* node = list->begin(); node; node = node->getNext()) {
            cCameraAlgorithm* algorithm = scriptCamera->GetCameraAlgorithm();
            if (node->getAlgorithm() == algorithm) {
                list->remove(node);
                break;
            }
        }
        if (list->length() <= 0) {
            IsActive = false;
        }
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", addAlgorithm__23cScriptCameraControllerP16cCameraAlgorithmb);
#ifdef SKIP_ASM
void cScriptCameraController::addAlgorithm(cCameraAlgorithm* algorithm, bool replace)
{
    getAlgorithmList()->insert(algorithm, 1.0f, replace);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__23cScriptCameraController);
#ifdef SKIP_ASM
// 3t^2 - 2t^3, held at 1.
static inline float smoothStep_0_to_1(const float t)
{
    float s = 3.0f * (t * t) - 2.0f * (t * t) * t;
    if (s > 1.0f) {
        s = 1.0f;
    }
    return s;
}

// Reads each scripted camera's weight and updates its algorithm.
void cScriptCameraController::update()
{
    for (cCameraAlgoListNode* node = getAlgorithmList()->begin(); node; node = node->getNext()) {
        node->Weight = static_cast<cScriptAlgorithm*>(node->getAlgorithm())->getScriptObj()->GetCameraWeight();
        node->SmoothWeight = smoothStep_0_to_1(node->Weight);
        node->getAlgorithm()->update();
    }
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptAlgorithm::cScriptAlgorithm()
{
    ScriptObj = 0;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_GENERIC;
    Controller = SSXApp->getGame()->getGameView(0)->ScriptController;
    Target = t4Vector::Origin;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", setScriptObj__16cScriptAlgorithmP16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptAlgorithm::setScriptObj(cScriptObjCamera* scriptCamera)
{
    ScriptObj = scriptCamera;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getScriptObj__16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptObjCamera* cScriptAlgorithm::getScriptObj()
{
    return ScriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", __22cScriptManualAlgorithm);
#ifdef SKIP_ASM
cScriptManualAlgorithm::cScriptManualAlgorithm()
{
    Position = t4Vector::Origin;
    Heading = 0.0f;
    Pitch = 0.0f;
    Roll = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_MANUAL;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snap__22cScriptManualAlgorithmi);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", snapCurrent__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::update()
{
    cScriptPlayerEntity* player = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraManual* header = GetSSXCameraManualHeader(player);
    const t4Matrix& base = ScriptObj->mBaseTransform;
    Near = header->nearPlane;
    Far = header->farPlane;
    GetSSXCameraManualFrame(player, &FrameInfo);
    View = deg2rad(FrameInfo.fov);
    Position = t4Vector(FrameInfo.posX, FrameInfo.posY, FrameInfo.posZ, 1.0f);
    Position = base * Position;
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;
    Target = base * t4Vector(FrameInfo.targetX, FrameInfo.targetY, FrameInfo.targetZ, 1.0f);

    t4Vector direction = Target - Position;
    Heading = EA::Math::fATan2(direction.y, direction.x);
    Pitch = EA::Math::fATan2(direction.z, ~t2Vector(direction));

    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getPose__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
// The camera's matrix: the jittered position, then roll, pitch and heading.
tPose cScriptManualAlgorithm::getPose()
{
    t4Matrix transform;
    transform.setIdentity();
    transform.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    transform.rotate(t4Vector::XAxis, Roll + Jitterer.func_001603F0());
    transform.rotate(t4Vector::YAxis, -Pitch);
    transform.rotate(t4Vector::ZAxis, Heading);
    return tPose(transform);
}
#endif
