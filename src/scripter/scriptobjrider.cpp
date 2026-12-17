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
// Places the rider's base transform: the actor's own offset and rotation, then the anchor it is attached to.
void cScriptObjRider::OnStartObjectUse(int playerID)
{
    cScriptObject::OnStartObjectUse(playerID);
    cScriptPlayerEntity* entity = mpEntity;
    mBaseTransform.setIdentity();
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
    mBaseTransform.translate(anchor);
    mBaseTransform.rotate(t4Vector::ZAxis, -yaw);
    mBaseTransform.rotate(t4Vector::YAxis, pitch);
    mBaseTransform.rotate(t4Vector::XAxis, roll);
    mBaseTransform *= local;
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
void cScriptObjRider::OnEndObjectUse(int playerID)
{
    cScriptObject::OnEndObjectUse(playerID);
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
void cScriptObjRider::ScriptAnimIDToGameAnimInfo(int scriptAnimID, int& gameAnimIndex, int& gameAnimBankID)
{
    gameAnimBankID = mpAnimBankInfo->bankNum;
    gameAnimIndex = mpAnimBankInfo->pTableAnimID[scriptAnimID];
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", ScriptSoundIDToGameSoundInfo__15cScriptObjRideriRiT2);
#ifdef SKIP_ASM
void cScriptObjRider::ScriptSoundIDToGameSoundInfo(int scriptSoundID, int& gameSoundIndex, int& gameSoundBankID)
{
    gameSoundBankID = mpSoundBankInfo->bankNum;
    gameSoundIndex = scriptSoundID;
}
#endif

INCLUDE_ASM("scripter/scriptobjrider", IsSuitableRole__15cScriptObjRiderP6cRideriP17cScriptPlayerMain);
#ifdef SKIP_ASM
bool cScriptObjRider::IsSuitableRole(cRider* pRider, int role, cScriptPlayerMain* pPlayerMain)
{
    switch (role) {
    case 1 ... 21:
        return ScriptEngine->GetSubjectRider(role - 1, pPlayerMain) == pRider;
    case 0:
        return true;
    default:
        return false;
    }
}
#endif

