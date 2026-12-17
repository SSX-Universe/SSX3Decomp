#include "common.h"
#include "eamath.h"
#include "bx/memman.h"
#include "object/instancenode.h"
#include "wscript/wscriptargs.h"
#include "realmem.h"
#include "util/objectinterface.h"
#include "replay/frameptr.h"
#include "world/worldcache.h"
#include "world/chunkresolve.h"
#include "render/graphicsman.h"

INCLUDE_ASM("object/instancenode", __13cInstanceNodei12tObjNodeTypeP15tInstanceRecord);
#ifdef SKIP_ASM
cInstanceNode::cInstanceNode(const int bucket, tObjNodeType type, tInstanceRecord* inst)
    : cSortObjNode(bucket, type)
{
    Instance = inst;
    setActiveNode(inst);
    // Instances with flag 0x100, and dead or hidden ones, don't go into a focus box.
    if (!(inst->m_iFlags & 0x100)) {
        if (type != ATYPE_DEAD && type != ATYPE_HIDE && type != ATYPE_DEADFADE) {
            cObjectInterface::addToFocusBox(inst);
        }
    }
}
#endif

INCLUDE_ASM("object/instancenode", __13cInstanceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cInstanceNode::cInstanceNode(const int bucket, cBxReplayFrame* data)
    : cSortObjNode(bucket, data)
{
    Instance = data->readReplayInstance(this);
}
#endif

INCLUDE_ASM("object/instancenode", _$_13cInstanceNode);
#ifdef SKIP_ASM
// Detaches the instance, then puts back the flags its upper half saved.
cInstanceNode::~cInstanceNode()
{
    clearActiveNode(Instance);
    Instance->m_iFlags &= 0xFFFF0300;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
}
#endif

INCLUDE_ASM("object/instancenode", setActiveNode__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
void cInstanceNode::setActiveNode(tInstanceRecord* inst)
{
    inst->m_pActiveNode = this;
}
#endif

INCLUDE_ASM("object/instancenode", clearActiveNode__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Detaches the instance from this node if this is the node driving it.
void cInstanceNode::clearActiveNode(tInstanceRecord* inst)
{
    if (inst != 0 && inst->m_pActiveNode == this) {
        inst->m_pActiveNode = 0;
    }
}
#endif

INCLUDE_ASM("object/instancenode", runInitScript__13cInstanceNode);
#ifdef SKIP_ASM
void cInstanceNode::runInitScript()
{
    cObjectInterface::runInitScript(Instance);
}
#endif

INCLUDE_ASM("object/instancenode", runExpireScript__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::runExpireScript()
{
    return cObjectInterface::runExpireScript(Instance);
}
#endif

INCLUDE_ASM("object/instancenode", runOnLoseFocusScript__13cInstanceNode);
#ifdef SKIP_ASM
bool cInstanceNode::runOnLoseFocusScript()
{
    return cObjectInterface::runOnLoseFocusScript(Instance);
}
#endif

INCLUDE_ASM("object/instancenode", expire__13cInstanceNodeb);
#ifdef SKIP_ASM
// Unless the expire script takes over, restores the instance flags from their upper half, marks the
// instance expired and deletes the node.
void cInstanceNode::expire(const bool runscript)
{
    if (runscript && runExpireScript()) {
        return;
    }
    Instance->m_iFlags &= 0xFFFF0300;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    delete this;
}
#endif

INCLUDE_ASM("object/instancenode", loseFocus__13cInstanceNode);
#ifdef SKIP_ASM
// Clears the low half of the instance flags, ORs the high half into it, sets bit 1 and deletes this node.
void cInstanceNode::loseFocus()
{
    Instance->m_iFlags &= 0xFFFF0000;
    Instance->m_iFlags |= Instance->m_iFlags >> 16;
    Instance->m_iFlags |= 2;
    delete this;
}
#endif

INCLUDE_ASM("object/instancenode", runCollideScript__13cInstanceNodePC12tCollideInfoPC14tIntersectInfoP6cBeing);
#ifdef SKIP_ASM
void cInstanceNode::runCollideScript(const tCollideInfo* tc, const tIntersectInfo* ti, cBeing* pBeing)
{
    cObjectInterface::runCollideScript(tc, ti, pBeing);
}
#endif

INCLUDE_ASM("object/instancenode", makeThisDead__13cInstanceNode);
#ifdef SKIP_ASM
void cInstanceNode::makeThisDead()
{
    tInstanceRecord* instance = Instance;
    delete this;
    new ("DeadNode", 0x20000000, 0) cDeadNode(instance);
}
#endif

INCLUDE_ASM("object/instancenode", writeToReplayFrame__13cInstanceNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cInstanceNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cSortObjNode::writeToReplayFrame(data);
    data->writeReplayInstance(this);
}
#endif

INCLUDE_ASM("object/instancenode", buildMeshMat__13cInstanceNodePC15tInstanceRecordiR8t4Matrix);
#ifdef SKIP_ASM
// PSP overload of animscalemult: scales parent's translation and multiplies child * scaled.
static inline t4Matrix animscalemult(const t4Matrix& r, const t4Vector& s, const t4Matrix& l)
{
    t4Matrix scaled;
    scaled.setXAxis(l.getXAxis());
    scaled.setYAxis(l.getYAxis());
    scaled.setZAxis(l.getZAxis());
    t4Vector scaledOffset;
    t4Vector offset = l.getOffset();
    scaledOffset.Vector.X = offset.Vector.X * s.Vector.X;
    scaledOffset.Vector.Y = offset.Vector.Y * s.Vector.Y;
    scaledOffset.Vector.Z = offset.Vector.Z * s.Vector.Z;
    scaledOffset.Vector.W = offset.Vector.W * s.Vector.W;
    scaled.setOffset(scaledOffset);
    return r * scaled;
}

// The world matrix of one mesh of an instance (or of the instance itself for mesh -1): an active node's own
// animation matrix when it has one, otherwise the mesh's matrix and its parents' under the root transform, with
// the translations scaled by the instance's scale.
void cInstanceNode::buildMeshMat(const tInstanceRecord* inst, int mesh, t4Matrix& mat)
{
    const t4Matrix* root = &inst->m_fmTransform;
    tModelRecord* pModel = inst->m_Model.m_pModel;
    if (inst->m_pActiveNode) {
        if (mesh != -1 && inst->m_pActiveNode->hasAnimMats()) {
            mat = *inst->m_pActiveNode->getAnimMat(mesh);
            return;
        }
        root = inst->m_pActiveNode->getRootTransform();
    }
    tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(pModel->m_MeshHeirarchy);
    if (mesh >= 0) {
        float s = inst->m_fScale;
        t4Vector scale;
        scale.Vector.X = s;
        scale.Vector.Y = s;
        scale.Vector.Z = s;
        scale.Vector.W = 1.0f;
        mat = *meshes[mesh].m_MeshMatrix.m_pMatrix;
        {
            t4Vector scaledOffset;
            t4Vector offset = mat.getOffset();
            scaledOffset.Vector.X = offset.Vector.X * scale.Vector.X;
            scaledOffset.Vector.Y = offset.Vector.Y * scale.Vector.Y;
            scaledOffset.Vector.Z = offset.Vector.Z * scale.Vector.Z;
            scaledOffset.Vector.W = offset.Vector.W * scale.Vector.W;
            mat.setOffset(scaledOffset);
        }
        for (mesh = meshes[mesh].m_iParentID; mesh != -1; mesh = meshes[mesh].m_iParentID) {
            mat = animscalemult(mat, scale, *meshes[mesh].m_MeshMatrix.m_pMatrix);
        }
        mat = mat * *root;
    } else {
        mat = *root;
    }
}
#endif

INCLUDE_ASM("object/instancenode", makeAnimMats__13cInstanceNodePC8t4MatrixP8t4Matrix);
#ifdef SKIP_ASM
// Builds every mesh's matrix: its parent mesh's (or root, for the top meshes) times its own, with the
// translation scaled by the instance's scale. Parents come before their children.
void cInstanceNode::makeAnimMats(const t4Matrix* root, t4Matrix* animMats)
{
    tModelRecord* model = Instance->m_Model.m_pModel;
    float s = Instance->m_fScale;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    t4Vector scale;
    scale.Vector.X = s;
    scale.Vector.Y = s;
    scale.Vector.Z = s;
    scale.Vector.W = 1.0f;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_iParentID != -1) {
            animMats[i] = animscalemult(animMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
        } else {
            animMats[i] = animscalemult(*root, *mesh->m_MeshMatrix.m_pMatrix, scale);
        }
    }
}
#endif

INCLUDE_ASM("object/instancenode", getBoundBoxInfo__C13cInstanceNodeR9tBoundBoxRf);
#ifdef SKIP_ASM
// Gives the instance's bounding box, and the distance from its position to the furthest corner of that box.
void cInstanceNode::getBoundBoxInfo(tBoundBox& boundbox, float& radius) const
{
    {
        t4Vector point;
        point.Vector.X = Instance->m_fvMin.Vector.X;
        point.Vector.Y = Instance->m_fvMin.Vector.Y;
        point.Vector.Z = Instance->m_fvMin.Vector.Z;
        point.Vector.W = 1.0f;
        boundbox.MinPoint = point;
        point.Vector.X = Instance->m_fvMax.Vector.X;
        point.Vector.Y = Instance->m_fvMax.Vector.Y;
        point.Vector.Z = Instance->m_fvMax.Vector.Z;
        boundbox.MaxPoint = point;
    }
    float maxDistSq = 0.0f;
    const t4Vector& min = boundbox.MinPoint;
    const t4Vector& max = boundbox.MaxPoint;
    const t4Vector& position = Instance->m_fmTransform.getOffset();
    for (int i = 0; i < 8; i++) {
        float x = (i & 1) ? min.Vector.X : max.Vector.X;
        float y = (i & 2) ? min.Vector.Y : max.Vector.Y;
        float z = (i & 4) ? min.Vector.Z : max.Vector.Z;
        t4Vector corner;
        corner.Vector.X = x;
        corner.Vector.Y = y;
        corner.Vector.Z = z;
        corner.Vector.W = 1.0f;
        t4Vector offset = corner - position;
        float distSq = offset * offset;
        if (maxDistSq < distSq) {
            maxDistSq = distSq;
        }
    }
    radius = EA::Math::fSqrt(maxDistSq);
}
#endif

INCLUDE_ASM("object/instancenode", hasAnimationChannels__13cInstanceNodePC15tInstanceRecord);
#ifdef SKIP_ASM
// Whether any mesh of the instance's model is animated.
bool cInstanceNode::hasAnimationChannels(const tInstanceRecord* instance)
{
    tModelRecord* model = instance->m_Model.m_pModel;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_MeshAnim.m_pAnim) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("object/instancenode", __9cDeadNodeP15tInstanceRecord);
#ifdef SKIP_ASM
cDeadNode::cDeadNode(tInstanceRecord* pInst) : cInstanceNode(8, ATYPE_DEAD, pInst)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __13cDeadFadeNodeiP15tInstanceRecordP17tMakeDeadFadeDataP13cInstanceNode);
#ifdef SKIP_ASM
// Takes over a dying instance: keeps the old node's mesh matrices (or builds them from the instance's model) so
// the instance can fade and sink from where it was, then deletes the old node.
cDeadFadeNode::cDeadFadeNode(const int bucket, tInstanceRecord* pInst, tMakeDeadFadeData* ddata, cInstanceNode* pOldNode)
    : cInstanceNode(bucket, ATYPE_DEADFADE, pInst)
{
    Data = *reinterpret_cast<tMakeDeadData*>(ddata); // the first 0xC bytes of the fade data
    FadeRate = cObjectInterface::getUpdateTime() / ddata->FadeTime;
    DistRate = ddata->ZVel * cObjectInterface::getUpdateTime();
    Fade = 1.0f;
    Dist = 0.0f;
    tModelRecord* model = Instance->m_Model.m_pModel;
    AnimMats = new ("DeadFadeAnimMats", 0x20000000, 0) t4Matrix[model->m_iNumMeshes];
    if (pOldNode && pOldNode->hasAnimMats()) {
        MEM_copy(AnimMats, pOldNode->getAnimMats(), model->m_iNumMeshes * sizeof(t4Matrix));
    } else {
        const t4Matrix* root = &Instance->m_fmTransform;
        if (pOldNode) {
            root = pOldNode->getRootTransform();
        }
        float s = Instance->m_fScale;
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        t4Vector scale;
        scale.Vector.X = s;
        scale.Vector.Y = s;
        scale.Vector.Z = s;
        scale.Vector.W = 1.0f;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                AnimMats[i] = animscalemult(*root, *mesh->m_MeshMatrix.m_pMatrix, scale);
            }
        }
    }
    if (pOldNode) {
        delete pOldNode;
    }
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __13cDeadFadeNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDeadFadeNode::cDeadFadeNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
    Data.InstId.m_uiRID = 0xFFFFFFFF;
    AnimMats = 0;
}
#endif

INCLUDE_ASM("object/instancenode", _$_13cDeadFadeNode);
#ifdef SKIP_ASM
cDeadFadeNode::~cDeadFadeNode()
{
    if (AnimMats) {
        delete[] AnimMats;
    }
}
#endif

INCLUDE_ASM("object/instancenode", update__13cDeadFadeNode);
#ifdef SKIP_ASM
// Drifts while fading; once faded out, the instance is made dead.
void cDeadFadeNode::update()
{
    Dist += DistRate;
    if (0.0f < Fade) {
        Fade -= FadeRate;
    } else {
        cObjectInterface::makeDead(Instance, &Data);
    }
}
#endif

INCLUDE_ASM("object/instancenode", loseFocus__13cDeadFadeNode);
#ifdef SKIP_ASM
void cDeadFadeNode::loseFocus()
{
    cObjectInterface::makeDead(Instance, &Data);
}
#endif

INCLUDE_ASM("object/instancenode", render__13cDeadFadeNode);
#ifdef SKIP_ASM
// Draws the dead instance, sunk by Dist and with the Fade alpha, unless its box is off screen.
void cDeadFadeNode::render()
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    cGraphicsMan* grMan = GrMan;
    if (grMan->ClipBoundBox(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f),
                               grMan->GetNetMatrix()) == 1) {
        return;
    }
    t4Matrix mat;
    mat.setIdentity();
    mat.setOffset(t4Vector(0.0f, 0.0f, -Dist, 1.0f));
    grMan->RenderModel(Instance, reinterpret_cast<tMaterialBlockRecord*>(Instance->m_MaterialBlock), mat,
                          Fade, AnimMats, 0, 0);
}
#endif

INCLUDE_ASM("object/instancenode", writeToReplayFrame__13cDeadFadeNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cDeadFadeNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/instancenode", __9cHideNodeP15tInstanceRecord);
#ifdef SKIP_ASM
cHideNode::cHideNode(tInstanceRecord* pInst) : cInstanceNode(1, ATYPE_HIDE, pInst)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __9cHideNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cHideNode::cHideNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
}
#endif

INCLUDE_ASM("object/instancenode", writeToReplayFrame__9cHideNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cHideNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/instancenode", __12cRestoreNodeP15tInstanceRecord);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(tInstanceRecord* pInst) : cInstanceNode(1, ATYPE_RESTORE, pInst)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __12cRestoreNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(const int bucket, cBxReplayFrame* data) : cInstanceNode(bucket, data)
{
}
#endif

INCLUDE_ASM("object/instancenode", writeToReplayFrame__12cRestoreNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRestoreNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/instancenode", __12cInstanceManii);
#ifdef SKIP_ASM
// Allocates the records and threads them all onto the free list.
cInstanceMan::cInstanceMan(int instanceSectionId, int numInstances)
{
    InstanceSectionId = instanceSectionId;
    NumInstances = numInstances;
    tInstanceManRecord*& instances = Instances;
    instances = new ("Instance", 0x20000000, 0) tInstanceManRecord[numInstances];
    FreeInstances = 0;
    for (int i = 0; i < NumInstances; i++) {
        reinterpret_cast<tInstanceList*>(&Instances[i])->Next = FreeInstances;
        FreeInstances = reinterpret_cast<tInstanceList*>(&Instances[i]);
    }
}
#endif

INCLUDE_ASM("object/instancenode", _$_12cInstanceMan);
#ifdef SKIP_ASM
cInstanceMan::~cInstanceMan()
{
    if (Instances) {
        delete[] Instances;
    }
}
#endif

INCLUDE_ASM("object/instancenode", allocInstance__12cInstanceMan);
#ifdef SKIP_ASM
// Takes the first free record, gives it a resource ID from this section and its index, and flags it 0x2000.
tInstanceRecord* cInstanceMan::allocInstance()
{
    tInstanceList* node = FreeInstances;
    if (node != 0) {
        FreeInstances = node->Next;
    }

    tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
    instance->m_RID.m_bfRID.m_uiSectionID = InstanceSectionId;
    int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
    instance->m_RID.m_uiRID = instance->m_RID.m_bfRID.m_uiSectionID | (index << 8);
    instance->m_iFlags |= 0x2000;
    return instance;
}
#endif

INCLUDE_ASM("object/instancenode", allocInstance__12cInstanceManG11tResourceID);
#ifdef SKIP_ASM
// Takes the free record at the ID's index, if it is on the free list, as allocInstance() does the first one.
tInstanceRecord* cInstanceMan::allocInstance(tResourceID id)
{
    tInstanceList** link = &FreeInstances;
    for (tInstanceList* node = *link; node != 0; node = node->Next) {
        if (reinterpret_cast<tInstanceManRecord*>(node) - Instances == id.m_bfRID.m_uiUID) {
            *link = node->Next;

            tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
            instance->m_RID.m_bfRID.m_uiSectionID = InstanceSectionId;
            int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
            instance->m_RID.m_uiRID = instance->m_RID.m_bfRID.m_uiSectionID | (index << 8);
            instance->m_iFlags |= 0x2000;
            return instance;
        }
        link = &node->Next;
    }
    return 0;
}
#endif

INCLUDE_ASM("object/instancenode", freeInstance__12cInstanceManP15tInstanceRecord);
#ifdef SKIP_ASM
// Puts the record back on the free list.
void cInstanceMan::freeInstance(tInstanceRecord* inst)
{
    tInstanceList* node = reinterpret_cast<tInstanceList*>(inst);
    node->Next = FreeInstances;
    FreeInstances = node;
}
#endif

INCLUDE_ASM("object/instancenode", copyInstance__12cInstanceManP15tInstanceRecordT1);
#ifdef SKIP_ASM
// Copies a record over another, keeping the destination's resource ID, and flags the copy with 0x2000.
void cInstanceMan::copyInstance(tInstanceRecord* dst, tInstanceRecord* src)
{
    tResourceID id = dst->m_RID;
    MEM_copy(dst, src, sizeof(tInstanceRecord));
    dst->m_RID = id;
    dst->m_iFlags |= 0x2000;
}
#endif

INCLUDE_RODATA("object/instancenode", D_0048E8A8);

INCLUDE_RODATA("object/instancenode", D_0048E8C0);

INCLUDE_ASM("object/instancenode", getInstanceRecord__12cInstanceManG11tResourceID);
#ifdef SKIP_ASM
// Takes the record at the ID's index when the ID belongs to this manager's section; no free-list check.
tInstanceRecord* cInstanceMan::getInstanceRecord(tResourceID instId)
{
    if (instId.m_bfRID.m_uiSectionID == InstanceSectionId) {
        tInstanceList* node = reinterpret_cast<tInstanceList*>(&Instances[instId.m_bfRID.m_uiUID]);
        tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
        instance->m_RID.m_bfRID.m_uiSectionID = InstanceSectionId;
        int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
        instance->m_RID.m_uiRID = instance->m_RID.m_bfRID.m_uiSectionID | (index << 8);
        instance->m_iFlags |= 0x2000;
        return instance;
    }
    return 0;
}
#endif

