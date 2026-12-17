#include "common.h"
#include "object/rollermodifier.h"
#include "eamath.h"
#include "wscript/wscriptargs.h"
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
#ifdef SKIP_ASM
// Sets the angular velocity and the angular momentum that gives it: L = MOI * W (PSP name).
void cRigidBody::setW(const t4Vector& w)
{
    W = w;
    t3Matrix moi = InvMOI;
    moi.invert();
    L = moi * W;
}
#endif

INCLUDE_ASM("object/rollermodifier", updateImplicit__10cRigidBody);
#ifdef SKIP_ASM
// The velocities from the momenta: V = P / M and W = InvMOI * L.
void cRigidBody::updateImplicit()
{
    V = P * InvM;
    t4Vector w;
    w = t4Vector(InvMOI[0][0] * L.Vector.X + InvMOI[1][0] * L.Vector.Y + InvMOI[2][0] * L.Vector.Z,
                 InvMOI[0][1] * L.Vector.X + InvMOI[1][1] * L.Vector.Y + InvMOI[2][1] * L.Vector.Z,
                 InvMOI[0][2] * L.Vector.X + InvMOI[1][2] * L.Vector.Y + InvMOI[2][2] * L.Vector.Z, L.Vector.W);
    W = w;
}
#endif

INCLUDE_ASM("object/rollermodifier", stepMotion__10cRigidBodyfRC8t4VectorT2);
#ifdef SKIP_ASM
void cRigidBody::stepMotion(float dt, const t4Vector& f, const t4Vector& t)
{
    Pose.P += V * dt;
    {
        t4Vector step = reinterpret_cast<const tquat&>(Pose.Q).deriv(W) * dt;
        t4Vector& q = Pose.Q; // tquat::operator+= in the PSP build
        q.Vector.X += step.Vector.X;
        q.Vector.Y += step.Vector.Y;
        q.Vector.Z += step.Vector.Z;
        q.Vector.W += step.Vector.W;
    }
    reinterpret_cast<tquat&>(Pose.Q).normalize();
    P += f * dt;
    L += t * dt;
}
#endif

INCLUDE_ASM("object/rollermodifier", rigidImpact__10cRigidBodyRC8t4VectorT1ff);
#ifdef SKIP_ASM
// Bounces the body off a surface: an impulse against the sliding at the hit point (friction), then one along the
// normal that turns the approach speed round, scaled by elastic (PSP name; the PSP asserts vn < 0).
// 98.08%, same behaviour: see docs/problematic_functions.md.
void cRigidBody::rigidImpact(const t4Vector& hitP, const t4Vector& hitN, float elastic, float friction)
{
    t4Vector r = hitP - Pose.P;
    t4Vector v = pointVelocity(hitP);
    float vn = v * hitN;
    if (friction != 0.0f) {
        t4Vector vt = v - vn * hitN;
        float lv = ~vt;
        if (lv > 0.001f) {
            t4Vector vtn = vt / lv;
            float t = vtn * ((InvMOI * (r % vtn)) % r);
            float impulse = -friction * lv / (InvM + t);
            t4Vector f = impulse * vtn;
            applyImpulse(r, f);
            v = pointVelocity(hitP);
            vn = v * hitN;
            if (vn > 0.0f) {
                return;
            }
        }
    }
    float t = hitN * ((InvMOI * (r % hitN)) % r);
    float impulse = -(elastic + 1.0f) * vn / (InvM + t);
    t4Vector force = impulse * hitN;
    applyImpulse(r, force);
}
#endif

INCLUDE_ASM("object/rollermodifier", applyImpulse__10cRigidBodyRC8t4VectorT1);
#ifdef SKIP_ASM
// Adds an impulse at pos (relative to the centre of mass) to the momentum and angular momentum, and brings the
// velocities up to date (PSP name).
void cRigidBody::applyImpulse(const t4Vector& r, const t4Vector& f)
{
    P += f;
    L += r % f;
    V = InvM * P;
    W = InvMOI * L;
}
#endif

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
#ifdef SKIP_ASM
// Turns a hit instance into a loose roller: takes over the instance and its sphere tree, sets up the rigid body
// about the tree's centre of mass, flags the instance as moving and gives it the collision's kick (PSP build).
cRollerModifier::cRollerModifier(const tAddRollerData& rdata, const tIntersectInfo* ii,
                                 const tCollideInfo* ci)
{
    Life = 0.0f;
    m_pInstance = ii->Inst;
    SphTree = *ii->SphTree;
    mMass = rdata.Mass;
    mElast = rdata.Elast;
    setM(mMass);
    COMOffset = t4Vector(SphTree.treeInfo->centerOfMass, 0.0f);
    __builtin_memcpy(&InvBodyMOI, SphTree.treeInfo->invMomentOfInertia, sizeof(InvBodyMOI));
    InvBodyMOI *= 0.5f;
    tPose pose(m_pInstance->m_fmTransform);
    pose.translate(static_cast<const tquat&>(pose.Q).xform(COMOffset));
    setPose(pose);
    getBodyPose().matrix(Transform);
    updateMOI();
    updateImplicit();
    ContactElastic = 0.1f;
    ContactFriction = 0.4f;
    StopContactSpeed = 277.77777f;
    ViscousDrag = 0.0f;
    m_pInstance->m_iFlags = (m_pInstance->m_iFlags & 0xFFFFFFDF) | 0x40;
    m_pInstance->m_iFlags = (m_pInstance->m_iFlags & 0xFFFFFFFD) | 0x4;
    m_pInstance->m_iFlags |= 0x1;
    Collision(ci, ii);
}
#endif

INCLUDE_ASM("object/rollermodifier", Collision__15cRollerModifierPC12tCollideInfoPC14tIntersectInfo);
#ifdef SKIP_ASM
// Knocks the roller away from a collision: half the hit's velocity plus an upward kick that is larger for light
// rollers, spinning about the reflected direction (PSP name).
// 88.83%, same behaviour: see docs/problematic_functions.md.
void cRollerModifier::Collision(const tCollideInfo* tc, const tIntersectInfo* ti)
{
    HitFrequency = 0.0f;
    float addZ = 5000.0f / mMass + 100.0f;
    if (addZ > 600.0f) {
        addZ = 600.0f;
    }
    setV(tc->Vel * tc->Direct / 2.0f + t4Vector(0.0f, 0.0f, addZ, 0.0f));
    setW(tc->Reflect * 10.0f);
    mKineticEnergy = getKineticEnergy();
}
#endif

INCLUDE_ASM("object/rollermodifier", __15cRollerModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Rebuilds a roller from a replay frame: the rigid body, the node state and the instance, then the instance
// mesh sphere tree and the body values taken from it (PSP build).
cRollerModifier::cRollerModifier(cBxReplayFrame* data)
{
    cRigidBody::readFromReplayFrame(data);
    cRollerNodeState* state = this;
    data->read(reinterpret_cast<char*>(state), sizeof(cRollerNodeState));
    m_pInstance = data->readReplayInstance();
    SphTree = *cObjectInterface::getWorld()->getSphereTreeInfo(m_pInstance)->getMeshTree(0);
    COMOffset = t4Vector(SphTree.treeInfo->centerOfMass, 0.0f);
    __builtin_memcpy(&InvBodyMOI, SphTree.treeInfo->invMomentOfInertia, sizeof(InvBodyMOI));
    InvBodyMOI *= 0.5f;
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
#ifdef SKIP_ASM
// The inverse moment of inertia in world space: the body's, turned by the pose's rotation (PSP name).
void cRollerModifier::updateMOI()
{
    t4Matrix R4;
    static_cast<const tquat&>(getPose().Q).matrix(R4);
    t3Matrix R;
    t3Matrix Rt;
    R = Rt = R4.as3Matrix();
    Rt.transpose();
    setInvMOI(R * InvBodyMOI * Rt);
}
#endif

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
#ifdef SKIP_ASM
// One tick of a loose roller. It tumbles under gravity and drag until its smoothed energy runs low or it is ten
// seconds old, then lies still; from sixteen seconds on it sinks into the ground (PSP name).
void cRollerModifier::update()
{
    Life += 1.0f / 60.0f;
    if (Life >= 11.0f) {
        if (Life >= 16.0f) {
            translateMe(t4Vector(0.0f, 0.0f, -10.0f, 0.0f));
            getBodyPose().matrix(Transform);
            SphTree.TransformAbs(Transform, 1.0f);
        }
        return;
    }
    mKineticEnergy = mKineticEnergy * 0.95f + getKineticEnergy() * 0.05f / getM();
    if (mKineticEnergy < 10000.0f || Life >= 10.0f) {
        Life = 11.0f;
        setP(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        setL(t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
        return;
    }
    const float kGravity = -980.0f;
    float kHitDecay = 1.0f / 6.0f; // not const: retail loads the 1.0f here
    HitFrequency *= 1.0f - kHitDecay;
    float drag = bracket(0.0f, HitFrequency * 10.0f, 2.0f) * (Life * 2.0f + 1.0f);
    t4Vector f = t4Vector(0.0f, 0.0f, kGravity / getInvM(), 0.0f) - drag * getP();
    t4Vector t = t4Vector(0.0f, 0.0f, 0.0f, 0.0f) - drag * getL();
    stepMotion(1.0f / 60.0f, f, t);
    updateMOI();
    updateImplicit();
    getBodyPose().matrix(Transform);
    SphTree.TransformAbs(Transform, 1.0f);
    collide();
    getBodyPose().matrix(Transform);
}
#endif

INCLUDE_ASM("object/rollermodifier", updateRootTransform__15cRollerModifier);
#ifdef SKIP_ASM
void cRollerModifier::updateRootTransform() {}
#endif

INCLUDE_ASM("object/rollermodifier", translateMe__15cRollerModifierRC8t4Vector);
#ifdef SKIP_ASM
void cRollerModifier::translateMe(const t4Vector& off)
{
    Pose.P += off;
    SphTree.MoveOffset(off);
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

INCLUDE_RODATA("object/rollermodifier", _vt$14cAnimDeltaNode);

INCLUDE_RODATA("object/rollermodifier", _vt$14cAnimComboNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cRailManNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cParticleNode);

INCLUDE_RODATA("object/rollermodifier", _vt$7cSkyBox);

INCLUDE_RODATA("object/rollermodifier", _vt$15cRollerModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$20cMultiSplineModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$15cSplineModifier);

INCLUDE_RODATA("object/rollermodifier", D_0048F338);

INCLUDE_RODATA("object/rollermodifier", _vt$15cMagnetModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$15cParentModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$17cPositionModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$13cMeshAnimNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cFloatingNode);

INCLUDE_RODATA("object/rollermodifier", _vt$10cFenceNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cFlagManager);

INCLUDE_RODATA("object/rollermodifier", _vt$8cFlagSet);

INCLUDE_RODATA("object/rollermodifier", _vt$9cFlagNode);

INCLUDE_RODATA("object/rollermodifier", _vt$15cSpringRailNode);

INCLUDE_RODATA("object/rollermodifier", _vt$14cFloatRailNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cFlexRailNode);

INCLUDE_RODATA("object/rollermodifier", _vt$15cFlexBridgeNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cCounterNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cConveyorNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cDebounceNode);

INCLUDE_RODATA("object/rollermodifier", D_00490898);

INCLUDE_RODATA("object/rollermodifier", _vt$15cAnimTeeterNode);

INCLUDE_RODATA("object/rollermodifier", D_00490AB0);

INCLUDE_RODATA("object/rollermodifier", _vt$14cMeshAnimFrame);

INCLUDE_RODATA("object/rollermodifier", _vt$10cAnimFrame);

INCLUDE_RODATA("object/rollermodifier", _vt$15cAnimObjectNode);

INCLUDE_RODATA("object/rollermodifier", _vt$9cAnimNode);

INCLUDE_RODATA("object/rollermodifier", _vt$11cObjectNode);

INCLUDE_RODATA("object/rollermodifier", _vt$9cMoveNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cRailModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$9cRailLink);

INCLUDE_RODATA("object/rollermodifier", _vt$13cHaloModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$24cDynamicParticleModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$17cParticleModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$15cEffectModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$11cEffectLink);

INCLUDE_RODATA("object/rollermodifier", _vt$15cDynamicEmitter);

INCLUDE_RODATA("object/rollermodifier", _vt$16cPhysicsModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$18cTransformModifier);

INCLUDE_RODATA("object/rollermodifier", _vt$10cBoostNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cRestoreNode);

INCLUDE_RODATA("object/rollermodifier", _vt$9cHideNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cDeadFadeNode);

INCLUDE_RODATA("object/rollermodifier", _vt$9cDeadNode);

INCLUDE_RODATA("object/rollermodifier", _vt$13cInstanceNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cSortObjNode);

INCLUDE_RODATA("object/rollermodifier", _vt$12cTypeObjNode);

INCLUDE_RODATA("object/rollermodifier", _vt$8cObjNode);

INCLUDE_RODATA("object/rollermodifier", D_00491FA0);

