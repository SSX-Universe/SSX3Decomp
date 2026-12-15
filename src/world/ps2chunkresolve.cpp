#include "common.h"
#include "world/chunkresolve.h"
#include "world/worldinterface.h"
#include "world/worldcache.h"

INCLUDE_ASM("world/ps2chunkresolve", resolveModel__16cPS2ChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
bool cPS2ChunkResolve::resolveModel(tModelRecord* model)
{
    model->m_MeshHeirarchy += reinterpret_cast<int>(model);
    model->m_MaterialBlock += reinterpret_cast<int>(model);
    tMaterialBlockRecord* block = reinterpret_cast<tMaterialBlockRecord*>(model->m_MaterialBlock);
    tMaterialID* material = block->m_Materials;
    for (int i = 0; i < block->m_iNumMaterials; i++, material++) {
        tResourceID id;
        id.m_ID = material->m_uiID;
        material->m_pMaterial = mp_World->getMaterialResource(id);
    }
    resolveModelHeirarchy(model);
    relocateModel(model);
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", relocateModel__16cPS2ChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
bool cPS2ChunkResolve::relocateModel(tModelRecord* model)
{
    model->m_iPacketData += reinterpret_cast<int>(model);
    resolveModelChains(model);
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveModelChains__16cPS2ChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
bool cPS2ChunkResolve::resolveModelChains(tModelRecord* model)
{
    int numMeshes = model->m_iNumMeshes;
    tMeshHeirarchyRecord* node = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (int i = 0; i < numMeshes; i++, node++) {
        if (node->m_Mesh.m_iMesh != 0) {
            resolveMeshChains(node->m_Mesh.m_pMesh, model);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveMeshChains__16cPS2ChunkResolveP11tMeshRecordP12tModelRecord);
#ifdef SKIP_ASM
bool cPS2ChunkResolve::resolveMeshChains(tMeshRecord* mesh, tModelRecord* model)
{
    tMeshContextID* context = mesh->m_pContexts;
    for (int i = 0; i < mesh->m_iNumContexts; i++) {
        resolveContextChain(context->m_pContext, model, i);
        context++;
    }
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveContextChain__16cPS2ChunkResolveP18tMeshContextRecordP12tModelRecordi);
#ifdef SKIP_ASM
// VU1 microprogram entry points (VU memory addresses) and the shared packets func_003AD290 builds.
extern char D_2270[];
extern char D_22C8[];
extern char gChunkResolveTagA[];
extern char gChunkResolveTagB[];
extern char gChunkResolveTagC[];

// A ref tag for one quadword of a shared packet.
#define DMA_REF_PACKET(packet) ((static_cast<unsigned long>(reinterpret_cast<unsigned int>(packet)) << 32) | 0x30000001)

// Resolves a mesh context's chain like resolveChain. A context with the flags, or a tag with bit 31 set,
// also gets ref tags to the shared packets written in before the end of the chain.
bool cPS2ChunkResolve::resolveContextChain(tMeshContextRecord* context, tModelRecord* model, int index)
{
    bool done = false;
    bool first = true;
    bool extra = false;
    if (context->m_iFlags & 0x60000) {
        extra = true;
    }
    tDmaTagVif* chain = reinterpret_cast<tDmaTagVif*>(context->m_iPacketData + model->m_iPacketData);
    long tag;
    do {
        tag = chain->Dword[0];
        switch (static_cast<int>((tag << 4) >> 32) & 7) {
        case 3: {
            if (chain->Word[1] & 0x80000000) {
                extra = true;
                chain->Word[1] &= 0x7FFFFFFF;
            }
            chain->Word[1] = model->m_iPacketData + chain->Word[1];
            chain++;
            tag = chain->Dword[0];
            int* address = &chain->Word[1];
            *address = model->m_iPacketData + *address;
            chain++;
            int count = static_cast<int>(tag) & 0xFFFF;
            tDmaTagVif* last = *reinterpret_cast<tDmaTagVif**>(address);
            count--;
            last += count;
            if (first) {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_2270) >> 3) | 0x14000000;
            } else {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
            }
            if (extra) {
                if ((static_cast<int>((chain[1].Dword[0] << 4) >> 32) & 7) == 6) {
                    chain[0].Dword[1] = 0;
                    chain[0].Dword[0] = DMA_REF_PACKET(gChunkResolveTagA);
                    if (first) {
                        chain[1].Dword[0] = DMA_REF_PACKET(gChunkResolveTagB);
                        chain[1].Dword[1] = 0;
                    } else {
                        chain[1].Dword[0] = DMA_REF_PACKET(gChunkResolveTagC);
                        chain[1].Dword[1] = 0;
                    }
                    chain[2].Dword[0] = 0x60000000;
                    chain[2].Dword[1] = 0;
                } else {
                    if (chain->Word[1] & 0x80000000) {
                        extra = true;
                        chain->Word[1] &= 0x7FFFFFFF;
                    }
                    chain->Word[1] = model->m_iPacketData + chain->Word[1];
                    chain++;
                    tag = chain->Dword[0];
                    address = &chain->Word[1];
                    *address = model->m_iPacketData + *address;
                    chain++;
                    count = static_cast<int>(tag) & 0xFFFF;
                    last = *reinterpret_cast<tDmaTagVif**>(address);
                    count--;
                    last += count;
                    last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
                    if (first) {
                        chain[0].Dword[0] = DMA_REF_PACKET(gChunkResolveTagB);
                    } else {
                        chain[0].Dword[0] = DMA_REF_PACKET(gChunkResolveTagC);
                    }
                    chain[0].Dword[1] = 0;
                    chain[1].Dword[0] = DMA_REF_PACKET(gChunkResolveTagC);
                    chain[1].Dword[1] = 0;
                }
                chain += 2;
            }
            first = false;
            break;
        }
        case 6:
            chain++;
            done = true;
            break;
        }
    } while (!done);
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveInstance__16cPS2ChunkResolveP15tInstanceRecord);
#ifdef SKIP_ASM
// Like cChunkResolve::resolveInstance, and also gives the instance the dummy collide record and its flags.
bool cPS2ChunkResolve::resolveInstance(tInstanceRecord* instance)
{
    instance->m_pModel = mp_World->getModelResource(instance->m_ModelID);
    instance->m_MaterialBlock = instance->m_pModel->m_MaterialBlock;
    instance->m_pInstanceAudio = 0;
    instance->m_pCollideRecord = m_pDummyCollideRecord;
    instance->m_iFlags = m_pDummyCollideRecord->InitFlags;
    instance->m_iFlags &= 0xFFFF0000;
    instance->m_iFlags |= instance->m_iFlags >> 16;
    instance->m_iFlags |= 2;
    resolveInstanceChains(instance);
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveInstanceChains__16cPS2ChunkResolveP15tInstanceRecord);
#ifdef SKIP_ASM
// Resolves the instance's own packet data, one chain for each mesh context of its model.
bool cPS2ChunkResolve::resolveInstanceChains(tInstanceRecord* instance)
{
    instance->m_iPacketData += reinterpret_cast<int>(instance);
    tModelRecord* model = instance->m_pModel;
    tDmaTagVif* chain = reinterpret_cast<tDmaTagVif*>(instance->m_iPacketData);
    int numMeshes = model->m_iNumMeshes;
    tMeshHeirarchyRecord* node = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (int i = 0; i < numMeshes; i++, node++) {
        tMeshRecord* mesh = node->m_Mesh.m_pMesh;
        if (mesh != 0) {
            for (int j = 0; j < mesh->m_iNumContexts; j++) {
                chain = resolveInstanceChain(instance, model, chain);
            }
        }
    }
    return true;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveChain__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP10tDmaTagVif);
#ifdef SKIP_ASM
// VU1 microprogram entry points (VU memory addresses).
extern char D_2320[];
extern char D_2358[];

// Resolves one chain: each pair of ref tags gets real addresses, and the second block's last quadword gets
// the MSCAL that starts its microprogram. Returns the end of the chain.
tDmaTagVif* cPS2ChunkResolve::resolveChain(tInstanceRecord* instance, tModelRecord* model,
                                                tDmaTagVif* chain)
{
    bool done = false;
    bool first = true;
    long tag;
    do {
        tag = chain->Dword[0];
        switch (static_cast<int>((tag << 4) >> 32) & 7) {
        case 3: {
            chain->Word[1] = model->m_iPacketData + chain->Word[1];
            chain++;
            tag = chain->Dword[0];
            int* address = &chain->Word[1];
            *address = model->m_iPacketData + *address;
            chain++;
            int count = static_cast<int>(tag) & 0xFFFF;
            tDmaTagVif* last = *reinterpret_cast<tDmaTagVif**>(address);
            count--;
            last += count;
            if (first) {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_2320) >> 3) | 0x14000000;
                first = false;
            } else {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_2358) >> 3) | 0x14000000;
            }
            break;
        }
        case 6:
            chain++;
            done = true;
            break;
        }
    } while (!done);
    return chain;
}
#endif

INCLUDE_ASM("world/ps2chunkresolve", resolveInstanceChain__16cPS2ChunkResolveP15tInstanceRecordP12tModelRecordP10tDmaTagVif);
#ifdef SKIP_ASM
// The instance's version of the chain: the second block of each pair is in the packet data of the instance.
// 99.15% with a register swap in the extra REF tag. See docs/problematic_functions.md.
tDmaTagVif* cPS2ChunkResolve::resolveInstanceChain(tInstanceRecord* instance, tModelRecord* model,
                                                tDmaTagVif* chain)
{
    bool done = false;
    bool first = true;
    long tag;
    do {
        tag = chain->Dword[0];
        switch (static_cast<int>((tag << 4) >> 32) & 7) {
        case 3: {
            bool extra = false;
            if (chain->Word[1] & 0x80000000) {
                extra = true;
                chain->Word[1] &= 0x7FFFFFFF;
            }
            chain->Word[1] = model->m_iPacketData + chain->Word[1];
            chain++;
            tag = chain->Dword[0];
            int* address = &chain->Word[1];
            *address = instance->m_iPacketData + *address;
            chain++;
            int count = static_cast<int>(tag) & 0xFFFF;
            tDmaTagVif* last = *reinterpret_cast<tDmaTagVif**>(address);
            int index = count - 1;
            last += index;
            if (first) {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_2270) >> 3) | 0x14000000;
            } else {
                last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
            }
            if (extra) {
                if ((static_cast<int>((chain[1].Dword[0] << 4) >> 32) & 7) == 6) {
                    tag = chain->Dword[0];
                    unsigned int block = model->m_iPacketData + chain->Word[1];
                    count = static_cast<int>(tag) & 0xFFFF;
                    last = reinterpret_cast<tDmaTagVif*>(block);
                    index = count - 1;
                    last += index;
                    if (first) {
                        last->Word[2] = (reinterpret_cast<unsigned int>(D_2270) >> 3) | 0x14000000;
                    } else {
                        last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
                    }
                    chain[1].Dword[0] = (static_cast<unsigned long>(block) << 32)
                                        | (0x30000000 | count);
                    chain[2].Dword[0] = 0x60000000;
                    chain[0].Dword[0] = DMA_REF_PACKET(gChunkResolveTagA);
                    chain[0].Dword[1] = 0;
                    chain[1].Dword[1] = 0;
                    chain[2].Dword[1] = 0;
                    chain += 2;
                } else {
                    if (chain->Word[1] & 0x80000000) {
                        chain->Word[1] &= 0x7FFFFFFF;
                    }
                    chain->Word[1] = model->m_iPacketData + chain->Word[1];
                    chain++;
                    tag = chain->Dword[0];
                    address = &chain->Word[1];
                    *address = instance->m_iPacketData + *address;
                    chain++;
                    count = static_cast<int>(tag) & 0xFFFF;
                    last = *reinterpret_cast<tDmaTagVif**>(address);
                    index = count - 1;
                    last += index;
                    last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;

                    tag = chain->Dword[0];
                    address = &chain->Word[1];
                    *address = model->m_iPacketData + *address;
                    chain++;
                    count = static_cast<int>(tag) & 0xFFFF;
                    last = *reinterpret_cast<tDmaTagVif**>(address);
                    index = count - 1;
                    last += index;
                    if (first) {
                        last->Word[2] = (reinterpret_cast<unsigned int>(D_2270) >> 3) | 0x14000000;
                    } else {
                        last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
                    }

                    tag = chain->Dword[0];
                    address = &chain->Word[1];
                    *address = model->m_iPacketData + *address;
                    chain++;
                    count = static_cast<int>(tag) & 0xFFFF;
                    last = *reinterpret_cast<tDmaTagVif**>(address);
                    index = count - 1;
                    last += index;
                    last->Word[2] = (reinterpret_cast<unsigned int>(D_22C8) >> 3) | 0x14000000;
                }
            }
            first = false;
            break;
        }
        case 6:
            chain++;
            done = true;
            break;
        }
    } while (!done);
    return chain;
}
#endif

