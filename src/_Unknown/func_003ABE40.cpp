#include "common.h"
#include "world/chunkresolve.h"
#include "world/worldcache.h"

INCLUDE_ASM("_Unknown/func_003ABE40", resolveModel__16cPspChunkResolveP12tModelRecord);
#ifdef SKIP_ASM
bool cPspChunkResolve::resolveModel(tModelRecord* model)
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
    func_003ABF20(model);
    return true;
}
#endif
