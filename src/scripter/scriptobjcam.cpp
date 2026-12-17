#include "common.h"
#include "scripter/scriptobjcam.h"
#include "camera/cameracontroller.h"
#include "camera/camera.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/scriptobjcammgr.h"
#include "scripter/scriptentity.h"
#include "scripter/scriptdbobject.h"
#include "eamath.h"
#include "animation/animmodel.h"
#include "scripter/ssxscriptengine.h"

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
void cScriptObjCamera::SetCameraManager(cScriptObjCameraManager* pManager)
{
    mpCameraManager = pManager;
}
#endif

INCLUDE_ASM("scripter/scriptobjcam", SetCameraEntity__16cScriptObjCameraP19cScriptEntityCamera);
#ifdef SKIP_ASM
void cScriptObjCamera::SetCameraEntity(cScriptEntityCamera* pCameraEntity)
{
    if (pCameraEntity) {
        int playerId = cScriptDatabaseObject::GetDatabaseObject()->GetPlayerIDByEntity(pCameraEntity);
        if (mpCameraEntity) {
            OnEndObjectUse(mPlayerID);
        }
        mpCameraEntity = pCameraEntity;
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
void cScriptObjCamera::OnStartObjectUse(int playerID)
{
    cScriptObject::OnStartObjectUse(playerID);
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
void cScriptObjCamera::OnEndObjectUse(int playerID)
{
    cScriptObject::OnEndObjectUse(playerID);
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
#ifdef SKIP_ASM
// Places the camera's base transform from its entity's header. The manual, target and subject cameras take their
// own offset and rotation, then the anchor they are attached to; the algorithmic camera takes only its rotation.
// Any other entity type keeps the identity.
void cScriptObjCamera::CalculateBaseTransform(cScriptEntityCamera* pCameraEntity)
{
    cScriptPlayerEntity* entity = pCameraEntity->mpEntity;
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
    switch (entity->GetType()) {
    case 0: { // manual camera
        const tSSXHeaderCameraManual* header = GetSSXCameraManualHeader(entity);
        mBaseRotX = deg2rad(header->baseRotX);
        mBaseRotY = deg2rad(header->baseRotY);
        mBaseRotZ = deg2rad(header->baseRotZ);
        t4Vector offset(header->basePosX, header->basePosY, header->basePosZ, 1.0f);
        t4Matrix local = t4Matrix::Identity;
        local.translate(offset);
        local.rotate(t4Vector::ZAxis, -mBaseRotZ);
        local.rotate(t4Vector::YAxis, mBaseRotY);
        local.rotate(t4Vector::XAxis, mBaseRotX);
        t4Vector anchor;
        float roll, pitch, yaw;
        ScriptEngine->GetAnchorOrientation(header->anchorPos, entity->GetOwner(), anchor, roll, pitch, yaw);
        mBaseTransform.translate(anchor);
        mBaseTransform.rotate(t4Vector::ZAxis, -yaw);
        mBaseTransform.rotate(t4Vector::YAxis, pitch);
        mBaseTransform.rotate(t4Vector::XAxis, roll);
        mBaseTransform *= local;
        mBaseRotX += roll;
        mBaseRotY += pitch;
        mBaseRotZ += yaw;
        break;
    }
    case 1: { // target camera
        const tSSXHeaderCameraTarget* header = GetSSXCameraTargetHeader(entity);
        mBaseRotX = deg2rad(header->baseRotX);
        mBaseRotY = deg2rad(header->baseRotY);
        mBaseRotZ = deg2rad(header->baseRotZ);
        t4Vector offset(header->basePosX, header->basePosY, header->basePosZ, 1.0f);
        t4Matrix local = t4Matrix::Identity;
        local.translate(offset);
        local.rotate(t4Vector::ZAxis, -mBaseRotZ);
        local.rotate(t4Vector::YAxis, mBaseRotY);
        local.rotate(t4Vector::XAxis, mBaseRotX);
        t4Vector anchor;
        float roll, pitch, yaw;
        ScriptEngine->GetAnchorOrientation(header->anchorPos, entity->GetOwner(), anchor, roll, pitch, yaw);
        mBaseTransform.translate(anchor);
        mBaseTransform.rotate(t4Vector::ZAxis, -yaw);
        mBaseTransform.rotate(t4Vector::YAxis, pitch);
        mBaseTransform.rotate(t4Vector::XAxis, roll);
        mBaseTransform *= local;
        mBaseRotX += roll;
        mBaseRotY += pitch;
        mBaseRotZ += yaw;
        break;
    }
    case 2: { // subject camera
        const tSSXHeaderCameraSubject* header = GetSSXCameraSubjectHeader(entity);
        mBaseRotX = deg2rad(header->baseRotX);
        mBaseRotY = deg2rad(header->baseRotY);
        mBaseRotZ = deg2rad(header->baseRotZ);
        t4Vector offset(header->basePosX, header->basePosY, header->basePosZ, 1.0f);
        t4Matrix local = t4Matrix::Identity;
        local.translate(offset);
        local.rotate(t4Vector::ZAxis, -mBaseRotZ);
        local.rotate(t4Vector::YAxis, mBaseRotY);
        local.rotate(t4Vector::XAxis, mBaseRotX);
        t4Vector anchor;
        float roll, pitch, yaw;
        ScriptEngine->GetAnchorOrientation(header->anchorPos, entity->GetOwner(), anchor, roll, pitch, yaw);
        mBaseTransform.translate(anchor);
        mBaseTransform.rotate(t4Vector::ZAxis, -yaw);
        mBaseTransform.rotate(t4Vector::YAxis, pitch);
        mBaseTransform.rotate(t4Vector::XAxis, roll);
        mBaseTransform *= local;
        mBaseRotX += roll;
        mBaseRotY += pitch;
        mBaseRotZ += yaw;
        break;
    }
    case 3: { // algorithmic camera
        const tSSXHeaderCameraAlgorithmic* header = GetSSXCameraAlgorithmicHeader(entity);
        mBaseRotX = deg2rad(header->baseRotX);
        mBaseRotY = deg2rad(header->baseRotY);
        mBaseRotZ = deg2rad(header->baseRotZ);
        mBaseTransform.rotate(t4Vector::ZAxis, -mBaseRotZ);
        mBaseTransform.rotate(t4Vector::YAxis, mBaseRotY);
        mBaseTransform.rotate(t4Vector::XAxis, mBaseRotX);
        break;
    }
    }
}
#endif

