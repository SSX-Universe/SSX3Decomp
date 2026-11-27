#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"
#include "vector.h"
#include "object/transformmodifier.h"

class tInstanceRecord;
struct tCollideInfo;
struct tIntersectInfo;
struct tAddRollerData;

// The PSP build derives cRollerModifier from cTransformModifier (0x0), cRollerNodeState (0x4) and
// cRigidBody (0x30); only cTransformModifier is declared, the others are padding here. Size 0x2D0.
class cRollerModifier : public cTransformModifier {
public:
    cRollerModifier(const tAddRollerData& data, const tIntersectInfo* intersect, const tCollideInfo* collide);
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

    /* 0x004 */ char Unknown004[0x1C];
    /* 0x020 */ float Life;             // cRollerNodeState::Life
    /* 0x024 */ float Radius;           // cRollerNodeState::Radius (cRollerNodeState is at 0x4)
    /* 0x028 */ char Unknown028[0x1F8]; // rest of cRollerNodeState, cRigidBody, m_pInstance (0xD0), SphTree (0xE0)
    /* 0x220 */ tBoundBox boundbox;
    /* 0x240 */ t4Matrix Transform;
    /* 0x280 */ char Unknown280[0x50];
};

#endif /* OBJECT_ROLLERMODIFIER_H */
