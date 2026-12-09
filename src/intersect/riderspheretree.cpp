#include "common.h"
#include "intersect/riderspheretree.h"
#include "realmem.h"
#include "eamath.h"

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& depth);

INCLUDE_ASM("intersect/riderspheretree", __16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::cRiderSphereTree()
{
    boundBone = -1;
    sphMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __16cRiderSphereTreeRC16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::cRiderSphereTree(const cRiderSphereTree& other)
{
    *this = other;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", _$_16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::~cRiderSphereTree()
{
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Init__16cRiderSphereTreef);
#ifdef SKIP_ASM
// A single sphere of the given radius, not attached to a bone (the cursor).
void cRiderSphereTree::Init(float cursorRadius)
{
    sphMask = 0xFFFFFFFF;
    listLen = 1;
    boundRad = cursorRadius;
    sphList[0].rad = cursorRadius;
    boundBone = -1;
    sphList[0].bone = -1;
    bonePoses = 0;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Init__16cRiderSphereTreePC5tPoseiPCiPCfif);
#ifdef SKIP_ASM
void cRiderSphereTree::Init(const tPose* poses, int numSpheres, const int* bones, const float* radii, int bone,
                            float radius)
{
    ClearSphereMask();
    listLen = numSpheres;
    for (int i = 0; i < listLen; i++) {
        sphList[i].bone = bones[i];
        sphList[i].rad = radii[i];
    }
    bonePoses = poses;
    boundRad = radius;
    boundBone = bone;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __as__16cRiderSphereTreeRC16cRiderSphereTree);
#ifdef SKIP_ASM
// Copies the bounding sphere and the sphere list (only the spheres in use).
const cRiderSphereTree& cRiderSphereTree::operator=(const cRiderSphereTree& other)
{
    bonePoses = other.bonePoses;
    boundRad = other.boundRad;
    boundCen = other.boundCen;
    boundBone = other.boundBone;
    listLen = other.listLen;
    sphMask = other.sphMask;
    MEM_copy(sphList, other.sphList, listLen * sizeof(tSphereList));
    return *this;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__16cRiderSphereTreeiPC8t4VectorPCfRC8t4Vectorf);
#ifdef SKIP_ASM
void cRiderSphereTree::Update(int numSpheres, const t4Vector* centres, const float* radii, const t4Vector& center,
                              float radius)
{
    listLen = numSpheres;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = centres[i];
        sphList[i].rad = radii[i];
    }
    boundCen = center;
    boundRad = radius;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__16cRiderSphereTree);
#ifdef SKIP_ASM
void cRiderSphereTree::Update()
{
    for (int i = 0; i < listLen; i++)
        sphList[i].cen = bonePoses[sphList[i].bone].P;
    boundCen = bonePoses[boundBone].P;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", ApplyOffset__16cRiderSphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void cRiderSphereTree::ApplyOffset(const t4Vector& offset)
{
    boundCen += offset;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen += offset;
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", ApplyTransform__16cRiderSphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// Moves the bounding sphere and every collision sphere by a matrix, then scales the centres' x, y and z and the
// radii (PSP name; retail has it in this file).
void cRiderSphereTree::ApplyTransform(const t4Matrix& m, float scale)
{
    t4Vector s(scale, scale, scale, 1.0f);
    boundCen = (m * boundCen).scale(s);
    boundRad *= scale;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = (m * sphList[i].cen).scale(s);
        sphList[i].rad *= scale;
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00329CE0__C16cRiderSphereTreeR9tBoundBox);
#ifdef SKIP_ASM
void cRiderSphereTree::func_00329CE0(tBoundBox& box) const
{
    box.MinPoint = box.MaxPoint = boundCen;
    for (int i = 0; i < listLen; i++) {
        const tSphereList* s = &sphList[i];
        float r = s->rad;
        float v;
        if ((v = s->cen.x - r) < box.MinPoint.x) {
            box.MinPoint.x = v;
        }
        if ((v = s->cen.y - r) < box.MinPoint.y) {
            box.MinPoint.y = v;
        }
        if ((v = s->cen.z - r) < box.MinPoint.z) {
            box.MinPoint.z = v;
        }
        if (box.MaxPoint.x < (v = s->cen.x + r)) {
            box.MaxPoint.x = v;
        }
        if (box.MaxPoint.y < (v = s->cen.y + r)) {
            box.MaxPoint.y = v;
        }
        if (box.MaxPoint.z < (v = s->cen.z + r)) {
            box.MaxPoint.z = v;
        }
    }
}
#endif

// 95.97%: stack slots and the order of the first vector's stores differ (see docs/problematic_functions.md).
INCLUDE_ASM("intersect/riderspheretree", GetMaskBoundBox__C16cRiderSphereTreeR8t4VectorT1);
#ifdef SKIP_ASM
// The box around the masked spheres (or the bounding sphere when no mask is set).
void cRiderSphereTree::GetMaskBoundBox(t4Vector& min, t4Vector& max) const
{
    t4Vector v(1e10f, 1e10f, 1e10f, 1.0f);
    min = v;
    v.x = v.y = v.z = -1e10f;
    max = v;
    if (sphMask == 0) {
        v = min = boundCen - t4Vector(boundRad, boundRad, boundRad, 0.0f);
        v = max = boundCen + t4Vector(boundRad, boundRad, boundRad, 0.0f);
        return;
    }
    for (int i = 0; i < listLen; i++) {
        if (sphMask & (1 << i)) {
            v = t4Vector(sphList[i].rad, sphList[i].rad, sphList[i].rad, 1.0f);
            t4Vector lo = sphList[i].cen - v;
            if (lo.x < min.x) {
                min.x = lo.x;
            }
            if (lo.y < min.y) {
                min.y = lo.y;
            }
            if (lo.z < min.z) {
                min.z = lo.z;
            }
            lo = sphList[i].cen + v;
            if (max.x < lo.x) {
                max.x = lo.x;
            }
            if (max.y < lo.y) {
                max.y = lo.y;
            }
            if (max.z < lo.z) {
                max.z = lo.z;
            }
        }
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", IsRiderCollision__16cRiderSphereTreeRC16cRiderSphereTreeR8t4VectorT2);

#ifdef SKIP_ASM
// Tests the bounding spheres, then each of this tree's spheres against the other's bounding sphere and spheres.
// On the first overlap, direction gets the push out of it and position the contact point.
bool cRiderSphereTree::IsRiderCollision(const cRiderSphereTree& other, t4Vector& direction, t4Vector& position)
{
    t4Vector diff;
    float rad = other.boundRad + boundRad;
    diff = other.boundCen - boundCen;
    float distSq = diff * diff;
    float radSq = rad * rad;
    if (radSq < distSq) {
        return false;
    }
    for (int i = 0; i < listLen; i++) {
        rad = other.boundRad + sphList[i].rad;
        diff = other.boundCen - sphList[i].cen;
        distSq = diff * diff;
        radSq = rad * rad;
        if (radSq < distSq) {
            continue;
        }
        for (int j = 0; j < other.listLen; j++) {
            rad = other.sphList[j].rad + sphList[i].rad;
            diff = other.sphList[j].cen - sphList[i].cen;
            distSq = diff * diff;
            radSq = rad * rad;
            if (!(radSq < distSq)) {
                t4Vector normal = !diff;
                float depth = rad - EA::Math::fSqrt(distSq);
                direction = normal * depth;
                position = sphList[i].cen - normal * (sphList[i].rad - depth);
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", IsTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
// Whether the sphere (squared radius radSq) reaches the segment from p along edge: v is the sphere's centre
// relative to p and vv its squared length.
static inline bool EdgeHitsSphere(const t4Vector& v, float vv, const t4Vector& edge, float radSq)
{
    float length = ~edge;
    float t = (v * edge) / length;
    if (t < 0.0f) {
        return false;
    }
    float perpSq = vv - t * t;
    if (radSq < perpSq) {
        return false;
    }
    if (length < t - EA::Math::fSqrt(radSq - perpSq)) {
        return false;
    }
    return true;
}

// Whether the sphere at centre with radius touches the triangle a, b, c: the corner a is within the radius, or
// one of the three edges is.
static inline bool SphereTouchesTriEdges(const t4Vector& centre, float radius, const t4Vector& a, const t4Vector& b,
                                         const t4Vector& c)
{
    t4Vector v = centre - a;
    float radSq = radius * radius;
    float vv = v * v;
    if (vv < radSq) {
        return true;
    }
    if (EdgeHitsSphere(v, vv, b - a, radSq)) {
        return true;
    }
    if (EdgeHitsSphere(v, vv, c - a, radSq)) {
        return true;
    }
    t4Vector w = centre - b;
    return EdgeHitsSphere(w, w * w, c - b, radSq);
}

// 92.66%: see docs/problematic_functions.md.
// Tests the active spheres against a one-sided triangle; reports the deepest overlap (PSP name and signature).
bool cRiderSphereTree::IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                      t4Vector& overlap, t4Vector& ipos)
{
    t4Vector point = boundCen - a;
    float radius = boundRad;
    float dist = n * point;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    point = boundCen - n * dist;
    if (!gIsPointInsideTri(a, b, c, point, 0.0001f) && !SphereTouchesTriEdges(boundCen, radius, a, b, c)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = n * (radius - dist);
        ipos = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < listLen; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        t4Vector toSphere = sphList[i].cen - a;
        float sphRadius = sphList[i].rad;
        float sphDist = n * toSphere;
        if (EA::Math::fAbs(sphDist) < sphRadius && sphDist < best) {
            point = sphList[i].cen - n * sphDist;
            if (gIsPointInsideTri(a, b, c, point, 0.0001f) ||
                SphereTouchesTriEdges(sphList[i].cen, sphRadius, a, b, c)) {
                best = sphDist;
                overlap = n * (sphRadius - sphDist);
                ipos = point;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Is2SidedTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
// 94.49%: see docs/problematic_functions.md.
// Tests the active spheres against a triangle from either side (the normal is flipped when the bound sphere is
// behind it); reports the deepest overlap (PSP name and signature).
bool cRiderSphereTree::Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                            t4Vector& overlap, t4Vector& ipos)
{
    t4Vector flipped = n;
    t4Vector point = boundCen - a;
    float radius = boundRad;
    float dist = flipped * point;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    if (dist < 0.0f) {
        dist = -dist;
        flipped = flipped * -1.0f;
    }
    point = boundCen - flipped * dist;
    if (!gIsPointInsideTri(a, b, c, point, 0.0001f) && !SphereTouchesTriEdges(boundCen, radius, a, b, c)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = flipped * (radius - dist);
        ipos = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < listLen; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        t4Vector toSphere = sphList[i].cen - a;
        float sphRadius = sphList[i].rad;
        float sphDist = flipped * toSphere;
        if (sphDist < sphRadius && sphDist < best) {
            point = sphList[i].cen - flipped * sphDist;
            if (gIsPointInsideTri(a, b, c, point, 0.0001f) ||
                SphereTouchesTriEdges(sphList[i].cen, sphRadius, a, b, c)) {
                best = sphDist;
                overlap = flipped * (sphRadius - sphDist);
                ipos = point;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", IsBoxCollision__16cRiderSphereTreeRC8t3VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
// Tests the box against the bounding sphere, then once more for each active sphere (retail passes the bounding
// sphere again each time), keeping the deepest hit.
bool cRiderSphereTree::IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& ipos)
{
    t4Vector position;
    t4Vector normal;
    float depth;
    if (!gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = normal * depth;
        ipos = position;
        return true;
    }
    float best = -1.0f;
    for (int i = 0; i < listLen; i++) {
        if (sphMask & (1 << i)) {
            if (gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth) && depth > best) {
                overlap = normal * depth;
                ipos = position;
                best = depth;
            }
        }
    }
    return best != -1.0f;
}
#endif
