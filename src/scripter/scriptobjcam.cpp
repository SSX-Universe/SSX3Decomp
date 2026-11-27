#include "common.h"
#include "scripter/scriptobjcam.h"
#include "camera/cameracontroller.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/scriptobjcammgr.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"

INCLUDE_ASM("scripter/scriptobjcam", __16cScriptObjCamerai);
#ifdef SKIP_ASM
cScriptObjCamera::cScriptObjCamera(int viewIndex) : cScriptObject(1)
{
    mpCameraManager = 0;
    mpCameraEntity = 0;
    mPlayerID = -1;
    mWeight = 0.0f;
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
    mViewIndex = viewIndex;
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", SetCameraManager__16cScriptObjCameraP23cScriptObjCameraManager);
#ifdef SKIP_ASM
void cScriptObjCamera::SetCameraManager(cScriptObjCameraManager* manager)
{
    mpCameraManager = manager;
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", SetCameraEntity__16cScriptObjCameraP19cScriptEntityCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::SetCameraEntity(cScriptEntityCamera* entity)
{
    if (entity) {
        int playerId = cScriptDatabaseObject::GetDatabaseObject()->GetPlayerIDByEntity(entity);
        if (mpCameraEntity) {
            OnEndObjectUse(mPlayerID);
        }
        mpCameraEntity = entity;
        mPlayerID = playerId;
        OnStartObjectUse(playerId);
    } else if (mpCameraEntity) {
        mBaseTransform.setIdentity();
        mBaseRotX = 0.0f;
        mBaseRotY = 0.0f;
        mBaseRotZ = 0.0f;
        OnEndObjectUse(mPlayerID);
        mpCameraEntity = 0;
        mPlayerID = -1;
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", SetCameraWeight__16cScriptObjCameraf);
#ifdef SKIP_ASM
void cScriptObjCamera::SetCameraWeight(float weight)
{
    mWeight = weight;
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", IsInUseByPlayer__16cScriptObjCamerai);
#ifdef SKIP_ASM
bool cScriptObjCamera::IsInUseByPlayer(int playerID)
{
    if (mpCameraEntity == 0) {
        return false;
    }
    return cScriptDatabaseObject::GetDatabaseObject()->IsEntityInUseByPlayer(mpCameraEntity->GetDatabaseID(), playerID);
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", PauseObjScript__16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::PauseObjScript()
{
    mpCameraManager->PauseObjScript();
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", ResumeObjScript__16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::ResumeObjScript()
{
    mpCameraManager->ResumeObjScript();
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", OnStartObjectUse__16cScriptObjCamerai);
#ifdef SKIP_ASM
// In game, gives the camera to its view's script camera controller and switches to it if it is running.
void cScriptObjCamera::OnStartObjectUse(int playerId)
{
    cScriptObject::OnStartObjectUse(playerId);
    if (SSXApp->Game != 0) {
        mWeight = 1.0f;
        CalculateBaseTransform(mpCameraEntity);
        cCamera* camera = SSXApp->Game->getGameView(mViewIndex);
        camera->ScriptController->addCamera(this);
        if (camera->ScriptController->IsControllerActive()) {
            camera->setCurrentController(CAMERA_CONTROLLER_SCRIPT);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", OnEndObjectUse__16cScriptObjCamerai);
#ifdef SKIP_ASM
// Takes the camera off its view's script controller, going back to the chase camera if none are left.
void cScriptObjCamera::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
    if (SSXApp->Game != 0) {
        mWeight = 0.0f;
        cCamera* camera = SSXApp->Game->getGameView(mViewIndex);
        camera->ScriptController->removeCamera(this);
        if (!camera->ScriptController->IsControllerActive()) {
            camera->setCurrentController(CAMERA_CONTROLLER_CHASE);
            camera->getChaseController()->switchCamera_Restart();
            camera->Controller->snapCurrent();
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", CalculateBaseTransform__16cScriptObjCameraP19cScriptEntityCamera);

