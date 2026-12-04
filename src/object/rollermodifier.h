#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"
#include "vector.h"
#include "object/transformmodifier.h"
#include "animation/animmodel.h"
#include "bx/replayframe.h"
#include "intersect/tree.h"

class tInstanceRecord;
struct tCollideInfo;
struct tIntersectInfo;
struct tAddRollerData;

// PSP names. Size 0x28.
struct cRollerNodeState {
    /* 0x00 */ char Unknown00[0x1C]; // PSP: kinetic energy, mass, elasticity, drag and contact values
    /* 0x1C */ float Life;
    /* 0x20 */ float Radius;
    /* 0x24 */ float HitFrequency;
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

    /* 0x50 */ float InvMOI[3][3]; // PSP: a t3Matrix (not declared yet)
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
    /* 0x2C0 */ char Unknown2C0[0x10]; // PSP: tIntHint RollerHint
};

#endif /* OBJECT_ROLLERMODIFIER_H */
