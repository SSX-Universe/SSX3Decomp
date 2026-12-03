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
cInstanceNode::cInstanceNode(const int id, tObjNodeType type, tInstanceRecord* instance)
    : cSortObjNode(id, type)
{
    Instance = instance;
    setActiveNode(instance);
    // Instances with flag 0x100, and dead or hidden ones, don't go into a focus box.
    if (!(instance->m_iFlags & 0x100)) {
        if (type != ATYPE_DEAD && type != ATYPE_HIDE && type != ATYPE_DEADFADE) {
            cObjectInterface::addToFocusBox(instance);
        }
    }
}
#endif

INCLUDE_ASM("object/instancenode", __13cInstanceNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cInstanceNode::cInstanceNode(const int id, cBxReplayFrame* data)
    : cSortObjNode(id, data)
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
void cInstanceNode::setActiveNode(tInstanceRecord* instance)
{
    instance->m_pActiveNode = this;
}
#endif

INCLUDE_ASM("object/instancenode", clearActiveNode__13cInstanceNodeP15tInstanceRecord);
#ifdef SKIP_ASM
// Detaches the instance from this node if this is the node driving it.
void cInstanceNode::clearActiveNode(tInstanceRecord* instance)
{
    if (instance != 0 && instance->m_pActiveNode == this) {
        instance->m_pActiveNode = 0;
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
void cInstanceNode::expire(const bool runScript)
{
    if (runScript && runExpireScript()) {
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
void cInstanceNode::runCollideScript(const tCollideInfo* collide, const tIntersectInfo* intersect, cBeing* being)
{
    cObjectInterface::runCollideScript(collide, intersect, being);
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
// The world matrix of one mesh of an instance (or of the instance itself for mesh -1): an active node's own
// animation matrix when it has one, otherwise the mesh's matrix and its parents' under the root transform, with
// the translations scaled by the instance's scale.
void cInstanceNode::buildMeshMat(const tInstanceRecord* instance, int mesh, t4Matrix& transform)
{
    const t4Matrix* root = &instance->m_fmTransform;
    tModelRecord* model = instance->m_pModel;
    if (instance->m_pActiveNode) {
        if (mesh != -1 && instance->m_pActiveNode->hasAnimMats()) {
            transform = *instance->m_pActiveNode->getAnimMat(mesh);
            return;
        }
        root = instance->m_pActiveNode->getRootTransform();
    }
    tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    if (mesh >= 0) {
        float s = instance->m_fScale;
        t4Vector scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        scale.w = 1.0f;
        transform = *meshes[mesh].m_MeshMatrix.m_pMatrix;
        t4Vector scaledOffset;
        t4Vector offset = transform.getOffset();
        scaledOffset.x = offset.x * scale.x;
        scaledOffset.y = offset.y * scale.y;
        scaledOffset.z = offset.z * scale.z;
        scaledOffset.w = offset.w * scale.w;
        transform.setOffset(scaledOffset);
        for (mesh = meshes[mesh].m_iParentID; mesh != -1; mesh = meshes[mesh].m_iParentID) {
            const t4Matrix& local = *meshes[mesh].m_MeshMatrix.m_pMatrix;
            t4Matrix scaled;
            scaled.setXAxis(local.getXAxis());
            scaled.setYAxis(local.getYAxis());
            scaled.setZAxis(local.getZAxis());
            t4Vector localOffset = local.getOffset();
            t4Vector scaledLocal;
            scaledLocal.x = localOffset.x * scale.x;
            scaledLocal.y = localOffset.y * scale.y;
            scaledLocal.z = localOffset.z * scale.z;
            scaledLocal.w = localOffset.w * scale.w;
            scaled.setOffset(scaledLocal);
            transform = transform * scaled;
        }
        transform = transform * *root;
    } else {
        transform = *root;
    }
}
#endif

INCLUDE_ASM("object/instancenode", makeAnimMats__13cInstanceNodePC8t4MatrixP8t4Matrix);
#ifdef SKIP_ASM
// Builds every mesh's matrix: its parent mesh's (or root, for the top meshes) times its own, with the
// translation scaled by the instance's scale. Parents come before their children.
void cInstanceNode::makeAnimMats(const t4Matrix* root, t4Matrix* mats)
{
    tModelRecord* model = Instance->m_pModel;
    float s = Instance->m_fScale;
    tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
    t4Vector scale;
    scale.x = s;
    scale.y = s;
    scale.z = s;
    scale.w = 1.0f;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        if (mesh->m_iParentID != -1) {
            mats[i] = animscalemult(mats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
        } else {
            mats[i] = animscalemult(*root, *mesh->m_MeshMatrix.m_pMatrix, scale);
        }
    }
}
#endif

INCLUDE_ASM("object/instancenode", getBoundBoxInfo__C13cInstanceNodeR9tBoundBoxRf);
#ifdef SKIP_ASM
// Gives the instance's bounding box, and the distance from its position to the furthest corner of that box.
void cInstanceNode::getBoundBoxInfo(tBoundBox& box, float& radius) const
{
    {
        t4Vector point;
        point.x = Instance->m_fvMin.x;
        point.y = Instance->m_fvMin.y;
        point.z = Instance->m_fvMin.z;
        point.w = 1.0f;
        box.MinPoint = point;
        point.x = Instance->m_fvMax.x;
        point.y = Instance->m_fvMax.y;
        point.z = Instance->m_fvMax.z;
        box.MaxPoint = point;
    }
    float maxDistSq = 0.0f;
    const t4Vector& min = box.MinPoint;
    const t4Vector& max = box.MaxPoint;
    const t4Vector& position = Instance->m_fmTransform.getOffset();
    for (int i = 0; i < 8; i++) {
        float x = (i & 1) ? min.x : max.x;
        float y = (i & 2) ? min.y : max.y;
        float z = (i & 4) ? min.z : max.z;
        t4Vector corner;
        corner.x = x;
        corner.y = y;
        corner.z = z;
        corner.w = 1.0f;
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
    tModelRecord* model = instance->m_pModel;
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
cDeadNode::cDeadNode(tInstanceRecord* instance) : cInstanceNode(8, ATYPE_DEAD, instance)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __13cDeadFadeNodeiP15tInstanceRecordP17tMakeDeadFadeDataP13cInstanceNode);
#ifdef SKIP_ASM
// Takes over a dying instance: keeps the old node's mesh matrices (or builds them from the instance's model) so
// the instance can fade and sink from where it was, then deletes the old node.
cDeadFadeNode::cDeadFadeNode(const int id, tInstanceRecord* instance, tMakeDeadFadeData* data, cInstanceNode* oldNode)
    : cInstanceNode(id, static_cast<tObjNodeType>(0x16), instance)
{
    Data = *reinterpret_cast<tMakeDeadData*>(data); // the first 0xC bytes of the fade data
    FadeRate = cObjectInterface::getUpdateTime() / data->FadeTime;
    DistRate = data->ZVel * cObjectInterface::getUpdateTime();
    Fade = 1.0f;
    Dist = 0.0f;
    tModelRecord* model = Instance->m_pModel;
    AnimMats = new ("DeadFadeAnimMats", 0x20000000, 0) t4Matrix[model->m_iNumMeshes];
    if (oldNode && oldNode->hasAnimMats()) {
        MEM_copy(AnimMats, oldNode->getAnimMats(), model->m_iNumMeshes * sizeof(t4Matrix));
    } else {
        const t4Matrix* root = &Instance->m_fmTransform;
        if (oldNode) {
            root = oldNode->getRootTransform();
        }
        float s = Instance->m_fScale;
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        t4Vector scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        scale.w = 1.0f;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->m_iParentID != -1) {
                AnimMats[i] = animscalemult(AnimMats[mesh->m_iParentID], *mesh->m_MeshMatrix.m_pMatrix, scale);
            } else {
                AnimMats[i] = animscalemult(*root, *mesh->m_MeshMatrix.m_pMatrix, scale);
            }
        }
    }
    if (oldNode) {
        delete oldNode;
    }
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __13cDeadFadeNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cDeadFadeNode::cDeadFadeNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    Data.InstId.m_ID = 0xFFFFFFFF;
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
// 92.48%: the vtable-pointer pattern around GetNetMatrix (see docs/problematic_functions.md).
// Draws the dead instance, sunk by Dist and with the Fade alpha, unless its box is off screen.
void cDeadFadeNode::render()
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    cGraphicsMan* graphics = cGraphicsMan::TheGraphicsMan;
    {
        t4Vector box[2];
        box[0].x = Instance->m_fvMin.x;
        box[0].y = Instance->m_fvMin.y;
        box[0].z = Instance->m_fvMin.z;
        box[0].w = 1.0f;
        box[1].x = Instance->m_fvMax.x;
        box[1].y = Instance->m_fvMax.y;
        box[1].z = Instance->m_fvMax.z;
        box[1].w = 1.0f;
        if (graphics->ClipBoundBox(box[0], box[1], graphics->GetNetMatrix()) == 1) {
            return;
        }
    }
    t4Matrix transform;
    transform.setIdentity();
    transform.setOffset(t4Vector(0.0f, 0.0f, -Dist, 1.0f));
    graphics->RenderModel(Instance, reinterpret_cast<tMaterialBlockRecord*>(Instance->m_MaterialBlock), transform,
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
cHideNode::cHideNode(tInstanceRecord* instance) : cInstanceNode(1, ATYPE_HIDE, instance)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __9cHideNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cHideNode::cHideNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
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
cRestoreNode::cRestoreNode(tInstanceRecord* instance) : cInstanceNode(1, ATYPE_RESTORE, instance)
{
    Instance->m_iFlags &= ~0x60u;
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/instancenode", __12cRestoreNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cRestoreNode::cRestoreNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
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
    instance->m_RID.m_Section = InstanceSectionId;
    int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
    instance->m_RID.m_ID = instance->m_RID.m_Section | (index << 8);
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
        if (reinterpret_cast<tInstanceManRecord*>(node) - Instances == id.m_Index) {
            *link = node->Next;

            tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
            instance->m_RID.m_Section = InstanceSectionId;
            int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
            instance->m_RID.m_ID = instance->m_RID.m_Section | (index << 8);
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
void cInstanceMan::freeInstance(tInstanceRecord* instance)
{
    tInstanceList* node = reinterpret_cast<tInstanceList*>(instance);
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

INCLUDE_ASM("object/instancenode", func_003512C0__12cInstanceManG11tResourceID);
#ifdef SKIP_ASM
// Takes the record at the ID's index when the ID belongs to this manager's section; no free-list check.
tInstanceRecord* cInstanceMan::func_003512C0(tResourceID id)
{
    if (id.m_Section == InstanceSectionId) {
        tInstanceList* node = reinterpret_cast<tInstanceList*>(&Instances[id.m_Index]);
        tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
        instance->m_RID.m_Section = InstanceSectionId;
        int index = reinterpret_cast<tInstanceManRecord*>(instance) - Instances;
        instance->m_RID.m_ID = instance->m_RID.m_Section | (index << 8);
        instance->m_iFlags |= 0x2000;
        return instance;
    }
    return 0;
}
#endif

