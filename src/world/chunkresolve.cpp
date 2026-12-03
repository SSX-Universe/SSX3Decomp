#include "common.h"
#include "eamath.h"
#include "world/chunkresolve.h"
#include "object/spline3d.h"
#include "world/worldinterface.h"
#include "world/worldcache.h"
#include "bx/memman.h"
#include "realmem.h"
#include "intersect/tree.h"

INCLUDE_ASM("world/chunkresolve", __13cChunkResolve);
#ifdef SKIP_ASM
// 87.14%, see docs/problematic_functions.md: the two all-ones stores are emitted differently.
// Sets up the one shared collision record that instances without their own use.
cChunkResolve::cChunkResolve()
{
    mp_World = 0;

    static tInstCollideRecord dummy;
    m_pDummyCollideRecord = &dummy.Collide;
    MEM_fill(&dummy, 0, sizeof(dummy));
    dummy.Collide.InstanceScriptId = tResourceID::Invalid();
    dummy.Collide.CollideModel = reinterpret_cast<tCollideModelRecord*>(-1);
    dummy.Collide.Method = 0;
    for (int i = 0; i < 24; i++) {
        dummy.Mesh[i].Mass = 1000.0f;
        dummy.Mesh[i].Elasticity = 0.5f;
        dummy.Mesh[i].Flags = 0;
        dummy.Mesh[i].SurfaceType = -1;
    }
    dummy.Collide.InitFlags |= 1;
    dummy.Collide.InitFlags &= ~4u;
    dummy.Collide.InitFlags |= 2;
    dummy.Collide.InitFlags <<= 16;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveModel__13cChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
bool cChunkResolve::resolveModel(tModelRecord* model)
{
    model->m_MeshHeirarchy += (int)model;
    model->m_MaterialBlock += (int)model;
    resolveModelHeirarchy(model);
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveModelHeirarchy__13cChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
// Resolves each node's mesh, animation and matrix; the meshes are offsets from the start of the model.
bool cChunkResolve::resolveModelHeirarchy(tModelRecord* model)
{
    int numMeshes = model->m_iNumMeshes;
    tMeshHeirarchyRecord* node = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (int i = 0; i < numMeshes; i++, node++) {
        if (node->m_Mesh.m_iMesh != 0) {
            node->m_Mesh.m_iMesh += reinterpret_cast<int>(model);
            resolveMesh(node->m_Mesh.m_pMesh, model);
        }
        if (node->m_MeshMatrix.m_uiMatrix == 0xFFFFFFFF) {
            node->m_MeshMatrix.m_pMatrix = &t4Matrix::Identity;
        } else {
            node->m_MeshMatrix.m_uiMatrix += reinterpret_cast<int>(model);
        }
        if (node->m_MeshAnim.m_iAnim != 0) {
            node->m_MeshAnim.m_iAnim += reinterpret_cast<int>(model);
            resolveAnimation(node->m_MeshAnim.m_pAnim, model);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveMesh__13cChunkResolveP11tMeshRecordP12tModelRecord);
#ifdef SKIP_ASM
// The context list and each of its contexts are stored as offsets from the start of the model.
bool cChunkResolve::resolveMesh(tMeshRecord* mesh, tModelRecord* model)
{
    mesh->m_iContexts += reinterpret_cast<int>(model);
    tMeshContextID* context = mesh->m_pContexts;
    for (int i = 0; i < mesh->m_iNumContexts; i++) {
        context->m_iContext += reinterpret_cast<int>(model);
        resolveMeshContext(context->m_pContext, model);
        context++;
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveParticleModel__13cChunkResolveP20tParticleModelRecord);
#ifdef SKIP_ASM
bool cChunkResolve::resolveParticleModel(tParticleModelRecord* model)
{
    model->m_ParticleMeshHeirarchy.m_iMeshHeirarchy += (int)model;
    resolveParticleModelHeirarchy(model);
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveParticleModelHeirarchy__13cChunkResolveP20tParticleModelRecord);
#ifdef SKIP_ASM
// Resolves each node of the hierarchy; a node without its own matrix gets the identity.
bool cChunkResolve::resolveParticleModelHeirarchy(tParticleModelRecord* model)
{
    int numMeshes = model->m_iNumParticleMeshes;
    tParticleMeshHeirarchyRecord* node = model->m_ParticleMeshHeirarchy.m_pMeshHeirarchy;
    for (int i = 0; i < numMeshes; i++, node++) {
        if (node->m_ParticleMesh.m_iParticleMesh != 0) {
            node->m_ParticleMesh.m_iParticleMesh += reinterpret_cast<int>(model);
            resolveParticleMesh(node->m_ParticleMesh.m_pParticleMesh);
        }
        if (node->m_ParticleMeshMatrix.m_uiMatrix == 0xFFFFFFFF) {
            node->m_ParticleMeshMatrix.m_pMatrix = &t4Matrix::Identity;
        } else {
            node->m_ParticleMeshMatrix.m_uiMatrix += reinterpret_cast<int>(model);
        }
        if (node->m_ParticleMeshAnim.m_iAnim != 0) {
            node->m_ParticleMeshAnim.m_iAnim += reinterpret_cast<int>(model);
            resolveAnimation(node->m_ParticleMeshAnim.m_pAnim, 0);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveParticleMesh__13cChunkResolveP19tParticleMeshRecord);
#ifdef SKIP_ASM
// The volume list is stored as an offset from the start of the mesh record.
bool cChunkResolve::resolveParticleMesh(tParticleMeshRecord* mesh)
{
    mesh->m_ParticleVolumes.m_iVolume += (int)mesh;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveParticleInstance__13cChunkResolveP23tParticleInstanceRecord);
#ifdef SKIP_ASM
// Swaps the instance's model ID for the loaded particle model.
bool cChunkResolve::resolveParticleInstance(tParticleInstanceRecord* instance)
{
    instance->m_pModel = mp_World->getParticleModelResource(instance->m_ModelRID);
    instance->m_pInstanceAudio = 0;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveMaterial__13cChunkResolveP15tMaterialRecord);
#ifdef SKIP_ASM
bool cChunkResolve::resolveMaterial(tMaterialRecord* material)
{
    if (material->m_TextureFlip.m_iTextureFlip == -1)
    {
        material->m_TextureFlip.m_pTextureFlip = 0;
    }
    else
    {
        material->m_TextureFlip.m_pTextureFlip = (tTextureFlipRecord*)(material + 1);
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveMaterialBlocks__13cChunkResolveiP20tMaterialBlockRecord);
#ifdef SKIP_ASM
bool cChunkResolve::resolveMaterialBlocks(int count, tMaterialBlockRecord* blocks)
{
    for (int i = 0; i < count; i++) {
        tMaterialID* material = blocks->m_Materials;
        for (int j = 0; j < blocks->m_iNumMaterials; j++, material++) {
            tResourceID id;
            id.m_ID = material->m_uiID;
            material->m_pMaterial = mp_World->getMaterialResource(id);
        }
        blocks = reinterpret_cast<tMaterialBlockRecord*>(&blocks->m_Materials[blocks->m_iNumMaterials]);
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveAnimation__13cChunkResolveP11tAnimRecordPv);
#ifdef SKIP_ASM
// The channel list and each of its channels are stored as offsets from the start of the chunk.
bool cChunkResolve::resolveAnimation(tAnimRecord* anim, void* base)
{
    anim->m_iChannels += reinterpret_cast<int>(base);
    tChannelID* channel = anim->m_pChannels;
    for (int i = 0; i < anim->m_NumChannels; i++) {
        channel->m_iChannel += reinterpret_cast<int>(base);
        resolveChannel(channel->m_pChannel, base);
        channel++;
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveChannel__13cChunkResolveP14tChannelRecordPv);
#ifdef SKIP_ASM
// The segment list is stored as an offset from the start of the chunk.
bool cChunkResolve::resolveChannel(tChannelRecord* channel, void* base)
{
    channel->m_Segments.m_iSegment += (int)base;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveInstance__13cChunkResolveP15tInstanceRecord);
#ifdef SKIP_ASM
// Swaps the instance's model ID for the loaded model and takes its material block.
bool cChunkResolve::resolveInstance(tInstanceRecord* instance)
{
    instance->m_pModel = mp_World->getModelResource(instance->m_ModelID);
    instance->m_MaterialBlock = instance->m_pModel->m_MaterialBlock;
    instance->m_pInstanceAudio = 0;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveSpline__13cChunkResolveP13tSplineRecord);
#ifdef SKIP_ASM
// The segments follow the record. A link that isn't -1 becomes the neighbouring segment (wrapping at both ends).
bool cChunkResolve::resolveSpline(tSplineRecord* spline)
{
    cSplineSegment* segments = reinterpret_cast<cSplineSegment*>(spline + 1);
    spline->mpStartSegment = segments;
    int previous = spline->mNumSegments - 1;
    int next = 1;
    for (int i = 0; i < spline->mNumSegments; i++) {
        if (reinterpret_cast<int>(segments[i].mpPrevious) != -1) {
            segments[i].mpPrevious = &segments[previous];
        } else {
            segments[i].mpPrevious = 0;
        }
        if (reinterpret_cast<int>(segments[i].mpNext) != -1) {
            segments[i].mpNext = &segments[next];
        } else {
            segments[i].mpNext = 0;
        }
        previous++;
        if (previous >= spline->mNumSegments) {
            previous = 0;
        }
        next++;
        if (next >= spline->mNumSegments) {
            next = 0;
        }
        segments[i].mpSpline = spline;
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveCollideModel__13cChunkResolveG11tResourceIDP19tCollideModelRecord);
#ifdef SKIP_ASM
// Turns the record's offsets into pointers (-1 for none), then builds the mesh list of its collision method:
// sphere trees are read from the data, polygon meshes are resolved in place.
bool cChunkResolve::resolveCollideModel(tResourceID id, tCollideModelRecord* model)
{
    if (model->Unknown4Offset == -1) {
        model->Unknown4Offset = 0;
    } else {
        model->Unknown4Offset = reinterpret_cast<int>(model) + model->Unknown4Offset;
    }
    if (model->Unknown8Offset == -1) {
        model->Unknown8Offset = 0;
    } else {
        model->Unknown8Offset = reinterpret_cast<int>(model) + model->Unknown8Offset;
    }
    if (model->UnknownCOffset == -1) {
        model->UnknownCOffset = 0;
    } else {
        model->UnknownCOffset = reinterpret_cast<int>(model) + model->UnknownCOffset;
    }
    if (model->m_usMethod == 3) {
        tSphTreeList* list = model->m_pSphTreeList;
        list->init();
        list->NumMesh = model->m_usNumMesh;
        list->MeshTree = static_cast<bxSphereTree*>(model->UnknownC);
        for (int i = 0; i < list->NumMesh; i++) {
            list->MeshTree[i].init();
        }
        unsigned char* data = model->Unknown4;
        for (int j = 0; j < list->NumMesh; j++) {
            data += list->MeshTree[j].Load(data, id.m_ID);
        }
    } else if (model->m_usMethod == 1) {
        tPolyModelList* list = model->m_pPolyModelList;
        list->init();
        list->NumMesh = model->m_usNumMesh;
        list->MeshPolyModel = static_cast<tPolyModelMesh**>(model->UnknownC);
        tPolyModelMesh* mesh = reinterpret_cast<tPolyModelMesh*>(model->Unknown4);
        for (int i = 0; i < list->NumMesh; i++) {
            list->MeshPolyModel[i] = mesh;
            char* base = reinterpret_cast<char*>(mesh);
            mesh->Face = reinterpret_cast<unsigned char*>(base + reinterpret_cast<int>(mesh->Face));
            mesh->Boxes = reinterpret_cast<tPolyBoundBox*>(base + reinterpret_cast<int>(mesh->Boxes));
            mesh->Vertex = reinterpret_cast<t4Vector*>(base + reinterpret_cast<int>(mesh->Vertex));
            mesh->Normal = reinterpret_cast<t4Vector*>(base + reinterpret_cast<int>(mesh->Normal));
            mesh = reinterpret_cast<tPolyModelMesh*>(mesh->Normal + mesh->NumFaces);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveHalo__13cChunkResolveP11tHaloRecord);
#ifdef SKIP_ASM
// Gives the halo its bounding box from its radius.
bool cChunkResolve::resolveHalo(tHaloRecord* halo)
{
    float radius = cWorldInterface::getHaloRadius(halo->m_iFlags & 0x70);
    halo->m_fvMin.x = halo->m_fvWorldPos.x - radius;
    halo->m_fvMin.y = halo->m_fvWorldPos.y - radius;
    halo->m_fvMin.z = halo->m_fvWorldPos.z - radius;
    halo->m_fvMax.x = halo->m_fvWorldPos.x + radius;
    halo->m_fvMax.y = halo->m_fvWorldPos.y + radius;
    halo->m_fvMax.z = halo->m_fvWorldPos.z + radius;
    halo->m_fOcclude[0] = 0.0f;
    halo->m_fOcclude[1] = 0.0f;
    return true;
}
#endif

INCLUDE_ASM("world/chunkresolve", resolveLight__13cChunkResolveP12tLightRecord);
#ifdef SKIP_ASM
// Only spot and point lights are used; their range is capped.
bool cChunkResolve::resolveLight(tLightRecord* light)
{
    const float maxDistance = 5000.0f;
    if (light->m_iFlags & 0x100)
    {
        return false;
    }
    switch (light->m_eLightType)
    {
    case eNEWLight_Spot:
    case eNEWLight_Point:
        if (light->m_fMaxDistance > maxDistance)
        {
            light->m_fMaxDistance = maxDistance;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("world/chunkresolve", unresolveLight__13cChunkResolveP12tLightRecord);
#ifdef SKIP_ASM
bool cChunkResolve::unresolveLight(tLightRecord* light)
{
    if (light->m_iFlags & 0x100)
    {
        return false;
    }
    switch (light->m_eLightType)
    {
    case eNEWLight_Spot:
    case eNEWLight_Point:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("world/chunkresolve", calcMaxLightDistance__13cChunkResolvefP12tLightRecord);
#ifdef SKIP_ASM
float cChunkResolve::calcMaxLightDistance(float threshold, tLightRecord* light)
{
    float x = (light->m_fIntensity * light->m_fRGBIntensity) / threshold;
    switch (light->m_cDecayRate) {
    case 1:
        return x * 100.0f;
    case 2:
        return EA::Math::fSqrt(x) * 100.0f;
    case 3: {
        float third = 1.0f / 3.0f;
        float logX = EA::Math::fLog(x);
        return EA::Math::fExp(logX * third) * 100.0f;
    }
    }
    return 10000000.0f;
}
#endif

INCLUDE_ASM("world/chunkresolve", construct__13cChunkResolve);
#ifdef SKIP_ASM
cChunkResolve* cChunkResolve::construct()
{
    return new ("cPS2ChunkResolve", 0, 0) cPS2ChunkResolve;
}
#endif

INCLUDE_ASM("world/chunkresolve", _$_16cPS2ChunkResolve);
#ifdef SKIP_ASM
cPS2ChunkResolve::~cPS2ChunkResolve()
{
    purge();
}
#endif

INCLUDE_ASM("world/chunkresolve", init__16cPS2ChunkResolvePQ24nash4Nash);
#ifdef SKIP_ASM
// Vtable slot 2 (cChunkResolve::init). Takes the world and keeps the nash and the world's count of stream data
// type 9 resources.
void cPS2ChunkResolve::init(nash::Nash* nash)
{
    cWorld* world = cWorld::m_pTheWorld;
    UnknownC = nash;
    mp_World = world;
    Unknown10 = world->m_pWorldCache->mp_DataHeader->m_iTable[9];
}
#endif

INCLUDE_ASM("world/chunkresolve", purge__16cPS2ChunkResolve);
#ifdef SKIP_ASM
void cPS2ChunkResolve::purge() {}
#endif

INCLUDE_RODATA("world/chunkresolve", D_00494F70);

INCLUDE_RODATA("world/chunkresolve", D_00494F88);

INCLUDE_RODATA("world/chunkresolve", D_00494F98);

INCLUDE_ASM("world/chunkresolve", resolve__16cPS2ChunkResolve17eBxStreamDataTypeG11tResourceIDPc);

INCLUDE_ASM("world/chunkresolve", unresolve__16cPS2ChunkResolve17eBxStreamDataTypeG11tResourceIDPc);

INCLUDE_RODATA("world/chunkresolve", D_00495070);

INCLUDE_RODATA("world/chunkresolve", D_00495080);

INCLUDE_RODATA("world/chunkresolve", _vt$16cPS2ChunkResolve);

