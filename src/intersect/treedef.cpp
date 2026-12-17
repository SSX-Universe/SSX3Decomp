#include "common.h"
#include "vector.h"

INCLUDE_ASM("intersect/treedef", gIsBoxSphereInt__FRC8t3VectorT0RC8t4VectorfR8t4VectorT4Rf);
#ifdef SKIP_ASM
// Whether a sphere touches a box from the inside of one of its slabs: for each axis on which the centre lies within
// the box's other two extents, takes the nearer face the sphere reaches. Returns the point on that face, its
// outward normal and the depth (PSP name and parameters).
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param)
{
    const float kBoxSphereInfinity = 1e30f;
    param = kBoxSphereInfinity;
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y && cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        float minP = cen.Vector.X - bMin.Vector.X + rad;
        float maxP = bMax.Vector.X - cen.Vector.X + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.X = bMin.Vector.X;
                param = minP;
                inorm = -t4Vector::XAxis;
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.X = bMax.Vector.X;
                param = maxP;
                inorm = t4Vector::XAxis;
            }
        }
    }
    if (cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X && cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        float minP = cen.Vector.Y - bMin.Vector.Y + rad;
        float maxP = bMax.Vector.Y - cen.Vector.Y + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Y = bMin.Vector.Y;
                param = minP;
                inorm = -t4Vector::YAxis;
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Y = bMax.Vector.Y;
                param = maxP;
                inorm = t4Vector::YAxis;
            }
        }
    }
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y && cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X) {
        float minP = cen.Vector.Z - bMin.Vector.Z + rad;
        float maxP = bMax.Vector.Z - cen.Vector.Z + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Z = bMin.Vector.Z;
                param = minP;
                inorm = -t4Vector::ZAxis;
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Z = bMax.Vector.Z;
                param = maxP;
                inorm = t4Vector::ZAxis;
            }
        }
    }
    return param != kBoxSphereInfinity;
}
#endif
