#include "common.h"
#include "camera/cameraalgorithms.h"
#include "eamath.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptentity.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "animation/animmodel.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "bx/memman.h"
#include "camera/cameracontroller.h"
#include "camera/cameraalgolist.h"
#include "camera/cameratarget.h"
#include "camera/camera.h"

INCLUDE_ASM("camera/script/scriptalgorithms", __16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptAlgorithm::cScriptAlgorithm()
{
    ScriptObj = 0;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_GENERIC;
    Controller = SSXApp->getGame()->getGameView(0)->ScriptController;
    Target = t4Vector::Origin;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", setScriptObj__16cScriptAlgorithmP16cScriptObjCamera);
#ifdef SKIP_ASM
void cScriptAlgorithm::setScriptObj(cScriptObjCamera* scriptObj)
{
    ScriptObj = scriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getScriptObj__16cScriptAlgorithm);
#ifdef SKIP_ASM
cScriptObjCamera* cScriptAlgorithm::getScriptObj()
{
    return ScriptObj;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", __22cScriptManualAlgorithm);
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

INCLUDE_ASM("camera/script/scriptalgorithms", snap__22cScriptManualAlgorithmi);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
void cScriptManualAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__22cScriptManualAlgorithm);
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
    Heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    Pitch = EA::Math::fATan2(direction.Vector.Z, ~t2Vector(direction));

    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__22cScriptManualAlgorithm);
#ifdef SKIP_ASM
// The camera's matrix: the jittered position, then roll, pitch and heading.
tPose cScriptManualAlgorithm::getPose()
{
    t4Matrix mat;
    mat.setIdentity();
    mat.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    mat.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    mat.rotate(t4Vector::YAxis, -Pitch);
    mat.rotate(t4Vector::ZAxis, Heading);
    return tPose(mat);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", __21cScriptPointAlgorithm);
#ifdef SKIP_ASM
cScriptPointAlgorithm::cScriptPointAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_POINT;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snap__21cScriptPointAlgorithmi);
#ifdef SKIP_ASM
void cScriptPointAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__21cScriptPointAlgorithm);
#ifdef SKIP_ASM
void cScriptPointAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__21cScriptPointAlgorithm);
#ifdef SKIP_ASM
// Plays the script's target-camera frame: the angles (degrees) are offset by the script object's base rotation,
// the target goes through its base transform, and the camera sits targetDistance back along the look vector.
void cScriptPointAlgorithm::update()
{
    cScriptPlayerEntity* entity = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraTarget* header = GetSSXCameraTargetHeader(entity);
    t4Matrix& baseTransform = ScriptObj->mBaseTransform;
    Near = header->nearPlane;
    Far = header->farPlane;
    GetSSXCameraTargetFrame(entity, &FrameInfo);
    Near = header->nearPlane;
    Far = header->farPlane;
    View = deg2rad(FrameInfo.fov);
    Heading = deg2rad(FrameInfo.heading) + ScriptObj->mBaseRotZ;
    Pitch = deg2rad(FrameInfo.pitch) + ScriptObj->mBaseRotY;
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;
    Target = baseTransform * t4Vector(FrameInfo.targetX, FrameInfo.targetY, FrameInfo.targetZ, 1.0f);
    float sinHeading, cosHeading, sinPitch, cosPitch;
    EA::Math::fSinCos(Heading, sinHeading, cosHeading);
    EA::Math::fSinCos(Pitch, sinPitch, cosPitch);
    t4Vector look(cosPitch * cosHeading, cosPitch * sinHeading, sinPitch, 0.0f);
    Position = Target - look * FrameInfo.targetDistance;
    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__21cScriptPointAlgorithm);
#ifdef SKIP_ASM
// Position plus the positional shake, turned by Roll (plus the roll shake), -Pitch and Heading.
tPose cScriptPointAlgorithm::getPose()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    mat.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    mat.rotate(t4Vector::YAxis, -Pitch);
    mat.rotate(t4Vector::ZAxis, Heading);
    return tPose(mat);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", __22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
cScriptTargetAlgorithm::cScriptTargetAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_TARGET;
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snap__22cScriptTargetAlgorithmi);
#ifdef SKIP_ASM
void cScriptTargetAlgorithm::snap(int viewIndex)
{
    update();
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
void cScriptTargetAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
// Places the camera from the script's subject frame (through the base transform) and aims it at the subject rider
// (the first rider when the script names none), led along its front and up by the frame's distances, scaled by the
// rider model's scale.
void cScriptTargetAlgorithm::update()
{
    cScriptPlayerEntity* entity = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraSubject* header = GetSSXCameraSubjectHeader(entity);
    t4Matrix& baseTransform = ScriptObj->mBaseTransform;
    cRider* rider = ScriptEngine->GetSubjectRider(header->subject, entity->GetOwner());
    if (rider == 0) {
        rider = SSXApp->Game->AI->getRider(0);
    }
    Near = header->nearPlane;
    Far = header->farPlane;
    GetSSXCameraSubjectFrame(entity, &FrameInfo);
    t4Vector scale = rider->getAnimModel()->ScaleVect;
    View = deg2rad(FrameInfo.fov);
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;
    Position = t4Vector(FrameInfo.posX, FrameInfo.posY, FrameInfo.posZ, Position.Vector.W);
    Position = baseTransform * Position;
    Target = rider->getPosition() + rider->getFront() * (FrameInfo.targetLeadDistance * scale.Vector.Y) +
             rider->getUp() * (FrameInfo.targetLeadHeight * scale.Vector.X);
    t4Vector look = Target - Position;
    Heading = EA::Math::fATan2(look.Vector.Y, look.Vector.X);
    Pitch = EA::Math::fATan2(look.Vector.Z, ~t2Vector(look.Vector.X, look.Vector.Y));
    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
// Position plus the positional shake, turned by Roll (plus the roll shake), -Pitch and Heading.
tPose cScriptTargetAlgorithm::getPose()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    mat.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    mat.rotate(t4Vector::YAxis, -Pitch);
    mat.rotate(t4Vector::ZAxis, Heading);
    return tPose(mat);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", __24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
cScriptRelativeAlgorithm::cScriptRelativeAlgorithm()
{
    Position = t4Vector::Origin;
    Roll = 0.0f;
    Heading = 0.0f;
    Pitch = 0.0f;
    AlgorithmType = CAMERA_ALGORITHM_SCRIPT_RELATIVE;
}
#endif

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$24cScriptRelativeAlgorithm);

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$22cScriptTargetAlgorithm);

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$21cScriptPointAlgorithm);

INCLUDE_ASM("camera/script/scriptalgorithms", snap__24cScriptRelativeAlgorithmi);
#ifdef SKIP_ASM
// Aims at the subject rider (the first rider when the script names none), led along its front and up, and puts
// the camera at the frame's optimal distance, pitch and heading from that point. The angles are relative to the
// rider's front unless the header says they are world angles.
void cScriptRelativeAlgorithm::snap(int viewIndex)
{
    cScriptPlayerEntity* pPlayer = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraAlgorithmic* pHeader = GetSSXCameraAlgorithmicHeader(pPlayer);
    GetSSXCameraAlgorithmicFrame(pPlayer, &FrameInfo);
    Near = pHeader->nearPlane;
    Far = pHeader->farPlane;
    View = deg2rad(FrameInfo.fov);
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;

    cRider* pRider = ScriptEngine->GetSubjectRider(pHeader->subject, pPlayer->GetOwner());
    if (pRider == 0) {
        pRider = SSXApp->Game->AI->getRider(0);
    }
    t4Vector charScaleVect = pRider->getAnimModel()->ScaleVect;
    Target = pRider->getPosition() + (FrameInfo.targetLeadDistance * charScaleVect.Vector.Y) * pRider->getFront() +
             (FrameInfo.targetLeadHeight * charScaleVect.Vector.X) * pRider->getUp();

    float optPitch;
    float optHead;
    float optDist;
    if (!pHeader->areAnglesWorldRelative) {
        t4Vector front = pRider->getFront();
        const t4Vector& tFront = front;
        optPitch = deg2rad(FrameInfo.optimalPitch);
        optPitch = EA::Math::fATan2(front.Vector.Z, ~t2Vector(front)) - optPitch;
        optHead = deg2rad(FrameInfo.optimalHeading) + EA::Math::fATan2(tFront.Vector.Y, tFront.Vector.X);
        optDist = FrameInfo.optimalTargetDistance;
    } else {
        optPitch = deg2rad(FrameInfo.optimalPitch);
        optHead = deg2rad(FrameInfo.optimalHeading);
        optDist = FrameInfo.optimalTargetDistance;
    }
    optPitch += ScriptObj->mBaseRotY;
    optHead += ScriptObj->mBaseRotZ;

    float sinHead;
    float cosHead;
    float sinPitch;
    float cosPitch;
    EA::Math::fSinCos(optHead, sinHead, cosHead);
    EA::Math::fSinCos(optPitch, sinPitch, cosPitch);
    t4Vector look(cosPitch * cosHead, cosPitch * sinHead, -sinPitch, 0.0f);
    Position = Target - look * optDist;
    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
void cScriptRelativeAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
// As snap, but the camera moves toward the ideal position by the header's stickiness, no faster than its
// maximum speed, and then looks at the target.
void cScriptRelativeAlgorithm::update()
{
    cScriptPlayerEntity* pPlayer = ScriptObj->GetCameraEntity()->GetPlayer();
    tSSXHeaderCameraAlgorithmic* pHeader = GetSSXCameraAlgorithmicHeader(pPlayer);
    cRider* pRider = ScriptEngine->GetSubjectRider(pHeader->subject, pPlayer->GetOwner());
    if (pRider == 0) {
        pRider = SSXApp->Game->AI->getRider(0);
    }
    Near = pHeader->nearPlane;
    Far = pHeader->farPlane;
    GetSSXCameraAlgorithmicFrame(pPlayer, &FrameInfo);
    View = deg2rad(FrameInfo.fov);
    Roll = deg2rad(FrameInfo.roll) + ScriptObj->mBaseRotX;

    float optPitch;
    float optHead;
    float optDist;
    if (!pHeader->areAnglesWorldRelative) {
        t4Vector front = pRider->getFront();
        const t4Vector& tFront = front;
        optPitch = deg2rad(FrameInfo.optimalPitch);
        optPitch = EA::Math::fATan2(front.Vector.Z, ~t2Vector(front)) - optPitch;
        optHead = deg2rad(FrameInfo.optimalHeading) + EA::Math::fATan2(tFront.Vector.Y, tFront.Vector.X);
        optDist = FrameInfo.optimalTargetDistance;
    } else {
        optPitch = deg2rad(FrameInfo.optimalPitch);
        optHead = deg2rad(FrameInfo.optimalHeading);
        optDist = FrameInfo.optimalTargetDistance;
    }
    optPitch += ScriptObj->mBaseRotY;
    optHead += ScriptObj->mBaseRotZ;

    t4Vector charScaleVect = pRider->getAnimModel()->ScaleVect;
    Target = pRider->getPosition() + (FrameInfo.targetLeadDistance * charScaleVect.Vector.Y) * pRider->getFront() +
             (FrameInfo.targetLeadHeight * charScaleVect.Vector.X) * pRider->getUp();

    float sinHead;
    float cosHead;
    float sinPitch;
    float cosPitch;
    EA::Math::fSinCos(optHead, sinHead, cosHead);
    EA::Math::fSinCos(optPitch, sinPitch, cosPitch);
    t4Vector look(cosPitch * cosHead, cosPitch * sinHead, -sinPitch, 0.0f);
    t4Vector idealPos = Target - look * optDist;
    t4Vector newPos = idealPos * pHeader->stickiness + Position * (1.0f - pHeader->stickiness);
    newPos.Vector.W = 1.0f;

    t4Vector delta = newPos - Position;
    float speed = ~delta * (1.0f / (1.0f / 60.0f));
    if (speed > pHeader->maxSpeed) {
        Position = Position + (pHeader->maxSpeed * (1.0f / 60.0f)) * !delta;
        Position.Vector.W = 1.0f;
    } else {
        Position = newPos;
    }

    t4Vector fLook = Target - Position;
    Heading = EA::Math::fATan2(fLook.Vector.Y, fLook.Vector.X);
    Pitch = EA::Math::fATan2(fLook.Vector.Z, ~t2Vector(fLook));
    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
// Position plus the positional shake, turned by Roll (plus the roll shake), -Pitch and Heading.
tPose cScriptRelativeAlgorithm::getPose()
{
    t4Matrix mat = t4Matrix::Identity;
    mat.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    mat.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    mat.rotate(t4Vector::YAxis, -Pitch);
    mat.rotate(t4Vector::ZAxis, Heading);
    return tPose(mat);
}
#endif

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$22cScriptManualAlgorithm);

INCLUDE_RODATA("camera/script/scriptalgorithms", _vt$16cScriptAlgorithm);

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo5To80__FPf);
#ifdef SKIP_ASM
// Clamps the float to 5.0f..80.0f (unnamed).
void clampTo5To80(float* value)
{
    *value = bracket(5.0f, *value, 80.0f);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo3000__FPf);
#ifdef SKIP_ASM
// Clamps the float to -3000.0f..3000.0f (unnamed).
void clampTo3000(float* value)
{
    *value = bracket(-3000.0f, *value, 3000.0f);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", wrapRadians__FPf);
#ifdef SKIP_ASM
// Wraps an angle in radians into a turn centred on 0 (unnamed).
void wrapRadians(float* angle)
{
    *angle = minradian(*angle);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", wrapClampRadians__FPf);
#ifdef SKIP_ASM
// Wraps an angle into a turn centred on 0, then clamps it to a quarter turn either way (unnamed).
void wrapClampRadians(float* angle)
{
    *angle = minradian(*angle);
    *angle = bracket(-1.5707964f, *angle, 1.5707964f);
}
#endif

void wrapRadians(float* angle);

INCLUDE_ASM("camera/script/scriptalgorithms", wrapDegrees__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees into a turn centred on 0, through wrapRadians in radians (unnamed).
void wrapDegrees(float* angle)
{
    float radians = deg2rad(*angle);
    wrapRadians(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif

void wrapClampRadians(float* angle);

INCLUDE_ASM("camera/script/scriptalgorithms", wrapClampDegrees__FPf);
#ifdef SKIP_ASM
// Wraps an angle in degrees and clamps it to a quarter turn either way, through wrapClampRadians in radians (unnamed).
void wrapClampDegrees(float* angle)
{
    float radians = deg2rad(*angle);
    wrapClampRadians(&radians);
    *angle = radians * 57.295776f; // 180 / pi
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo180__FPf);
#ifdef SKIP_ASM
// Clamps the float to -180.0f..180.0f (unnamed).
void clampTo180(float* value)
{
    *value = bracket(-180.0f, *value, 180.0f);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo0To10__FPf);
#ifdef SKIP_ASM
// Clamps the float to 0.0f..10.0f (unnamed).
void clampTo0To10(float* value)
{
    *value = bracket(0.0f, *value, 10.0f);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo0To30__FPf);
#ifdef SKIP_ASM
// Clamps the float to 0.0f..30.0f (unnamed).
void clampTo0To30(float* value)
{
    *value = bracket(0.0f, *value, 30.0f);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", clampTo10000__FPf);
#ifdef SKIP_ASM
// Clamps the float to -10000.0f..10000.0f (unnamed).
void clampTo10000(float* value)
{
    *value = bracket(-10000.0f, *value, 10000.0f);
}
#endif
