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

INCLUDE_ASM("camera/script/scriptcontroller", func_00167DE8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E18__Fv);
#ifdef SKIP_ASM
void func_00167E18() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E20__Fv);
#ifdef SKIP_ASM
void func_00167E20() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E28__Fv);
#ifdef SKIP_ASM
void func_00167E28() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getDefaultView__16cCameraAlgorithm);
#ifdef SKIP_ASM
float cCameraAlgorithm::getDefaultView()
{
    return EA::Math::kPi * 0.25f;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", getTargetPos__16cCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cCameraAlgorithm::getTargetPos()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E58__Fv);
#ifdef SKIP_ASM
void func_00167E58() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E60__Fv);
#ifdef SKIP_ASM
void func_00167E60() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E68);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E90__Fv);
#ifdef SKIP_ASM
void func_00167E90() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167E98);

INCLUDE_ASM("camera/script/scriptcontroller", _$_21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
cBasicCameraAlgorithm::~cBasicCameraAlgorithm() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167ED0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167EE0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167EE8);

INCLUDE_ASM("camera/script/scriptcontroller", getPosition__21cBasicCameraAlgorithm);
#ifdef SKIP_ASM
t4Vector cBasicCameraAlgorithm::getPosition()
{
    return Position;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167F00);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167F08);

INCLUDE_ASM("camera/script/scriptcontroller", _$_22cManualCameraAlgorithm);

INCLUDE_ASM("camera/script/scriptcontroller", _$_22cEditorCameraAlgorithm);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167F70);

INCLUDE_ASM("camera/script/scriptcontroller", getTargetPos__15cChaseAlgorithm);
#ifdef SKIP_ASM
t4Vector cChaseAlgorithm::getTargetPos()
{
    return CamTargetPos;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FB0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FB8__Fv);
#ifdef SKIP_ASM
void func_00167FB8() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FC0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FC8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FD0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FD8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FE0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FE8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FF0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00167FF8__Fv);
#ifdef SKIP_ASM
void func_00167FF8() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168000__Fv);
#ifdef SKIP_ASM
void func_00168000() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168008__Fv);
#ifdef SKIP_ASM
void func_00168008() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168010__Fv);
#ifdef SKIP_ASM
void func_00168010() {}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_00168018);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168020);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168028);

INCLUDE_ASM("camera/script/scriptcontroller", _$_13cSimpleCamera);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168060);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168080);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168088);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168090);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168098);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680A0);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680A8);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680B0);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680B8);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680C8);

INCLUDE_ASM("camera/script/scriptcontroller", setPose__13cSimpleCameraRC5tPose);
#ifdef SKIP_ASM
void cSimpleCamera::setPose(const tPose& pose)
{
    Pose = pose;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", func_001680F0);

INCLUDE_ASM("camera/script/scriptcontroller", func_001680F8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168100);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168108);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168110);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168118);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168120);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168128);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168130);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168138);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168140);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168148);

INCLUDE_ASM("camera/script/scriptcontroller", verify__21cLookAtChaseAlgorithm);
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

INCLUDE_ASM("camera/script/scriptcontroller", func_00168298);

INCLUDE_ASM("camera/script/scriptcontroller", func_001682B8);

INCLUDE_ASM("camera/script/scriptcontroller", func_001682F8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168320);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168330);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168338);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168508);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168650);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168690);

INCLUDE_ASM("camera/script/scriptcontroller", func_001686B8);

INCLUDE_ASM("camera/script/scriptcontroller", func_001686C8);

INCLUDE_ASM("camera/script/scriptcontroller", func_001686D0);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168940);

INCLUDE_ASM("camera/script/scriptcontroller", func_001689C8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168A08);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168A30);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168A40);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168A70);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168C50);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168CD8);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168D18);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168D40);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168D50);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168D80);

INCLUDE_ASM("camera/script/scriptcontroller", func_00168F60);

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

