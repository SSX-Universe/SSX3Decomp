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
cConveyorNode::cConveyorNode(const int bucket, tInstanceRecord* pInst, tMakeConveyorData* tdata)
    : cInstanceNode(bucket, ATYPE_CONVEYOR, pInst)
{
    Vel = tdata->Vel;
    UVScroll = t2Vector(tdata->UScroll, tdata->VScroll);
    UV.Vector.X = 0.0f;
    UV.Vector.Y = 0.0f;
    for (int i = 0; i < 8; i++) {
        Rotate[i] = (&tdata->Rotate0)[i];
    }
    Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
}
#endif

INCLUDE_ASM("object/conveyornode", __13cConveyorNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cConveyorNode::cConveyorNode(const int bucket, cBxReplayFrame* data)
    : cInstanceNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cConveyorNodeState*>(this)), sizeof(cConveyorNodeState));
}
#endif

INCLUDE_ASM("object/conveyornode", updateIntersectInfo__13cConveyorNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// Adds the belt's motion at the hit to the hit information: a rotating mesh spins about the hit normal at Vel over
// the arm's length; a straight one moves at Vel across its y axis.
void cConveyorNode::updateIntersectInfo(tIntersectInfo& intInfo)
{
    if (intInfo.Mesh >= 0) {
        const t4Matrix* root = getRootTransform();
        tMeshHeirarchyRecord* meshes = reinterpret_cast<tMeshHeirarchyRecord*>(Instance->m_Model.m_pModel->m_MeshHeirarchy);
        t4Matrix transform = *meshes[intInfo.Mesh].m_MeshMatrix.m_pMatrix;
        for (int parent = meshes[intInfo.Mesh].m_iParentID; parent != -1; parent = meshes[parent].m_iParentID) {
            transform = transform * *meshes[parent].m_MeshMatrix.m_pMatrix;
        }
        transform = transform * *root;
        if (Rotate[intInfo.Mesh]) {
            t4Vector arm = intInfo.Ipos - transform.getOffset();
            t4Vector angVel = intInfo.Inorm * (Vel / ~arm);
            intInfo.Ivel += arm % angVel;
            intInfo.Iangvel += angVel;
        } else {
            t4Vector dir = !(transform * t4Vector::YAxis);
            intInfo.Ivel += (dir % intInfo.Inorm) * Vel;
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
    if (UV.Vector.X > 1.0f) {
        UV.Vector.X -= 1.0f;
    } else if (UV.Vector.X < -1.0f) {
        UV.Vector.X += 1.0f;
    }
    if (UV.Vector.Y > 1.0f) {
        UV.Vector.Y -= 1.0f;
    } else if (UV.Vector.Y < -1.0f) {
        UV.Vector.Y += 1.0f;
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
    cGraphicsMan* grMan = GrMan;
    if (grMan->ClipBoundBox(t4Vector(Instance->m_fvMin, 1.0f), t4Vector(Instance->m_fvMax, 1.0f),
                               grMan->GetNetMatrix()) == 1) {
        return;
    }
    t4Matrix TexMtx;
    TexMtx.setIdentity();
    TexMtx.Matrix.M[3][0] = UV.Vector.X;
    TexMtx.Matrix.M[3][1] = UV.Vector.Y;
    grMan->RenderModel(Instance, 0, &TexMtx, 2);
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

