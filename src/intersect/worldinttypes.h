#ifndef INTERSECT_WORLDINTTYPES_H
#define INTERSECT_WORLDINTTYPES_H

#include "common.h"
#include "vector.h"
struct tIntHint;
struct tAIFwdDiff;
struct tPatchRecord;

struct t4Matrix;

enum tIntPrecision {
    kIntPrecision_Low = 0,
    kIntPrecision_Med = 1,
    kIntPrecision_High = 2,
};

// The base of a world object's intersection shape (names from the PSP build). Size 0x60. Only the members
// used by decompiled code are declared.
struct tIntersectInfo;

class cWorldIntersectType {
public:
    // PSP name and signature.
    bool IsPatchInt(const tPatchRecord* patch, tAIFwdDiff* diff, t4Vector& point, t4Vector& normal, float& dist,
                    t2Vector& uv, tIntHint* hint);
    cWorldIntersectType()
    {
        useRejectNormal = false;
        isTransformed = false;
    }

    // Slot 1 of the retail vtable; the others aren't declared yet.
    virtual void Transform(const t4Matrix& matrix, float scale);
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    // Intersects the box with corners min and max, filling in info; returns the number of hits.
    virtual int unknownSlot7(const t3Vector& min, const t3Vector& max, tIntersectInfo* info, int mesh);

    /* 0x00 */ tIntPrecision mPrecision;
    /* 0x04 */ bool isTransformed;
    /* 0x08 */ bool useRejectNormal;
    /* 0x10 */ t4Vector rejectNormal;
    /* 0x20 */ t4Vector boxMax;
    /* 0x30 */ t4Vector boxMin;
    /* 0x40 */ t4Vector boxCenter;
    // vtable pointer at 0x50
};

#endif /* INTERSECT_WORLDINTTYPES_H */
