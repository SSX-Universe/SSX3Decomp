#include "common.h"
#include "scripter/scriptdbobject.h"
#include "scripter/scriptentity.h"

INCLUDE_ASM("scripter/scriptentity", __13cScriptEntity);
#ifdef SKIP_ASM
cScriptEntity::cScriptEntity()
{
    mDBID = -1;
    mpEntity = 0;
}
#endif

INCLUDE_ASM("scripter/scriptentity", IsPlaying__13cScriptEntity);
#ifdef SKIP_ASM
// The PSP build also asserts that the attached entity is playing; the assert is compiled out here.
bool cScriptEntity::IsPlaying()
{
    return mpEntity != 0;
}
#endif

INCLUDE_ASM("scripter/scriptentity", DetachEntity__13cScriptEntity);
#ifdef SKIP_ASM
void cScriptEntity::DetachEntity()
{
    if (mpEntity)
    {
        mpEntity->SetEntityComm(0);
    }
}
#endif

INCLUDE_ASM("scripter/scriptentity", OnInSeqLock__13cScriptEntityP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// An in-game sequence takes this entity: bind it and mark it used by the sequence's player.
void cScriptEntity::OnInSeqLock(cScriptPlayerEntity* pEntity, int type)
{
    mpEntity = pEntity;
    cScriptDatabaseObject::GetDatabaseObject()->MarkEntityAsUsed(this, pEntity->GetOwner()->GetID());
}
#endif

INCLUDE_ASM("scripter/scriptentity", OnInSeqRelease__13cScriptEntityP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
void cScriptEntity::OnInSeqRelease(cScriptPlayerEntity* pEntity, int type)
{
    cScriptDatabaseObject::GetDatabaseObject()->MarkEntityAsFree(this);
    mpEntity = 0;
}
#endif

INCLUDE_ASM("scripter/scriptentity", PauseEntityScript__13cScriptEntity);
#ifdef SKIP_ASM
void cScriptEntity::PauseEntityScript()
{
    if (mpEntity != 0) {
        mpEntity->mpOwner->Pause();
    }
}
#endif

INCLUDE_ASM("scripter/scriptentity", ResumeEntityScript__13cScriptEntity);
#ifdef SKIP_ASM
void cScriptEntity::ResumeEntityScript()
{
    if (mpEntity != 0) {
        mpEntity->mpOwner->Resume();
    }
}
#endif

INCLUDE_RODATA("scripter/scriptentity", _vt$13cScriptEntity);

INCLUDE_RODATA("scripter/scriptentity", _vt$15cBXScriptEngine$10cInSeqComm);

INCLUDE_RODATA("scripter/scriptentity", D_0048247C);

INCLUDE_RODATA("scripter/scriptentity", _vt$15cBXScriptEngine);

INCLUDE_RODATA("scripter/scriptentity", _vt$21cScriptDatabaseObject);

