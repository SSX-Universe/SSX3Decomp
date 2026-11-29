#include "common.h"
#include "world/chunkresolve.h"
#include "world/worldinterface.h"
#include "world/worldcache.h"

INCLUDE_ASM("world/ps2chunkresolve", func_003ABF20__16cPspChunkResolveP12tModelRecord);

INCLUDE_ASM("world/ps2chunkresolve", func_003ABF50);

INCLUDE_ASM("world/ps2chunkresolve", func_003ABFC0);

INCLUDE_ASM("world/ps2chunkresolve", func_003AC048);

INCLUDE_ASM("world/ps2chunkresolve", resolveInstance__16cPspChunkResolveP15tInstanceRecord);
#ifdef SKIP_ASM
// Like cChunkResolve::resolveInstance, and also gives the instance the dummy collide record and its flags.
bool cPspChunkResolve::resolveInstance(tInstanceRecord* instance)
{
    instance->m_pModel = mp_World->getModelResource(instance->m_ModelID);
    instance->m_MaterialBlock = instance->m_pModel->m_MaterialBlock;
    instance->m_pInstanceAudio = 0;
    instance->m_pCollideRecord = m_pDummyCollideRecord;
    instance->m_iFlags = m_pDummyCollideRecord->InitFlags;
    instance->m_iFlags &= 0xFFFF0000;
    instance->m_iFlags |= instance->m_iFlags >> 16;
    instance->m_iFlags |= 2;
    func_003AC358(instance);
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", func_003AC358__16cPspChunkResolveP15tInstanceRecord);

INCLUDE_ASM("world/ps2chunkresolve", func_003AC438);

INCLUDE_ASM("world/ps2chunkresolve", func_003AC508);

