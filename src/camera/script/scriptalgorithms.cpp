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
    t4Matrix matrix = t4Matrix::Identity;
    matrix.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    matrix.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    matrix.rotate(t4Vector::YAxis, -Pitch);
    matrix.rotate(t4Vector::ZAxis, Heading);
    return tPose(matrix);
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
    Position = t4Vector(FrameInfo.posX, FrameInfo.posY, FrameInfo.posZ, Position.w);
    Position = baseTransform * Position;
    Target = rider->getPosition() + rider->getFront() * (FrameInfo.targetLeadDistance * scale.y) +
             rider->getUp() * (FrameInfo.targetLeadHeight * scale.x);
    t4Vector look = Target - Position;
    Heading = EA::Math::fATan2(look.y, look.x);
    Pitch = EA::Math::fATan2(look.z, ~t2Vector(look.x, look.y));
    Jitterer.updatePositionalJitter(FrameInfo.jitterFocus);
    Jitterer.updateRollJitter(FrameInfo.jitterRoll);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
// Position plus the positional shake, turned by Roll (plus the roll shake), -Pitch and Heading.
tPose cScriptTargetAlgorithm::getPose()
{
    t4Matrix matrix = t4Matrix::Identity;
    matrix.translate(Position + Jitterer.getPositionalJitter(Heading, Pitch));
    matrix.rotate(t4Vector::XAxis, Roll + Jitterer.getRollJitter());
    matrix.rotate(t4Vector::YAxis, -Pitch);
    matrix.rotate(t4Vector::ZAxis, Heading);
    return tPose(matrix);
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

INCLUDE_ASM("camera/script/scriptalgorithms", snapCurrent__24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
void cScriptRelativeAlgorithm::snapCurrent()
{
    snap(0);
}
#endif

INCLUDE_ASM("camera/script/scriptalgorithms", update__24cScriptRelativeAlgorithm);

INCLUDE_ASM("camera/script/scriptalgorithms", getPose__24cScriptRelativeAlgorithm);
