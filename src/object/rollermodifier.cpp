#include "common.h"
#include "object/rollermodifier.h"
#include "util/objectinterface.h"
#include "world/world.h"
#include "world/chunkresolve.h"
#include "intersect/worldsphtree.h"
#include "intersect/intersectinfo.h"
#include "intersect/bxnash.h"

INCLUDE_ASM("object/rollermodifier", __10cRigidBody);
#ifdef SKIP_ASM
cRigidBody::cRigidBody()
{
}
#endif

INCLUDE_ASM("object/rollermodifier", setW__10cRigidBodyRC8t4Vector);

INCLUDE_ASM("object/rollermodifier", updateImplicit__10cRigidBody);
#ifdef SKIP_ASM
// The velocities from the momenta: V = P / M and W = InvMOI * L.
void cRigidBody::updateImplicit()
{
    V = P * InvM;
    t4Vector w;
    w = t4Vector(InvMOI[0][0] * L.x + InvMOI[1][0] * L.y + InvMOI[2][0] * L.z,
                 InvMOI[0][1] * L.x + InvMOI[1][1] * L.y + InvMOI[2][1] * L.z,
                 InvMOI[0][2] * L.x + InvMOI[1][2] * L.y + InvMOI[2][2] * L.z, L.w);
    W = w;
}
#endif

INCLUDE_ASM("object/rollermodifier", stepMotion__10cRigidBodyfRC8t4VectorT2);
#ifdef SKIP_ASM
void cRigidBody::stepMotion(float dt, const t4Vector& force, const t4Vector& torque)
{
    Pose.P += V * dt;
    {
        t4Vector step = reinterpret_cast<const tquat&>(Pose.Q).deriv(W) * dt;
        t4Vector& q = Pose.Q; // tquat::operator+= in the PSP build
        q.x += step.x;
        q.y += step.y;
        q.z += step.z;
        q.w += step.w;
    }
    reinterpret_cast<tquat&>(Pose.Q).normalize();
    P += force * dt;
    L += torque * dt;
}
#endif

INCLUDE_ASM("object/rollermodifier", rigidImpact__10cRigidBodyRC8t4VectorT1ff);

INCLUDE_ASM("object/rollermodifier", applyImpulse__10cRigidBodyRC8t4VectorT1);

INCLUDE_ASM("object/rollermodifier", writeToReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::writeToReplayFrame(cBxReplayFrame* data)
{
    const cRigidBodyState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRigidBodyState));
}
#endif

INCLUDE_ASM("object/rollermodifier", readFromReplayFrame__10cRigidBodyP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRigidBody::readFromReplayFrame(cBxReplayFrame* data)
{
    cRigidBodyState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cRigidBodyState));
}
#endif

INCLUDE_ASM("object/rollermodifier", __15cRollerModifierRC14tAddRollerDataPC14tIntersectInfoPC12tCollideInfo);

INCLUDE_ASM("object/rollermodifier", Collision__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo);

INCLUDE_ASM("object/rollermodifier", __15cRollerModifierP14cBxReplayFrame);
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

INCLUDE_ASM("object/rollermodifier", writeToReplayFrame__15cRollerModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cRigidBody::writeToReplayFrame(data);
    const cRollerNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    data->writeReplayInstance(m_pInstance);
}
#endif

INCLUDE_ASM("object/rollermodifier", updateMOI__15cRollerModifier);

INCLUDE_ASM("object/rollermodifier", getBodyPose__C15cRollerModifier);
#ifdef SKIP_ASM
// The body's pose moved back by the rotated centre-of-mass offset.
tPose cRollerModifier::getBodyPose() const
{
    tPose pose = Pose;
    pose.translate(-static_cast<const tquat&>(Pose.Q).xform(COMOffset));
    return pose;
}
#endif

INCLUDE_ASM("object/rollermodifier", update__15cRollerModifier);

INCLUDE_ASM("object/rollermodifier", updateRootTransform__15cRollerModifier);
#ifdef SKIP_ASM
void cRollerModifier::updateRootTransform() {}
#endif

INCLUDE_ASM("object/rollermodifier", translateMe__15cRollerModifierRC8t4Vector);
#ifdef SKIP_ASM
void cRollerModifier::translateMe(const t4Vector& offset)
{
    Pose.P += offset;
    SphTree.MoveOffset(offset);
}
#endif

INCLUDE_ASM("object/rollermodifier", collide__15cRollerModifier);
#ifdef SKIP_ASM
// Pushes the roller out of the terrain it overlaps, damps it and bounces it off the surface.
void cRollerModifier::collide()
{
    tIntersectInfo ii;
    cWorldSphTree w(&SphTree, true);
    float overlap = cObjectInterface::getNash()->terrainIntersect(w, ii, &RollerHint) - SphTree.GetResolution();
    if (overlap > 0.0f) {
        t4Vector offset = (overlap + 2.0f) * ii.Inorm;
        translateMe(offset);

        const float kContactDampFactor = 0.975f;
        setL(kContactDampFactor * getL());
        setV(kContactDampFactor * getV());

        t4Vector v = pointVelocity(ii.Ipos);
        float vn = v * ii.Inorm;
        if (vn < 0.0f) {
            float speed = ~getV();
            float elastic = ContactElastic;
            float friction = ContactFriction;
            if (speed < StopContactSpeed) {
                elastic = 0.0f;
            }
            rigidImpact(ii.Ipos, ii.Inorm, elastic, friction);
            HitFrequency += 1.0f / 60.0f;
            if (Life > 5.0f) {
                Life = 10.0f;
            }
        }
    }
}
#endif

INCLUDE_RODATA("object/rollermodifier", D_0048F080);

