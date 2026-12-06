#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"
#include "vector.h"
#include "object/transformmodifier.h"
#include "animation/animmodel.h"
#include "bx/replayframe.h"
#include "intersect/tree.h"
#include "intersect/worldinttypes.h"

class tInstanceRecord;
struct tCollideInfo;
struct tIntersectInfo;
struct tAddRollerData;

// PSP names. Size 0x28.
struct cRollerNodeState {
    /* 0x00 */ float mKineticEnergy;
    /* 0x04 */ float mMass;
    /* 0x08 */ float mElast;
    /* 0x0C */ float ViscousDrag;
    /* 0x10 */ float ContactElastic;
    /* 0x14 */ float ContactFriction;
    /* 0x18 */ float StopContactSpeed;
    /* 0x1C */ float Life;
    /* 0x20 */ float Radius;
    /* 0x24 */ float HitFrequency;
};

// A 3x3 matrix (PSP t3Matrix / t3mat). Size 0x24.
struct t3Matrix {
    float* operator[](int row) { return m[row]; }
    const float* operator[](int row) const { return m[row]; }
    // The matrix times the x, y and z of v; w is passed through (PSP: t3mat::operator*(const t4vect&)).
    t4Vector operator*(const t4Vector& v) const
    {
        t4Vector r;
        r.x = m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z;
        r.y = m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z;
        r.z = m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z;
        r.w = v.w;
        return r;
    }
    t3Matrix operator*(float scale) const
    {
        t3Matrix r;
        r.m[0][0] = m[0][0] * scale;
        r.m[0][1] = m[0][1] * scale;
        r.m[0][2] = m[0][2] * scale;
        r.m[1][0] = m[1][0] * scale;
        r.m[1][1] = m[1][1] * scale;
        r.m[1][2] = m[1][2] * scale;
        r.m[2][0] = m[2][0] * scale;
        r.m[2][1] = m[2][1] * scale;
        r.m[2][2] = m[2][2] * scale;
        return r;
    }
    // Replaces the matrix with its inverse: the adjugate over the determinant (PSP name).
    void invert()
    {
        t3Matrix adj;
        adj.m[0][0] = m[1][1] * m[2][2] - m[1][2] * m[2][1];
        adj.m[0][1] = m[2][1] * m[0][2] - m[2][2] * m[0][1];
        adj.m[0][2] = m[0][1] * m[1][2] - m[0][2] * m[1][1];
        adj.m[1][0] = m[2][0] * m[1][2] - m[2][2] * m[1][0];
        adj.m[1][1] = m[0][0] * m[2][2] - m[0][2] * m[2][0];
        adj.m[1][2] = m[1][0] * m[0][2] - m[1][2] * m[0][0];
        adj.m[2][0] = m[1][0] * m[2][1] - m[1][1] * m[2][0];
        adj.m[2][1] = m[2][0] * m[0][1] - m[2][1] * m[0][0];
        adj.m[2][2] = m[0][0] * m[1][1] - m[0][1] * m[1][0];
        float det = m[0][0] * adj.m[0][0] + m[1][0] * adj.m[0][1] + m[2][0] * adj.m[0][2];
        det = 1.0f / det;
        *this = adj * det;
    }

    float m[3][3];
};

// PSP names. Size 0x50.
struct cRigidBodyState {
    /* 0x00 */ tPose Pose;
    /* 0x20 */ t4Vector P;
    /* 0x30 */ t4Vector L;
    /* 0x40 */ float InvM;
};

// Only the members used by decompiled code are declared. Size 0xA0.
class cRigidBody : public cRigidBodyState {
public:
    cRigidBody(); // out of line and empty on the PS2
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);
    void updateImplicit(); // PSP name
    // Moves the body on by dt: position and rotation by the velocities, momentum and angular momentum by the force
    // and torque (PSP name).
    void stepMotion(float dt, const t4Vector& force, const t4Vector& torque);
    void setW(const t4Vector& w); // PSP name
    // Bounces the body off a surface at pos with the given normal (PSP name).
    void rigidImpact(const t4Vector& pos, const t4Vector& normal, float elastic, float friction);
    void applyImpulse(const t4Vector& pos, const t4Vector& impulse); // PSP name

    // PSP names; inline on the PS2.
    const t4Vector& getL() const { return L; }
    const t4Vector& getV() const { return V; }
    void setL(const t4Vector& l)
    {
        L = l;
        const t4Vector& v = L; // W = InvMOI * L (PSP: t3mat::operator*(const t4vect&))
        t4Vector w;
        w = t4Vector(InvMOI[0][0] * v.x + InvMOI[1][0] * v.y + InvMOI[2][0] * v.z,
                     InvMOI[0][1] * v.x + InvMOI[1][1] * v.y + InvMOI[2][1] * v.z,
                     InvMOI[0][2] * v.x + InvMOI[1][2] * v.y + InvMOI[2][2] * v.z, v.w);
        W = w;
    }
    void setV(const t4Vector& v)
    {
        P = v / InvM;
        V = v;
    }
    float getKineticEnergy() const { return V * P + W * L; }
    // The velocity of the body's point at p.
    t4Vector pointVelocity(const t4Vector& p) const { return V + W % (p - Pose.P); }

    /* 0x50 */ t3Matrix InvMOI; // PSP name
    /* 0x74 */ char Unknown74[0xC];
    /* 0x80 */ t4Vector V;
    /* 0x90 */ t4Vector W;
};

// Derives from cTransformModifier (0x0), cRollerNodeState (0x4) and cRigidBody (0x30). Size 0x2D0.
class cRollerModifier : public cTransformModifier, public cRollerNodeState, public cRigidBody {
public:
    cRollerModifier(const tAddRollerData& data, const tIntersectInfo* intersect, const tCollideInfo* collide);
    cRollerModifier(class cBxReplayFrame* frame);
    ~cRollerModifier();
    void collide(const tCollideInfo* info, const tIntersectInfo* intersect);
    void collide(); // PSP name: keeps the roller out of the terrain
    void Collision(const tCollideInfo* info, const tIntersectInfo* intersect);
    void updateRootTransform();
    bool shouldRebound();
    bool isComplete();
    bool runCollide(int);
    void setBoundBox(const tBoundBox& box);
    const tBoundBox* getBoundBox() const;
    float getRadius() const;
    void setRadius(float radius);
    const t4Matrix* getRootTransform();
    const t4Matrix* getRootTransform(tInstanceRecord*);
    int getTransformType() const;
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    // Moves the body and its sphere tree by offset (PSP name).
    void translateMe(const t4Vector& offset);
    tPose getBodyPose() const; // PSP name
    void updateMOI();          // PSP name

    /* 0x0D0 */ tInstanceRecord* m_pInstance;
    /* 0x0D4 */ char Unknown0D4[0xC];
    /* 0x0E0 */ bxSphereTree SphTree; // PSP name
    /* 0x220 */ tBoundBox boundbox;
    /* 0x240 */ t4Matrix Transform;
    /* 0x280 */ float InvBodyMOI[9]; // PSP: a t3Matrix (not declared yet)
    /* 0x2A4 */ char Unknown2A4[0xC];
    /* 0x2B0 */ t4Vector COMOffset;  // PSP name
    /* 0x2C0 */ tIntHint RollerHint; // PSP name
};

#endif /* OBJECT_ROLLERMODIFIER_H */
