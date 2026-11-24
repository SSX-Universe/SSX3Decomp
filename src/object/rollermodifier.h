#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"
#include "vector.h"

class tInstanceRecord;
struct tCollideInfo;
struct tIntersectInfo;

// The PSP build derives cRollerModifier from cTransformModifier (0x0), cRollerNodeState (0x4) and
// cRigidBody (0x30); the bases aren't declared yet, so their members are padding here. Size 0x2D0.
class cRollerModifier {
public:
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

    /* 0x000 */ char Unknown000[0x20];
    /* 0x020 */ float Life;             // cRollerNodeState::Life
    /* 0x024 */ float Radius;           // cRollerNodeState::Radius (cRollerNodeState is at 0x4)
    /* 0x028 */ char Unknown028[0x1F8]; // rest of cRollerNodeState, cRigidBody, m_pInstance (0xD0), SphTree (0xE0)
    /* 0x220 */ tBoundBox boundbox;
    /* 0x240 */ t4Matrix Transform;
};

#endif /* OBJECT_ROLLERMODIFIER_H */
