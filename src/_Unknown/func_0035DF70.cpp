#include "common.h"
#include "object/rollermodifier.h"
#include "util/objectinterface.h"
#include "world/world.h"
#include "world/chunkresolve.h"

INCLUDE_ASM("_Unknown/func_0035DF70", __15cRollerModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Rebuilds a roller from a replay frame: the rigid body, the node state and the instance, then the instance
// mesh sphere tree and the body values taken from it (PSP build).
cRollerModifier::cRollerModifier(cBxReplayFrame* frame)
{
    cRigidBody::readFromReplayFrame(frame);
    cRollerNodeState* state = this;
    frame->read(reinterpret_cast<char*>(state), sizeof(cRollerNodeState));
    m_pInstance = frame->readReplayInstance();
    SphTree = *cObjectInterface::getWorld()->getSphereTreeInfo(m_pInstance)->getMeshTree(0);
    COMOffset = t4Vector(SphTree.treeInfo->centerOfMass, 0.0f);
    __builtin_memcpy(InvBodyMOI, SphTree.treeInfo->invMomentOfInertia, sizeof(InvBodyMOI));
    // t3mat::operator*=(0.5f) on the PSP
    InvBodyMOI[0] *= 0.5f;
    InvBodyMOI[1] *= 0.5f;
    InvBodyMOI[2] *= 0.5f;
    InvBodyMOI[3] *= 0.5f;
    InvBodyMOI[4] *= 0.5f;
    InvBodyMOI[5] *= 0.5f;
    InvBodyMOI[6] *= 0.5f;
    InvBodyMOI[7] *= 0.5f;
    InvBodyMOI[8] *= 0.5f;
    getBodyPose().matrix(Transform);
    SphTree.TransformAbs(Transform, 1.0f);
    updateMOI();
    updateImplicit();
}
#endif
