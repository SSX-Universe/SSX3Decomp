#include "common.h"
#include "object/crowdman3d.h"
#include "object/keyframeanim.h"
#include "replay/frameptr.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "util/objectinterface.h"
#include "bx/appman.h"
#include "render/graphicsman.h"
#include "object/instancenode.h"
#include "bx/bxutil.h"
#include "bx/memman.h"
#include "realmem.h"

inline void tUnknownCrowd3DSection::add(tResourceID id)
{
    for (int i = 0; i < 32; i++) {
        if (~Instances[i].Id.m_ID == 0) {
            if (NumInstances <= 0) {
                func_00344368(id);
            }
            tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
            instance->m_iFlags = (instance->m_iFlags & ~2u) | 4;
            Instances[i].Id = id;
            if (NumTextures != 0) {
                Instances[i].TextureFrame = BXrand() % NumTextures;
            } else {
                Instances[i].TextureFrame = 0;
            }
            NumInstances++;
            return;
        }
    }
}

inline void tUnknownCrowd3DSection::remove(tResourceID id)
{
    for (int i = 0; i < 32; i++) {
        if (Instances[i].Id == id) {
            tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
            instance->m_iFlags = (instance->m_iFlags & ~4u) | 2;
            Instances[i].Id.m_ID = 0xFFFFFFFF;
            if (--NumInstances <= 0) {
                func_00344800();
                func_003442E0();
            }
            return;
        }
    }
}

INCLUDE_ASM("object/crowdman3d", __11cCrowdMan3d);
#ifdef SKIP_ASM
cCrowdMan3d::cCrowdMan3d()
{
    TheCrowdMan3d = this;
    for (int i = 0; i < 5; i++) {
        Sections[i].func_003442E0();
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", _$_11cCrowdMan3d);
#ifdef SKIP_ASM
cCrowdMan3d::~cCrowdMan3d()
{
    for (int i = 0; i < 5; i++) {
        Sections[i].func_00344348();
    }
    TheCrowdMan3d = 0;
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00343BC0__11cCrowdMan3d);
#ifdef SKIP_ASM
// Restarts each of the five blocks.
void cCrowdMan3d::func_00343BC0()
{
    for (int i = 0; i < 5; i++) {
        Sections[i].func_00344348();
        Sections[i].func_003442E0();
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00343C08__11cCrowdMan3dUi);
#ifdef SKIP_ASM
void cCrowdMan3d::func_00343C08(unsigned int section)
{
    for (int i = 0; i < 5; i++) {
        Sections[i].func_00344898(section);
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00343C60__11cCrowdMan3dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan3d::func_00343C60(tResourceID id)
{
    tModelRecord* model = cObjectInterface::getWorld()->getInstanceResource(id)->m_pModel;
    int i;
    for (i = 0; i < 5; i++) {
        if (model->m_RID.m_Index == Sections[i].ModelIndex) {
            Sections[i].add(id);
            return;
        }
    }
    for (i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex == 0xFFFFFFFF) {
            Sections[i].ModelIndex = model->m_RID.m_Index;
            Sections[i].add(id);
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00343F38__11cCrowdMan3dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan3d::func_00343F38(tResourceID id)
{
    tModelRecord* model = cObjectInterface::getWorld()->getInstanceResource(id)->m_pModel;
    for (int i = 0; i < 5; i++) {
        if (model->m_RID.m_Index == Sections[i].ModelIndex) {
            Sections[i].remove(id);
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_003440C8__11cCrowdMan3d);
#ifdef SKIP_ASM
void cCrowdMan3d::func_003440C8()
{
    for (int i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].func_003449F0();
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344138__11cCrowdMan3d);
#ifdef SKIP_ASM
void cCrowdMan3d::func_00344138()
{
    for (int i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].func_00344E18();
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_003441A8__11cCrowdMan3dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan3d::func_003441A8(cReplayFramePtr* data)
{
    for (int i = 0; i < 5; i++) {
        data->write(reinterpret_cast<const char*>(&Sections[i].ModelIndex), sizeof(Sections[i].ModelIndex));
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].func_00344FC0(data);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344240__11cCrowdMan3dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan3d::func_00344240(cReplayFramePtr* data)
{
    func_00343BC0();
    for (int i = 0; i < 5; i++) {
        data->read(reinterpret_cast<char*>(&Sections[i].ModelIndex), sizeof(Sections[i].ModelIndex));
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].func_00344FF8(data);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_003442E0__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_003442E0()
{
    NumInstances = 0;
    Time = 0.0f;
    ModelIndex = 0xFFFFFFFF;
    InstanceId.m_ID = 0xFFFFFFFF;
    AnimMats = 0;
    AnimFrames = 0;
    Model = 0;
    NumTextures = 0;
    NumMaterials = 0;
    for (int i = 0; i < 32; i++) {
        Instances[i].Id.m_ID = 0xFFFFFFFF;
        Instances[i].TextureFrame = 0;
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344348__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344348()
{
    func_00344800();
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344368__22tUnknownCrowd3DSectionG11tResourceID);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344368(tResourceID id)
{
    InstanceId = id;
    Time = 0.0f;
    TimeStep = 1.0f / cAppMan::getAppMan()->getTimerHz();
    func_003443A8();
}
#endif

INCLUDE_ASM("object/crowdman3d", func_003443A8__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_003443A8()
{
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(InstanceId);
    Model = instance->m_pModel;
    AnimTime = Model->m_fAnimTime;
    t4Matrix*& animMats = AnimMats; // retail takes the member's address before allocating
    animMats = new ("AnimMats", 0x20000000, 0) t4Matrix[Model->m_iNumMeshes];
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(Model->m_MeshHeirarchy);
    NumAnimFrames = 0;
    int i;
    for (i = 0; i < Model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            NumAnimFrames++;
        }
    }
    if (NumAnimFrames) {
        cMeshAnimFrame*& animFrames = AnimFrames;
        animFrames = new ("CrowdAnimMesh", 0x20000000, 0) cMeshAnimFrame[NumAnimFrames];
    } else {
        AnimFrames = 0;
    }
    int frame = 0;
    mesh = reinterpret_cast<tMeshHeirarchyRecord*>(Model->m_MeshHeirarchy);
    for (i = 0; i < Model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            AnimFrames[frame++].setAnimRecord(mesh->m_MeshAnim.m_pAnim);
        }
    }
    for (i = 0; i < NumAnimFrames; i++) {
        AnimFrames[i].update(Time);
    }
    func_00344AA0();

    NumTextures = 0;
    tMaterialBlockRecord* block = reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock);
    NumMaterials = block->m_iNumMaterials;
    for (i = 0; i < NumMaterials; i++) {
        tTextureFlipRecord* flip = reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock)
                                       ->m_Materials[i].m_pMaterial->m_TextureFlip.m_pTextureFlip;
        if (flip) {
            NumTextures = flip->m_iNumTextures;
            break;
        }
    }
    MEM_fill(&MaterialBlock, 0, sizeof(MaterialBlock));
    MaterialBlock.m_iNumMaterials = NumMaterials;
    for (i = 0; i < NumMaterials; i++) {
        tMaterialRecord* material =
            reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock)->m_Materials[i].m_pMaterial;
        if (material->m_TextureFlip.m_pTextureFlip) {
            MaterialBlock.Materials[i] = &MaterialBlock.MaterialRecords[i];
            MaterialBlock.Materials[i]->Unknown0C = material->Unknown0C;
            tMaterialRecord* first = MaterialBlock.MaterialRecords;
            for (int k = 1; k < 4; k++) {  // counting from 1 keeps retail's upward walk
                // Retail clears the first record's, whichever material this is (as in setupTexFlip).
                first->Unknown02[k - 1] = -1;
            }
            MaterialBlock.MaterialRecords[i].m_sTexture =
                material->m_TextureFlip.m_pTextureFlip->GetTextureTable()[0];
        } else {
            MaterialBlock.Materials[i] = material;
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344730__22tUnknownCrowd3DSectioni);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344730(int frame)
{
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(InstanceId);
    for (int i = 0; i < NumMaterials; i++) {
        tMaterialBlockRecord* block = reinterpret_cast<tMaterialBlockRecord*>(instance->m_MaterialBlock);
        tTextureFlipRecord* flip = block->m_Materials[i].m_pMaterial->m_TextureFlip.m_pTextureFlip;
        if (flip) {
            MaterialBlock.MaterialRecords[i].m_sTexture = flip->GetTextureTable()[frame];
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344800__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344800()
{
    delete[] AnimFrames;
    delete[] AnimMats;
    AnimFrames = 0;
    AnimMats = 0;
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344898__22tUnknownCrowd3DSectionUi);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344898(unsigned int section)
{
    for (int i = 0; i < 32; i++) {
        if (~Instances[i].Id.m_ID != 0 && Instances[i].Id.m_Section == section) {
            remove(Instances[i].Id);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_003449F0__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_003449F0()
{
    Time += TimeStep;
    if (Time > AnimTime) {
        Time -= AnimTime;
    }
    for (int i = 0; i < NumAnimFrames; i++) {
        AnimFrames[i].update(Time);
    }
    func_00344AA0();
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344AA0__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
// Builds every mesh's matrix, as cAnimNode::makeAnimMats does but with no root: an animated mesh takes its next
// animation frame's matrix, and every translation is scaled by the scale of the block's own instance (InstanceId).
void tUnknownCrowd3DSection::func_00344AA0()
{
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(Model->m_MeshHeirarchy);
    float s = cObjectInterface::getWorld()->getInstanceResource(InstanceId)->m_fScale;
    t4Vector scale;
    scale.x = s;
    scale.y = s;
    scale.z = s;
    scale.w = 1.0f;
    int frame = 0;
    for (int i = 0; i < Model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], AnimFrames[frame++].getFrameMatrix(), scale);
            } else {
                AnimMats[i] = AnimFrames[frame++].getFrameMatrix();
                t4Vector scaled;
                t4Vector offset = AnimMats[i].getOffset();
                scaled.x = offset.x * scale.x;
                scaled.y = offset.y * scale.y;
                scaled.z = offset.z * scale.z;
                scaled.w = offset.w * scale.w;
                AnimMats[i].setOffset(scaled);
            }
        } else {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                AnimMats[i] = *mesh->m_MeshMatrix.m_pMatrix;
                t4Vector scaled;
                t4Vector offset = AnimMats[i].getOffset();
                scaled.x = offset.x * scale.x;
                scaled.y = offset.y * scale.y;
                scaled.z = offset.z * scale.z;
                scaled.w = offset.w * scale.w;
                AnimMats[i].setOffset(scaled);
            }
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344E18__22tUnknownCrowd3DSection);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344E18()
{
    cGraphicsMan* graphics = D_004A5B80;
    for (int i = 0; i < 32; i++) {
        tUnknownCrowd3DInstance* crowd = &Instances[i];
        if (~crowd->Id.m_ID != 0) {
            tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(crowd->Id);
            if (cWorld::getTheWorld()->isValid(instance)) {
                if (NumTextures >= 2) {
                    func_00344730(Instances[i].TextureFrame);
                    graphics->RenderModel(instance, reinterpret_cast<tMaterialBlockRecord*>(&MaterialBlock),
                                          instance->m_fmTransform, 1.0f, AnimMats, 0, 0);
                } else {
                    graphics->RenderModel(instance, AnimMats, 0, 0);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344FC0__22tUnknownCrowd3DSectionP15cReplayFramePtr);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344FC0(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<tUnknownCrowd3DSectionState*>(this)),
                sizeof(tUnknownCrowd3DSectionState));
}
#endif

INCLUDE_ASM("object/crowdman3d", func_00344FF8__22tUnknownCrowd3DSectionP15cReplayFramePtr);
#ifdef SKIP_ASM
void tUnknownCrowd3DSection::func_00344FF8(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(static_cast<tUnknownCrowd3DSectionState*>(this)),
               sizeof(tUnknownCrowd3DSectionState));
    func_00344800();
    func_003443A8();
}
#endif

INCLUDE_RODATA("object/crowdman3d", D_0048E768);

