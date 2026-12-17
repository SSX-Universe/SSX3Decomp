#include "common.h"
#include "intersect/riderspheretree.h"
#include "realmem.h"
#include "eamath.h"

bool gIsPointInsideTri(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& cen, float eps);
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
void cRiderSphereTree::Init(const tPose* _bonePoses, int numSphere, const int* sphBone, const float* sphRadius, int _boundBone,
                            float boundRadius)
{
    ClearSphereMask();
    listLen = numSphere;
    for (int i = 0; i < listLen; i++) {
        sphList[i].bone = sphBone[i];
        sphList[i].rad = sphRadius[i];
    }
    bonePoses = _bonePoses;
    boundRad = boundRadius;
    boundBone = _boundBone;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __as__16cRiderSphereTreeRC16cRiderSphereTree);
#ifdef SKIP_ASM
// Copies the bounding sphere and the sphere list (only the spheres in use).
const cRiderSphereTree& cRiderSphereTree::operator=(const cRiderSphereTree& copy)
{
    bonePoses = copy.bonePoses;
    boundRad = copy.boundRad;
    boundCen = copy.boundCen;
    boundBone = copy.boundBone;
    listLen = copy.listLen;
    sphMask = copy.sphMask;
    MEM_copy(sphList, copy.sphList, listLen * sizeof(tSphereList));
    return *this;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__16cRiderSphereTreeiPC8t4VectorPCfRC8t4Vectorf);
#ifdef SKIP_ASM
void cRiderSphereTree::Update(int numSphere, const t4Vector* sphCenter, const float* sphRadius, const t4Vector& boundCenter,
                              float boundRadius)
{
    listLen = numSphere;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = sphCenter[i];
        sphList[i].rad = sphRadius[i];
    }
    boundCen = boundCenter;
    boundRad = boundRadius;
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
void cRiderSphereTree::ApplyTransform(const t4Matrix& mat, float scale)
{
    t4Vector s(scale, scale, scale, 1.0f);
    boundCen = (mat * boundCen).scale(s);
    boundRad *= scale;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = (mat * sphList[i].cen).scale(s);
        sphList[i].rad *= scale;
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", GetBoundBox__C16cRiderSphereTreeR9tBoundBox);
#ifdef SKIP_ASM
void cRiderSphereTree::GetBoundBox(tBoundBox& box) const
{
    box.MinPoint = box.MaxPoint = boundCen;
    for (int i = 0; i < listLen; i++) {
        const tSphereList* s = &sphList[i];
        float r = s->rad;
        float v;
        if ((v = s->cen.Vector.X - r) < box.MinPoint.Vector.X) {
            box.MinPoint.Vector.X = v;
        }
        if ((v = s->cen.Vector.Y - r) < box.MinPoint.Vector.Y) {
            box.MinPoint.Vector.Y = v;
        }
        if ((v = s->cen.Vector.Z - r) < box.MinPoint.Vector.Z) {
            box.MinPoint.Vector.Z = v;
        }
        if (box.MaxPoint.Vector.X < (v = s->cen.Vector.X + r)) {
            box.MaxPoint.Vector.X = v;
        }
        if (box.MaxPoint.Vector.Y < (v = s->cen.Vector.Y + r)) {
            box.MaxPoint.Vector.Y = v;
        }
        if (box.MaxPoint.Vector.Z < (v = s->cen.Vector.Z + r)) {
            box.MaxPoint.Vector.Z = v;
        }
    }
}
#endif

// 95.97%: stack slots and the order of the first vector's stores differ (see docs/problematic_functions.md).
INCLUDE_ASM("intersect/riderspheretree", GetMaskBoundBox__C16cRiderSphereTreeR8t4VectorT1);
#ifdef SKIP_ASM
// The box around the masked spheres (or the bounding sphere when no mask is set).
void cRiderSphereTree::GetMaskBoundBox(t4Vector& boxMin, t4Vector& boxMax) const
{
    boxMin = t4Vector(1e10f, 1e10f, 1e10f, 1.0f);
    boxMax = t4Vector(-1e10f, -1e10f, -1e10f, 1.0f);
    if (sphMask == 0) {
        boxMin = boundCen - t4Vector(boundRad, boundRad, boundRad, 0.0f);
        boxMax = boundCen + t4Vector(boundRad, boundRad, boundRad, 0.0f);
        return;
    }
    for (int i = 0; i < listLen; i++) {
        if (sphMask & (1 << i)) {
            t4Vector v(sphList[i].rad, sphList[i].rad, sphList[i].rad, 1.0f);
            t4Vector lo = sphList[i].cen - v;
            if (lo.Vector.X < boxMin.Vector.X) {
                boxMin.Vector.X = lo.Vector.X;
            }
            if (lo.Vector.Y < boxMin.Vector.Y) {
                boxMin.Vector.Y = lo.Vector.Y;
            }
            if (lo.Vector.Z < boxMin.Vector.Z) {
                boxMin.Vector.Z = lo.Vector.Z;
            }
            lo = sphList[i].cen + v;
            if (lo.Vector.X > boxMax.Vector.X) {
                boxMax.Vector.X = lo.Vector.X;
            }
            if (lo.Vector.Y > boxMax.Vector.Y) {
                boxMax.Vector.Y = lo.Vector.Y;
            }
            if (lo.Vector.Z > boxMax.Vector.Z) {
                boxMax.Vector.Z = lo.Vector.Z;
            }
        }
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", IsRiderCollision__16cRiderSphereTreeRC16cRiderSphereTreeR8t4VectorT2);

#ifdef SKIP_ASM
// Tests the bounding spheres, then each of this tree's spheres against the other's bounding sphere and spheres.
// On the first overlap, direction gets the push out of it and position the contact point.
bool cRiderSphereTree::IsRiderCollision(const cRiderSphereTree& oppBoarder, t4Vector& overlap, t4Vector& loc)
{
    t4Vector diff;
    float rad = oppBoarder.boundRad + boundRad;
    diff = oppBoarder.boundCen - boundCen;
    float distSq = diff * diff;
    float radSq = rad * rad;
    if (radSq < distSq) {
        return false;
    }
    for (int i = 0; i < listLen; i++) {
        rad = oppBoarder.boundRad + sphList[i].rad;
        diff = oppBoarder.boundCen - sphList[i].cen;
        distSq = diff * diff;
        radSq = rad * rad;
        if (radSq < distSq) {
            continue;
        }
        for (int j = 0; j < oppBoarder.listLen; j++) {
            rad = oppBoarder.sphList[j].rad + sphList[i].rad;
            diff = oppBoarder.sphList[j].cen - sphList[i].cen;
            distSq = diff * diff;
            radSq = rad * rad;
            if (!(radSq < distSq)) {
                t4Vector normal = !diff;
                float depth = rad - EA::Math::fSqrt(distSq);
                overlap = normal * depth;
                loc = sphList[i].cen - normal * (sphList[i].rad - depth);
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

// Whether the sphere at centre with radius touches the triangle a, b, c: point (the centre dropped onto the plane)
// is inside it, the corner a is within the radius, or one of the three edges is.
static inline int SphereTouchesTri(const t4Vector& centre, float radius, const t4Vector& a, const t4Vector& b,
                                   const t4Vector& c, const t4Vector& point)
{
    if (gIsPointInsideTri(a, b, c, point, 0.0001f)) {
        return 1;
    }
    float radSq = radius * radius;
    t4Vector v = centre - a;
    float vv = v * v;
    if (vv < radSq) {
        return 1;
    }
    if (EdgeHitsSphere(v, vv, b - a, radSq)) {
        return 1;
    }
    if (EdgeHitsSphere(v, vv, c - a, radSq)) {
        return 1;
    }
    t4Vector w = centre - b;
    if (EdgeHitsSphere(w, w * w, c - b, radSq)) {
        return 1;
    }
    return 0;
}

// Tests the active spheres against a one-sided triangle; reports the deepest overlap (PSP name and signature).
bool cRiderSphereTree::IsTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& uNorm,
                                      t4Vector& overlap, t4Vector& loc)
{
    float dist = uNorm * (boundCen - p1);
    float radius = boundRad;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    t4Vector point = boundCen - uNorm * dist;
    if (!SphereTouchesTri(boundCen, radius, p1, p2, p3, point)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = uNorm * (radius - dist);
        loc = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < listLen; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        dist = uNorm * (sphList[i].cen - p1);
        radius = sphList[i].rad;
        if (EA::Math::fAbs(dist) < radius && dist < best) {
            point = sphList[i].cen - uNorm * dist;
            if (SphereTouchesTri(sphList[i].cen, radius, p1, p2, p3, point)) {
                overlap = uNorm * (radius - dist);
                loc = point;
                best = dist;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Is2SidedTriCollision__16cRiderSphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
// Tests the active spheres against a triangle from either side (the normal is flipped when the bound sphere is
// behind it); reports the deepest overlap (PSP name and signature).
bool cRiderSphereTree::Is2SidedTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& normal,
                                            t4Vector& overlap, t4Vector& loc)
{
    t4Vector flipped = normal;
    float dist = flipped * (boundCen - p1);
    float radius = boundRad;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    if (dist < 0.0f) {
        dist = -dist;
        flipped = flipped * -1.0f;
    }
    t4Vector point = boundCen - flipped * dist;
    if (!SphereTouchesTri(boundCen, radius, p1, p2, p3, point)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = flipped * (radius - dist);
        loc = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < listLen; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        dist = flipped * (sphList[i].cen - p1);
        radius = sphList[i].rad;
        if (dist < radius && dist < best) {
            point = sphList[i].cen - flipped * dist;
            if (SphereTouchesTri(sphList[i].cen, radius, p1, p2, p3, point)) {
                overlap = flipped * (radius - dist);
                loc = point;
                best = dist;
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
bool cRiderSphereTree::IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& loc)
{
    t4Vector position;
    t4Vector normal;
    float depth;
    if (!gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = normal * depth;
        loc = position;
        return true;
    }
    float best = -1.0f;
    for (int i = 0; i < listLen; i++) {
        if (sphMask & (1 << i)) {
            if (gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth) && depth > best) {
                overlap = normal * depth;
                loc = position;
                best = depth;
            }
        }
    }
    return best != -1.0f;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Draw__C16cRiderSphereTree);
#ifdef SKIP_ASM
// Draws the spheres in debug builds; empty in retail.
void cRiderSphereTree::Draw() const {}
#endif

INCLUDE_ASM("intersect/riderspheretree", sphTreeRLE__FPUcT0ii);
#ifdef SKIP_ASM

// Run-length encodes len bytes of in into out (no source name; DevvyDont: sphTreeRLE, the encoder for the sphere
// tree data, which nothing calls). Literal blocks are a count byte -n and n bytes, runs of at least max(2, minRun)
// bytes are n - 1 and the byte, both at most 0x7F long; a 0 ends the data. Returns the bytes written.
int sphTreeRLE(unsigned char* start, unsigned char* in, int len, int minRun)
{
    unsigned char* out = start;
    unsigned char* end = in + len;
    int one = 1;
    int min = 2;
    if (one < minRun) {
        min = minRun;
    }
    while (in < end) {
        unsigned char* cursor = in;
        int run = 0;
        int lit = 0;
        unsigned char* runEnd;
        while (run == 0 && lit < 0x7F && cursor < end) {
            unsigned char runByte = *cursor;
            run = 1;
            runEnd = cursor + 1;
            if (runByte == cursor[1] && runEnd < end) {
                do {
                    runEnd++;
                    run++;
                } while (runByte == *runEnd && runEnd < end && run < 0x7F);
            }
            if (runEnd == end && run > 1) {
                run--;
                runEnd = end - 1;
            }
            if (run < min) {
                lit += run;
                run = 0;
                cursor = runEnd;
            }
        }
        if (lit > 0x7F) {
            lit = 0x7F;
        }
        if (lit != 0) {
            MEM_fill(out++, -lit, 1);
            while (lit-- != 0) {
                *out++ = *in++;
            }
        }
        if (run != 0) {
            run--;
            MEM_fill(out++, run, 1);
            *out++ = *in++;
            in += run;
        }
    }
    MEM_fill(out++, 0, 1);
    return out - start;
}
#endif
