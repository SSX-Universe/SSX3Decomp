#include "common.h"
#include "world/chunkresolve.h"

INCLUDE_ASM("world/chunkresolve", __13cChunkResolve);

INCLUDE_ASM("world/chunkresolve", func_003AA3F0);

INCLUDE_ASM("world/chunkresolve", resolveModelHeirarchy__13cChunkResolveP12tModelRecord);

INCLUDE_ASM("world/chunkresolve", resolveMesh__13cChunkResolveP11tMeshRecordP12tModelRecord);

INCLUDE_ASM("world/chunkresolve", resolveParticleModel__13cChunkResolveP20tParticleModelRecord);

INCLUDE_ASM("world/chunkresolve", resolveParticleModelHeirarchy__13cChunkResolveP20tParticleModelRecord);

INCLUDE_ASM("world/chunkresolve", resolveParticleMesh__13cChunkResolveP19tParticleMeshRecord);
#ifdef SKIP_ASM
// The volume list is stored as an offset from the start of the mesh record.
bool cChunkResolve::resolveParticleMesh(tParticleMeshRecord* mesh)
{
    mesh->m_ParticleVolumes.m_iVolume += (int)mesh;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", func_003AA700);

INCLUDE_ASM("world/chunkresolve", resolveMaterial__13cChunkResolveP15tMaterialRecord);

INCLUDE_ASM("world/chunkresolve", resolveMaterialBlocks__13cChunkResolveiP20tMaterialBlockRecord);

INCLUDE_ASM("world/chunkresolve", resolveAnimation__13cChunkResolveP11tAnimRecordPv);

INCLUDE_ASM("world/chunkresolve", resolveChannel__13cChunkResolveP14tChannelRecordPv);
#ifdef SKIP_ASM
// The segment list is stored as an offset from the start of the chunk.
bool cChunkResolve::resolveChannel(tChannelRecord* channel, void* base)
{
    channel->m_Segments.m_iSegment += (int)base;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", func_003AA8F0);

INCLUDE_ASM("world/chunkresolve", resolveSpline__13cChunkResolveP13tSplineRecord);

INCLUDE_ASM("world/chunkresolve", resolveCollideModel__13cChunkResolveG11tResourceIDP19tCollideModelRecord);

INCLUDE_ASM("world/chunkresolve", resolveHalo__13cChunkResolveP11tHaloRecord);

INCLUDE_ASM("world/chunkresolve", resolveLight__13cChunkResolveP12tLightRecord);

INCLUDE_ASM("world/chunkresolve", unresolveLight__13cChunkResolveP12tLightRecord);

INCLUDE_ASM("world/chunkresolve", func_003AACE0);

INCLUDE_ASM("world/chunkresolve", construct__13cChunkResolve);

INCLUDE_ASM("world/chunkresolve", _$_16cPspChunkResolve);

INCLUDE_ASM("world/chunkresolve", func_003AAE40);

INCLUDE_ASM("world/chunkresolve", func_003AAE60__Fv);
#ifdef SKIP_ASM
void func_003AAE60() {}
#endif

INCLUDE_RODATA("world/chunkresolve", D_00494F70);

INCLUDE_RODATA("world/chunkresolve", D_00494F88);

INCLUDE_RODATA("world/chunkresolve", D_00494F98);

INCLUDE_ASM("world/chunkresolve", resolve__16cPspChunkResolve17eBxStreamDataTypeG11tResourceIDPc);

INCLUDE_ASM("world/chunkresolve", unresolve__16cPspChunkResolve17eBxStreamDataTypeG11tResourceIDPc);

INCLUDE_RODATA("world/chunkresolve", D_00495070);

INCLUDE_RODATA("world/chunkresolve", D_00495080);

INCLUDE_RODATA("world/chunkresolve", D_00495090);

