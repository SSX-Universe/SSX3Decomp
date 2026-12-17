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

inline void tCrowd3DBlock::add(tResourceID id)
{
    for (int i = 0; i < 32; i++) {
        if (Instances[i].Id == tResourceID::Invalid()) {
            if (NumInstances <= 0) {
                setInstance(id);
            }
            tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
            instance->m_iFlags = (instance->m_iFlags & ~2u) | 4;
            Instances[i].Id = id;
            Instances[i].TextureFrame = NumTextures != 0 ? BXrand() % NumTextures : 0;
            NumInstances++;
            return;
        }
    }
}

inline void tCrowd3DBlock::remove(tResourceID id)
{
    for (int i = 0; i < 32; i++) {
        if (Instances[i].Id == id) {
            tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(id);
            instance->m_iFlags = (instance->m_iFlags & ~4u) | 2;
            Instances[i].Id.m_uiRID = 0xFFFFFFFF;
            if (--NumInstances <= 0) {
                freeAnim();
                init();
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
        Sections[i].init();
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", _$_11cCrowdMan3d);
#ifdef SKIP_ASM
cCrowdMan3d::~cCrowdMan3d()
{
    for (int i = 0; i < 5; i++) {
        Sections[i].purge();
    }
    TheCrowdMan3d = 0;
}
#endif

INCLUDE_ASM("object/crowdman3d", reset__11cCrowdMan3d);
#ifdef SKIP_ASM
// Restarts each of the five blocks.
void cCrowdMan3d::reset()
{
    for (int i = 0; i < 5; i++) {
        Sections[i].purge();
        Sections[i].init();
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", removeSection__11cCrowdMan3dUi);
#ifdef SKIP_ASM
void cCrowdMan3d::removeSection(unsigned int section)
{
    for (int i = 0; i < 5; i++) {
        Sections[i].removeSection(section);
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", add__11cCrowdMan3dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan3d::add(tResourceID id)
{
    tInstanceRecord* inst = cObjectInterface::getWorld()->getInstanceResource(id);
    for (int i = 0; i < 5; i++) {
        if (inst->m_Model.m_pModel->m_RID.m_bfRID.m_uiUID == Sections[i].ModelIndex) {
            Sections[i].add(id);
            return;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex == 0xFFFFFFFF) {
            Sections[i].ModelIndex = inst->m_Model.m_pModel->m_RID.m_bfRID.m_uiUID;
            Sections[i].add(id);
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", remove__11cCrowdMan3dG11tResourceID);
#ifdef SKIP_ASM
void cCrowdMan3d::remove(tResourceID id)
{
    tModelRecord* model = cObjectInterface::getWorld()->getInstanceResource(id)->m_Model.m_pModel;
    for (int i = 0; i < 5; i++) {
        if (model->m_RID.m_bfRID.m_uiUID == Sections[i].ModelIndex) {
            Sections[i].remove(id);
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", update__11cCrowdMan3d);
#ifdef SKIP_ASM
void cCrowdMan3d::update()
{
    for (int i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].update();
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", render__11cCrowdMan3d);
#ifdef SKIP_ASM
void cCrowdMan3d::render()
{
    for (int i = 0; i < 5; i++) {
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].render();
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", writeToReplayFrame__11cCrowdMan3dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan3d::writeToReplayFrame(cReplayFramePtr* data)
{
    for (int i = 0; i < 5; i++) {
        data->write(reinterpret_cast<const char*>(&Sections[i].ModelIndex), sizeof(Sections[i].ModelIndex));
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", readFromReplayFrame__11cCrowdMan3dP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCrowdMan3d::readFromReplayFrame(cReplayFramePtr* data)
{
    reset();
    for (int i = 0; i < 5; i++) {
        data->read(reinterpret_cast<char*>(&Sections[i].ModelIndex), sizeof(Sections[i].ModelIndex));
        if (Sections[i].ModelIndex != 0xFFFFFFFF) {
            Sections[i].readFromReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", init__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::init()
{
    NumInstances = 0;
    Time = 0.0f;
    ModelIndex = 0xFFFFFFFF;
    InstanceId.m_uiRID = 0xFFFFFFFF;
    AnimMats = 0;
    AnimFrames = 0;
    Model = 0;
    NumTextures = 0;
    NumMaterials = 0;
    for (int i = 0; i < 32; i++) {
        Instances[i].Id.m_uiRID = 0xFFFFFFFF;
        Instances[i].TextureFrame = 0;
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", purge__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::purge()
{
    freeAnim();
}
#endif

INCLUDE_ASM("object/crowdman3d", setInstance__13tCrowd3DBlockG11tResourceID);
#ifdef SKIP_ASM
void tCrowd3DBlock::setInstance(tResourceID id)
{
    InstanceId = id;
    Time = 0.0f;
    TimeStep = 1.0f / cAppMan::getAppMan()->getTimerHz();
    setupAnim();
}
#endif

INCLUDE_ASM("object/crowdman3d", setupAnim__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::setupAnim()
{
    tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(InstanceId);
    Model = instance->m_Model.m_pModel;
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
    buildMeshMatrices();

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

INCLUDE_ASM("object/crowdman3d", setTextureFrame__13tCrowd3DBlocki);
#ifdef SKIP_ASM
void tCrowd3DBlock::setTextureFrame(int frame)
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

INCLUDE_ASM("object/crowdman3d", freeAnim__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::freeAnim()
{
    delete[] AnimFrames;
    delete[] AnimMats;
    AnimFrames = 0;
    AnimMats = 0;
}
#endif

INCLUDE_ASM("object/crowdman3d", removeSection__13tCrowd3DBlockUi);
#ifdef SKIP_ASM
void tCrowd3DBlock::removeSection(unsigned int section)
{
    for (int i = 0; i < 32; i++) {
        if (Instances[i].isValid() && Instances[i].Id.m_bfRID.m_uiSectionID == section) {
            remove(Instances[i].Id);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", update__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::update()
{
    Time += TimeStep;
    if (Time > AnimTime) {
        Time -= AnimTime;
    }
    for (int i = 0; i < NumAnimFrames; i++) {
        AnimFrames[i].update(Time);
    }
    buildMeshMatrices();
}
#endif

INCLUDE_ASM("object/crowdman3d", buildMeshMatrices__13tCrowd3DBlock);
#ifdef SKIP_ASM
// Builds every mesh's matrix, as cAnimNode::makeAnimMats does but with no root: an animated mesh takes its next
// animation frame's matrix, and every translation is scaled by the scale of the block's own instance (InstanceId).
void tCrowd3DBlock::buildMeshMatrices()
{
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(Model->m_MeshHeirarchy);
    float s = cObjectInterface::getWorld()->getInstanceResource(InstanceId)->m_fScale;
    t4Vector scale;
    scale.Vector.X = s;
    scale.Vector.Y = s;
    scale.Vector.Z = s;
    scale.Vector.W = 1.0f;
    int frame = 0;
    for (int i = 0; i < Model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], AnimFrames[frame++].getFrameMatrix(), scale);
            } else {
                AnimMats[i] = AnimFrames[frame++].getFrameMatrix();
                t4Vector scaled;
                t4Vector offset = AnimMats[i].getOffset();
                scaled.Vector.X = offset.Vector.X * scale.Vector.X;
                scaled.Vector.Y = offset.Vector.Y * scale.Vector.Y;
                scaled.Vector.Z = offset.Vector.Z * scale.Vector.Z;
                scaled.Vector.W = offset.Vector.W * scale.Vector.W;
                AnimMats[i].setOffset(scaled);
            }
        } else {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                AnimMats[i] = *mesh->m_MeshMatrix.m_pMatrix;
                t4Vector scaled;
                t4Vector offset = AnimMats[i].getOffset();
                scaled.Vector.X = offset.Vector.X * scale.Vector.X;
                scaled.Vector.Y = offset.Vector.Y * scale.Vector.Y;
                scaled.Vector.Z = offset.Vector.Z * scale.Vector.Z;
                scaled.Vector.W = offset.Vector.W * scale.Vector.W;
                AnimMats[i].setOffset(scaled);
            }
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", render__13tCrowd3DBlock);
#ifdef SKIP_ASM
void tCrowd3DBlock::render()
{
    cGraphicsMan* graphics = GrMan;
    for (int i = 0; i < 32; i++) {
        if (Instances[i].Id == tResourceID::Invalid()) {
            continue;
        }
        tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(Instances[i].Id);
        if (!cWorld::getTheWorld()->isValid(instance)) {
            continue;
        }
        if (NumTextures >= 2) {
            setTextureFrame(Instances[i].TextureFrame);
            graphics->RenderModel(instance, reinterpret_cast<tMaterialBlockRecord*>(&MaterialBlock),
                                  instance->m_fmTransform, 1.0f, AnimMats, 0, 0);
        } else {
            graphics->RenderModel(instance, AnimMats, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("object/crowdman3d", writeToReplayFrame__13tCrowd3DBlockP15cReplayFramePtr);
#ifdef SKIP_ASM
void tCrowd3DBlock::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<tCrowd3DSectionState*>(this)),
                sizeof(tCrowd3DSectionState));
}
#endif

INCLUDE_ASM("object/crowdman3d", readFromReplayFrame__13tCrowd3DBlockP15cReplayFramePtr);
#ifdef SKIP_ASM
void tCrowd3DBlock::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(static_cast<tCrowd3DSectionState*>(this)),
               sizeof(tCrowd3DSectionState));
    freeAnim();
    setupAnim();
}
#endif

INCLUDE_RODATA("object/crowdman3d", D_0048E758);

INCLUDE_RODATA("object/crowdman3d", D_0048E768);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cCrowdMan3d* TheCrowdMan3d = 0;
#endif
