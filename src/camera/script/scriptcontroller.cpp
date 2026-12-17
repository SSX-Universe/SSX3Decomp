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
void cScriptCameraController::addCamera(cScriptObjCamera* scriptObj)
{
    cScriptAlgorithm* algorithm;
    switch (scriptObj->GetCameraEntity()->GetPlayer()->GetType()) {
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
    algorithm->setScriptObj(scriptObj);
    scriptObj->SetCameraAlgorithm(algorithm);
    addAlgorithm(algorithm, true);
    IsActive = true;
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", removeCamera__23cScriptCameraControllerP16cScriptObjCamera);
#ifdef SKIP_ASM
// Takes the script camera's algorithm out of the list; the controller goes inactive when none are left.
void cScriptCameraController::removeCamera(cScriptObjCamera* scriptObj)
{
    if (IsActive) {
        cCameraAlgoList* list = getAlgorithmList();
        for (cCameraAlgoListNode* node = list->begin(); node; node = node->getNext()) {
            cCameraAlgorithm* algorithm = scriptObj->GetCameraAlgorithm();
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
void cScriptCameraController::addAlgorithm(cCameraAlgorithm* algorithm, bool deleteAlgorithmOnDestruction)
{
    getAlgorithmList()->insert(algorithm, 1.0f, deleteAlgorithmOnDestruction);
}
#endif

INCLUDE_ASM("camera/script/scriptcontroller", update__23cScriptCameraController);
#ifdef SKIP_ASM
// 3t^2 - 2t^3, held at 1.
static inline float smoothStep_0_to_1(const float x)
{
    float s = 3.0f * (x * x) - 2.0f * (x * x) * x;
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
