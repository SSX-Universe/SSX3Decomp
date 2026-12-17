#include "common.h"
#include "eamath.h"
#include "world/chunkresolve.h"
#include "object/spline3d.h"
#include "world/worldinterface.h"
#include "world/worldcache.h"
#include "bx/memman.h"
#include "realmem.h"
#include "intersect/tree.h"
#include "intersect/nash.h"
#include "render/graphicsman.h"
#include "sound/audiointerface.h"
#include "sound/icepick/worldsound.h"
#include "sound/ssxaudio.h"
#include "camera/trigger/cameratriggerman.h"
#include "worldpainter/worldpainterman.h"
#include "world/wscriptcache.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "main/occlude.h"
#include "ai/ai.h"
#include "visualfx/avalanche.h"

extern unsigned int D_00508F58[]; // colliderecord.Collide.InstanceScriptId (unnamed split of the shared record)

INCLUDE_ASM("world/chunkresolve", __13cChunkResolve);
#ifdef SKIP_ASM
// Sets up the one shared collision record that instances without their own use.
cChunkResolve::cChunkResolve()
{
    mp_World = 0;

    static tInstCollideRecord colliderecord; // PSP name
    m_pDummyCollideRecord = &colliderecord.Collide;
    MEM_fill(&colliderecord, 0, sizeof(colliderecord));
    // The shared record's script id is a data symbol of its own in retail (colliderecord + 8); the store uses it.
    D_00508F58[0] = 0xFFFFFFFF;
    *reinterpret_cast<int*>(&colliderecord.Collide.CollideModel) = -1;
    colliderecord.Collide.Method = 0;
    for (int i = 0; i < 24; i++) {
        colliderecord.Mesh[i].Mass = 1000.0f;
        colliderecord.Mesh[i].Elasticity = 0.5f;
        colliderecord.Mesh[i].Flags = 0;
        colliderecord.Mesh[i].SurfaceType = -1;
    }
    colliderecord.Collide.InitFlags |= 1;
    colliderecord.Collide.InitFlags &= ~4u;
    colliderecord.Collide.InitFlags |= 2;
    colliderecord.Collide.InitFlags <<= 16;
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
            id.m_uiRID = material->m_uiID;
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
    instance->m_Model.m_pModel = mp_World->getModelResource(instance->m_Model.m_ModelRID);
    instance->m_MaterialBlock = instance->m_Model.m_pModel->m_MaterialBlock;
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
bool cChunkResolve::resolveCollideModel(tResourceID RID, tCollideModelRecord* pCollideModel)
{
    if (pCollideModel->Unknown4Offset == -1) {
        pCollideModel->Unknown4Offset = 0;
    } else {
        pCollideModel->Unknown4Offset = reinterpret_cast<int>(pCollideModel) + pCollideModel->Unknown4Offset;
    }
    if (pCollideModel->Unknown8Offset == -1) {
        pCollideModel->Unknown8Offset = 0;
    } else {
        pCollideModel->Unknown8Offset = reinterpret_cast<int>(pCollideModel) + pCollideModel->Unknown8Offset;
    }
    if (pCollideModel->UnknownCOffset == -1) {
        pCollideModel->UnknownCOffset = 0;
    } else {
        pCollideModel->UnknownCOffset = reinterpret_cast<int>(pCollideModel) + pCollideModel->UnknownCOffset;
    }
    if (pCollideModel->m_usMethod == 3) {
        tSphTreeList* list = pCollideModel->m_pSphTreeList;
        list->init();
        list->NumMesh = pCollideModel->m_usNumMesh;
        list->MeshTree = pCollideModel->m_pSphTree;
        for (int i = 0; i < list->NumMesh; i++) {
            list->MeshTree[i].init();
        }
        unsigned char* data = pCollideModel->m_pColData;
        for (int j = 0; j < list->NumMesh; j++) {
            data += list->MeshTree[j].Load(data, RID.m_uiRID);
        }
    } else if (pCollideModel->m_usMethod == 1) {
        tPolyModelList* list = pCollideModel->m_pPolyModelList;
        list->init();
        list->NumMesh = pCollideModel->m_usNumMesh;
        list->MeshPolyModel = pCollideModel->m_pPolyMesh;
        tPolyModelMesh* mesh = reinterpret_cast<tPolyModelMesh*>(pCollideModel->m_pColData);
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
    mp_Nash = nash;
    mp_World = world;
    m_iNumImages = world->m_pWorldCache->mp_DataHeader->m_iTable[9];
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
#ifdef SKIP_ASM
// Resolves one streamed resource by its type, adds the placed ones to the octree and hands the rest to their
// owners.
char* cPS2ChunkResolve::resolve(eBxStreamDataType type, tResourceID RID, char* data)
{
    switch (type) {
    case kBxStreamData_Patch: {
        tPatchRecord* patch = reinterpret_cast<tPatchRecord*>(data);
        patch->m_sTextures[1] += m_iNumImages;
        tBoundBox box(patch->m_fvMin, patch->m_fvMax);
        mp_Nash->addnode(nash::kNodeType1, reinterpret_cast<nash::Node*>(patch), box);
        break;
    }
    case kBxStreamData_Image:
        GrMan->AddTexture(reinterpret_cast<const SHAPE*>(data), "strm_tex", GM_TEXTYPE_DYNAMIC, false,
                               RID.m_bfRID.m_uiUID);
        break;
    case kBxStreamData_LightPage:
        GrMan->AddTexture(reinterpret_cast<const SHAPE*>(data), "strm_lpg", GM_TEXTYPE_DYNAMIC, false,
                               RID.m_bfRID.m_uiUID + m_iNumImages);
        break;
    case kBxStreamData_Instance: {
        tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(data);
        resolveInstance(instance);
        tBoundBox box(instance->m_fvMin, instance->m_fvMax);
        mp_Nash->addnode(nash::instance, reinterpret_cast<nash::Node*>(instance), box);
        break;
    }
    case kBxStreamData_Model:
        resolveModel(reinterpret_cast<tModelRecord*>(data));
        break;
    case kBxStreamData_Material:
        resolveMaterial(reinterpret_cast<tMaterialRecord*>(data));
        break;
    case kBxStreamData_RealTimeLight: {
        tLightRecord* light = reinterpret_cast<tLightRecord*>(data);
        if (resolveLight(light)) {
            light->m_iIntersect[2] = 6;
            tBoundBox box(light->m_fvMin, light->m_fvMax);
            mp_Nash->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(light), box);
        }
        break;
    }
    case kBxStreamData_HaloLight: {
        tHaloRecord* halo = reinterpret_cast<tHaloRecord*>(data);
        resolveHalo(halo);
        halo->m_iIntersect[2] = 8;
        tBoundBox box(halo->m_fvMin, halo->m_fvMax);
        mp_Nash->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(halo), box);
        break;
    }
    case kBxStreamData_Spline: {
        tSplineRecord* spline = reinterpret_cast<tSplineRecord*>(data);
        resolveSpline(spline);
        cSplineSegment* segment = spline->mpStartSegment;
        for (int i = 0; i < spline->mNumSegments; i++) {
            reinterpret_cast<tSplineSegmentRecord*>(segment)->m_iIntersect[2] = 1;
            tBoundBox box(segment->mBoxMin, segment->mBoxMax);
            mp_Nash->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
            segment = segment->mpNext;
        }
        break;
    }
    case kBxStreamData_ParticleInstance: {
        tParticleInstanceRecord* particle = reinterpret_cast<tParticleInstanceRecord*>(data);
        resolveParticleInstance(particle);
        particle->m_iIntersect[2] = 7;
        tBoundBox box(particle->m_fvMin, particle->m_fvMax);
        mp_Nash->addnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(particle), box);
        break;
    }
    case kBxStreamData_ParticleModel:
        resolveParticleModel(reinterpret_cast<tParticleModelRecord*>(data));
        break;
    case kBxStreamData_CollideModel:
        resolveCollideModel(RID, reinterpret_cast<tCollideModelRecord*>(data));
        break;
    case kBxStreamData_IcePick:
        cAudioInterface::getGame()->getWorldSound()->InitWorldAudioFile(data, RID);
        break;
    case kBxStreamData_CameraFile:
        gCamTriggerMan_resolve(RID, data);
        break;
    case kBxStreamData_WorldPainter:
        if (cWorld::m_pTheWorld) {
            cWorld::m_pTheWorld->m_pWorldPainterMan->load(RID.m_bfRID.m_uiSectionID,
                                                          reinterpret_cast<tWPHeader*>(data));
        }
        break;
    case kBxStreamData_ColdSpell:
        if (cWorld::m_pTheWorld) {
            cWorld::m_pTheWorld->getWScriptCache()->load(RID.m_bfRID.m_uiSectionID,
                                                         reinterpret_cast<tScriptFileHeader*>(data));
            getGame()->loadWScriptManSection(RID.m_bfRID.m_uiSectionID);
        }
        break;
    case kBxStreamData_NISTable:
        ScriptEngine->AttachAnchorDataTable(RID.m_bfRID.m_uiSectionID, data);
        break;
    case kBxStreamData_AudioBank:
        cAudioInterface::bxAudio()->AttachAudioBank(RID, data);
        break;
    case kBxStreamData_Mission:
        static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission))
            ->addStreamData(RID.m_bfRID.m_uiSectionID, reinterpret_cast<tBEMissionInfoDB*>(data + 4),
                            *reinterpret_cast<int*>(data));
        break;
    case kBxStreamData_Radar:
        loadRadarCourse(data);
        break;
    case kBxStreamData_VisCurtain:
        getOcclusionMan()->addVisCurtain(reinterpret_cast<tVisCurtainRecord*>(data));
        break;
    case kBxStreamData_AIPath:
        if (!SSXApp->getGame()->getAI()->swaploadInjectedPathFile(RID.m_bfRID.m_uiSectionID, RID.m_bfRID.m_uiUID,
                                                                  data)) {
            delete[] data;
        }
        break;
    case kBxStreamData_Avalanche:
        cAvalanche::resolve(data);
        break;
    }
    return data;
}
#endif

INCLUDE_ASM("world/chunkresolve", unresolve__16cPS2ChunkResolve17eBxStreamDataTypeG11tResourceIDPc);
#ifdef SKIP_ASM
// Takes one streamed resource back out: removes the placed ones from the octree and tells the owners of the
// rest to drop them.
char* cPS2ChunkResolve::unresolve(eBxStreamDataType type, tResourceID RID, char* data)
{
    switch (type) {
    case kBxStreamData_Patch: {
        tPatchRecord* patch = reinterpret_cast<tPatchRecord*>(data);
        tBoundBox box(patch->m_fvMin, patch->m_fvMax);
        mp_Nash->remnode(nash::kNodeType1, reinterpret_cast<nash::Node*>(patch), box);
        break;
    }
    case kBxStreamData_Image:
        GrMan->RemoveTexture(RID.m_bfRID.m_uiUID);
        break;
    case kBxStreamData_LightPage:
        GrMan->RemoveTexture(RID.m_bfRID.m_uiUID + m_iNumImages);
        break;
    case kBxStreamData_Instance: {
        tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(data);
        tBoundBox box(instance->m_fvMin, instance->m_fvMax);
        mp_Nash->remnode(nash::instance, reinterpret_cast<nash::Node*>(instance), box);
        break;
    }
    case kBxStreamData_Spline: {
        tSplineRecord* spline = reinterpret_cast<tSplineRecord*>(data);
        cSplineSegment* segment = spline->mpStartSegment;
        for (int i = 0; i < spline->mNumSegments; i++) {
            int kind = 1; // the octree object kind of a spline segment
            reinterpret_cast<tSplineSegmentRecord*>(segment)->m_iIntersect[2] = kind;
            tBoundBox box(segment->mBoxMin, segment->mBoxMax);
            mp_Nash->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(segment), box);
            segment = segment->mpNext;
        }
        break;
    }
    case kBxStreamData_RealTimeLight: {
        tLightRecord* light = reinterpret_cast<tLightRecord*>(data);
        if (unresolveLight(light)) {
            light->m_iIntersect[2] = 6;
            tBoundBox box(light->m_fvMin, light->m_fvMax);
            mp_Nash->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(light), box);
        }
        break;
    }
    case kBxStreamData_HaloLight: {
        tHaloRecord* halo = reinterpret_cast<tHaloRecord*>(data);
        halo->m_iIntersect[2] = 8;
        tBoundBox box(halo->m_fvMin, halo->m_fvMax);
        mp_Nash->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(halo), box);
        break;
    }
    case kBxStreamData_ParticleInstance: {
        tParticleInstanceRecord* particle = reinterpret_cast<tParticleInstanceRecord*>(data);
        particle->m_iIntersect[2] = 7;
        tBoundBox box(particle->m_fvMin, particle->m_fvMax);
        mp_Nash->remnode(nash::kNodeType2, reinterpret_cast<nash::Node*>(particle), box);
        break;
    }
    case kBxStreamData_IcePick:
        cAudioInterface::getGame()->getWorldSound()->PurgeWorldAudioFile(data, RID);
        break;
    case kBxStreamData_CameraFile:
        gCamTriggerMan_unresolve(RID);
        break;
    case kBxStreamData_WorldPainter:
        if (cWorld::m_pTheWorld) {
            cWorld::m_pTheWorld->m_pWorldPainterMan->getWPSection(RID.m_bfRID.m_uiSectionID)->unload();
        }
        break;
    case kBxStreamData_NISTable:
        ScriptEngine->DetachAnchorDataTable(RID.m_bfRID.m_uiSectionID);
        break;
    case kBxStreamData_AudioBank:
        cAudioInterface::bxAudio()->UnAttachAudioBank(RID, data);
        break;
    case kBxStreamData_Mission:
        static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission))
            ->remStreamData(RID.m_bfRID.m_uiSectionID);
        break;
    case kBxStreamData_Radar:
        unloadRadarCourse(data);
        break;
    case kBxStreamData_VisCurtain:
        getOcclusionMan()->removeVisCurtain(reinterpret_cast<tVisCurtainRecord*>(data));
        break;
    case kBxStreamData_AIPath:
        SSXApp->getGame()->getAI()->removeInjectedFile(RID.m_bfRID.m_uiSectionID);
        data = 0;
        break;
    case kBxStreamData_Avalanche:
        cAvalanche::reset();
        break;
    case kBxStreamData_Material:
    case kBxStreamData_Model:
    case kBxStreamData_ParticleModel:
    case kBxStreamData_CollideModel:
    case kBxStreamData_ColdSpell:
        break;
    }
    return data;
}
#endif

INCLUDE_RODATA("world/chunkresolve", D_00495070);

INCLUDE_RODATA("world/chunkresolve", D_00495080);

INCLUDE_RODATA("world/chunkresolve", _vt$16cPS2ChunkResolve);

INCLUDE_RODATA("world/chunkresolve", _vt$13cChunkResolve);

INCLUDE_RODATA("world/chunkresolve", D_00495210);
#ifdef SKIP_ASM
extern const char D_00495210[] = "";
#endif

