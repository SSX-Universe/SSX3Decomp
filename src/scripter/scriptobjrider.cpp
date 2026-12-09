#include "common.h"
#include "scripter/scriptobjrider.h"
#include "scripter/scanimmgr.h"
#include "scripter/scsndmgr.h"
#include "scripter/ssxscriptengine.h"
#include "ai/rider.h"

INCLUDE_ASM("scripter/scriptobjrider", __15cScriptObjRider);
#ifdef SKIP_ASM
cScriptObjRider::cScriptObjRider()
    : cScriptObject(3)
{
    mpAnimBankInfo = 0;
    mpSoundBankInfo = 0;
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", OnStartObjectUse__15cScriptObjRideri);
#ifdef SKIP_ASM
// 99.37%: the matrix pointers are in different saved registers, see docs/problematic_functions.md.
// Places the rider's base transform: the actor's own offset and rotation, then the anchor it is attached to.
void cScriptObjRider::OnStartObjectUse(int playerId)
{
    cScriptObject::OnStartObjectUse(playerId);
    cScriptPlayerEntity* entity = mpEntity;
    t4Matrix& base = mBaseTransform;
    base.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
    const tSSXHeaderActor* header = GetSSXActorHeader(entity);
    mBaseRotX = deg2rad(header->baseRotX);
    mBaseRotY = deg2rad(header->baseRotY);
    mBaseRotZ = deg2rad(header->baseRotZ);

    // The actor's own offset and rotation.
    t4Vector offset(header->basePosX, header->basePosY, header->basePosZ, 1.0f);
    t4Matrix local = t4Matrix::Identity;
    local.translate(offset);
    local.rotate(t4Vector::ZAxis, -mBaseRotZ);
    local.rotate(t4Vector::YAxis, mBaseRotY);
    local.rotate(t4Vector::XAxis, mBaseRotX);

    // The anchor it is placed against.
    t4Vector anchor;
    float roll, pitch, yaw;
    ScriptEngine->GetAnchorOrientation(header->anchorPos, entity->GetOwner(), anchor, roll, pitch, yaw);
    base.translate(anchor);
    base.rotate(t4Vector::ZAxis, -yaw);
    base.rotate(t4Vector::YAxis, pitch);
    base.rotate(t4Vector::XAxis, roll);
    base *= local;
    mBaseRotX += roll;
    mBaseRotY += pitch;
    mBaseRotZ += yaw;

    const tSSXScriptHeader* script = GetSSXScriptHeader(entity->GetOwner());
    mpAnimBankInfo = ScriptEngine->GetAnimationBankInfo(script->bankNum);
    mpSoundBankInfo = ScriptEngine->GetSoundBankInfo(script->bankNum);
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", OnEndObjectUse__15cScriptObjRideri);
#ifdef SKIP_ASM
void cScriptObjRider::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
    mBaseTransform.setIdentity();
    mBaseRotX = 0.0f;
    mBaseRotY = 0.0f;
    mBaseRotZ = 0.0f;
    mpAnimBankInfo = 0;
    mpSoundBankInfo = 0;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", IsMatchingEntity__15cScriptObjRiderP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
bool cScriptObjRider::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    if (type == 5) {
        cRider* rider = GetAttachedRider();
        if (rider->isLoaded()) {
            int identity = rider->getIdentity();
            int characterBit = kCharacterMappingTable[identity];
            const tSSXHeaderActor* header = GetSSXActorHeader(pEntity);
            if (header->character == 0 || (header->character & characterBit) != 0) {
                return IsSuitableRole(rider, header->role, pEntity->GetOwner());
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", ScriptAnimIDToGameAnimInfo__15cScriptObjRideriRiT2);
#ifdef SKIP_ASM
void cScriptObjRider::ScriptAnimIDToGameAnimInfo(int scriptAnim, int& anim, int& bankNum)
{
    bankNum = mpAnimBankInfo->bankNum;
    anim = mpAnimBankInfo->pTableAnimID[scriptAnim];
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", ScriptSoundIDToGameSoundInfo__15cScriptObjRideriRiT2);
#ifdef SKIP_ASM
void cScriptObjRider::ScriptSoundIDToGameSoundInfo(int scriptSound, int& sound, int& bankNum)
{
    bankNum = mpSoundBankInfo->bankNum;
    sound = scriptSound;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", IsSuitableRole__15cScriptObjRiderP6cRideriP17cScriptPlayerMain);
#ifdef SKIP_ASM
bool cScriptObjRider::IsSuitableRole(cRider* rider, int role, cScriptPlayerMain* player)
{
    switch (role) {
    case 1 ... 21:
        return ScriptEngine->GetSubjectRider(role - 1, player) == rider;
    case 0:
        return true;
    default:
        return false;
    }
}
#endif

