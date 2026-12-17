#ifndef INTERSECT_WORLDSPHERE_H
#define INTERSECT_WORLDSPHERE_H

#include "common.h"
#include "intersect/worldinttypes.h"

// A sphere test against the world (names and layout from the PSP build). Size 0xA0.
class cWorldSphere : public cWorldIntersectType {
public:
    cWorldSphere(const t4Vector& acen, float arad, bool isLow);

    virtual void Transform(const t4Matrix& mat, float scale);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                          t4Vector& ipos, t4Vector& inorm, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                t4Vector& ipos, t4Vector& inorm, float& param) const;
    virtual int IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const;
    virtual int IsBoxInt(const t3Vector& bMin, const t3Vector& num, tIntersectInfo* ti, int num) const;
    virtual bool IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const;

    // Whether the sphere reaches the plane through point with this normal; dist is the centre's distance from it.
    bool isIntersectingPlane(const t4Vector& pNorm, const t4Vector& pPoint, float& dist) const;
    bool edgeSphereCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c) const;

    /* 0x60 */ t4Vector cen;
    /* 0x70 */ float rad;
    /* 0x80 */ t4Vector origCen;
    /* 0x90 */ float origRad;
};

// Unnamed (see docs/unnamed_symbols.md): minus the dot product of the two vectors (the plane offset).
float planeDistance(const t4Vector& norm, const t4Vector& point);

// Unnamed (see docs/unnamed_symbols.md): the point of the segment a-b closest to p.
t4Vector closestPointOnLine(const t4Vector& lPoint1, const t4Vector& lPoint2, const t4Vector& testPoint);

#endif /* INTERSECT_WORLDSPHERE_H */
