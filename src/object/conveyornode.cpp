#include "common.h"
#include "bx/replayframe.h"
#include "wscript/wscriptargs.h"
#include "object/conveyornode.h"
#include "render/graphicsman.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "world/chunkresolve.h"
#include "intersect/intersectinfo.h"
#include "eamath.h"

INCLUDE_ASM("object/conveyornode", __13cConveyorNodeiP15tInstanceRecordP17tMakeConveyorData);
#ifdef SKIP_ASM
cConveyorNode::cConveyorNode(const int id, tInstanceRecord* instance, tMakeConveyorData* data)
    : cInstanceNode(id, ATYPE_CONVEYOR, instance)
{
    Vel = data->Vel;
    UVScroll = t2Vector(data->UScroll, data->VScroll);
    UV.x = 0.0f;
    UV.y = 0.0f;
    for (int i = 0; i < 8; i++) {
        Rotate[i] = (&data->Rotate0)[i];
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/conveyornode", __13cConveyorNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cConveyorNode::cConveyorNode(const int id, cBxReplayFrame* data)
    : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cConveyorNodeState*>(this)), sizeof(cConveyorNodeState));
}
#endif

INCLUDE_ASM("object/conveyornode", updateIntersectInfo__13cConveyorNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// Adds the belt's motion at the hit to the hit information: a rotating mesh spins about the hit normal at Vel over
// the arm's length; a straight one moves at Vel across its y axis.
void cConveyorNode::updateIntersectInfo(tIntersectInfo& info)
{
    if (info.Mesh >= 0) {
        const t4Matrix* root = getRootTransform();
        tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(Instance->m_pModel->m_MeshHeirarchy);
        t4Matrix transform = *meshes[info.Mesh].m_MeshMatrix.m_pMatrix;
        for (int parent = meshes[info.Mesh].m_iParentID; parent != -1; parent = meshes[parent].m_iParentID) {
            transform = transform * *meshes[parent].m_MeshMatrix.m_pMatrix;
        }
        transform = transform * *root;
        if (Rotate[info.Mesh]) {
            t4Vector arm = info.Ipos - transform.getOffset();
            t4Vector angVel = info.Inorm * (Vel / ~arm);
            info.Ivel += arm % angVel;
            info.Iangvel += angVel;
        } else {
            t4Vector dir = !(transform * t4Vector::YAxis);
            info.Ivel += (dir % info.Inorm) * Vel;
        }
    }
}
#endif

INCLUDE_ASM("object/conveyornode", update__13cConveyorNode);
#ifdef SKIP_ASM
// Scrolls the belt texture, keeping each coordinate within -1 to 1.
void cConveyorNode::update()
{
    UV += UVScroll;
    if (UV.x > 1.0f) {
        UV.x -= 1.0f;
    } else if (UV.x < -1.0f) {
        UV.x += 1.0f;
    }
    if (UV.y > 1.0f) {
        UV.y -= 1.0f;
    } else if (UV.y < -1.0f) {
        UV.y += 1.0f;
    }
}
#endif

INCLUDE_ASM("object/conveyornode", render__13cConveyorNode);
#ifdef SKIP_ASM
// Draws the belt with its texture offset by the scroll, unless its box is off screen.
void cConveyorNode::render()
{
    if (!cWorld::getTheWorld()->isValid(Instance)) {
        return;
    }
    cGraphicsMan* graphics = D_004A5B80;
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
    t4Matrix textureMat;
    textureMat.setIdentity();
    textureMat.Unknown00[3][0] = UV.x;
    textureMat.Unknown00[3][1] = UV.y;
    graphics->RenderModel(Instance, 0, &textureMat, 2);
}
#endif

INCLUDE_ASM("object/conveyornode", writeToReplayFrame__13cConveyorNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cConveyorNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cConveyorNodeState*>(this)), sizeof(cConveyorNodeState));
}
#endif

