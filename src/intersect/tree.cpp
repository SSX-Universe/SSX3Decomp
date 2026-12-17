#include "common.h"
#include "intersect/tree.h"
#include "intersect/worldinttypes.h"
#include "bx/memman.h"
#include "eamath.h"

#ifdef SKIP_ASM
// The eight starting axes (PSP name).
extern const t4Vector gSphTreeAlignAxis[8];
// Shell sort gap sizes (unnamed; see docs/unnamed_symbols.md).

bool gIsBoxSphereInt(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& center, float radius,
                     t4Vector& normal, t4Vector& dir, float& distance);
void BXSORT_shell(int items, int* value, int* index);
#endif

// The shell sort gaps sortKeys steps through.
int kShellSortGaps[] = {
    1, 4, 13, 40, 121, 364, 1093,
    3280, 9841, 29524, 88573, 265720, 797161, 2147483647
};

unsigned char** SphereTree::buffers = 0;
int* SphereTree::bufID = 0;
int SphereTree::bufNum = 0;
int SphereTree::bufPtr = 0;
unsigned char** SphereTree::bigBuffers = 0;
int* SphereTree::bigBufID = 0;
int SphereTree::bigBufNum = 0;
int SphereTree::bigBufPtr = 0;
int SphereTree::bigBufDepth = 0;

INCLUDE_ASM("intersect/tree", __10SphereTree);
#ifdef SKIP_ASM
SphereTree::SphereTree()
{
    treeInfo = 0;
    init();
}
#endif

INCLUDE_ASM("intersect/tree", init__10SphereTree);
#ifdef SKIP_ASM
void SphereTree::init()
{
    for (int i = 0; i < 8; i++) {
        axis[i] = gSphTreeAlignAxis[i];
    }
    transCenter = t4Vector::Origin;
    scale = 1.0f;
}
#endif

INCLUDE_ASM("intersect/tree", GetRadius__C10SphereTree);
#ifdef SKIP_ASM
// The root sphere's radius, scaled.
float SphereTree::GetRadius() const
{
    return treeInfo->levels->radius * scale;
}
#endif

INCLUDE_ASM("intersect/tree", GetResolution__C10SphereTree);
#ifdef SKIP_ASM
// Half the radius of the deepest level, scaled.
float SphereTree::GetResolution() const
{
    return treeInfo->levels[treeInfo->depth].radius * scale * 0.5f;
}
#endif

INCLUDE_ASM("intersect/tree", AddOffset__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
// Puts the centre at the root centre plus the offset.
void SphereTree::AddOffset(const t4Vector& offset)
{
    transCenter = t4Vector(treeInfo->rootCenter, 1.0f) + offset;
}
#endif

INCLUDE_ASM("intersect/tree", MoveOffset__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void SphereTree::MoveOffset(const t4Vector& offset)
{
    transCenter += offset;
}
#endif

INCLUDE_ASM("intersect/tree", TransformAbs__10SphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// Like TransformRel, but from the starting axes and the root centre.
void SphereTree::TransformAbs(const t4Matrix& transMat, float s)
{
    for (int i = 0; i < 4; i++) {
        axis[i] = transMat * (gSphTreeAlignAxis[i] * s);
        axis[7 - i] = axis[i] * -1.0f;
    }
    const t3Vector& center = treeInfo->rootCenter;
    transCenter = transMat * t4Vector(t3Vector(center.Vector.X * s, center.Vector.Y * s, center.Vector.Z * s), 1.0f);
    scale = s;
}
#endif

INCLUDE_ASM("intersect/tree", TransformRel__10SphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// 99.32%: f0/f1 swapped in the tail (docs/problematic_functions.md).
// Rotates the first four axes by the matrix, mirrors them into the other four, then moves the centre.
void SphereTree::TransformRel(const t4Matrix& transMat, float s)
{
    for (int i = 0; i < 4; i++) {
        axis[i] = (transMat * axis[i]) * s;
        axis[7 - i] = axis[i] * -1.0f;
    }
    t4Vector result;
    {
        t4Vector center = transMat * transCenter;
        t4Vector factor;
        factor.Vector.X = s;
        factor.Vector.Y = s;
        factor.Vector.Z = s;
        factor.Vector.W = 1.0f;
        result.Vector.X = center.Vector.X * factor.Vector.X;
        result.Vector.Y = center.Vector.Y * factor.Vector.Y;
        result.Vector.Z = center.Vector.Z * factor.Vector.Z;
        result.Vector.W = center.Vector.W;
    }
    transCenter = result;
    scale *= s;
}
#endif

INCLUDE_ASM("intersect/tree", IsSphereCollision__10SphereTreeRC8t4VectorfR8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsSphereCollision(const t4Vector& aCen, float aRad, t4Vector& overlap, t4Vector& loc)
{
    decompressTree();
    return isSphereCollision(aCen, aRad, transCenter, 0, 0, overlap, loc);
}
#endif

INCLUDE_ASM("intersect/tree", IsBoxCollision__10SphereTreeRC8t3VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& loc)
{
    decompressTree();
    return isBoxCollision(bMin, bMax, transCenter, 0, 0, overlap, loc);
}
#endif

INCLUDE_ASM("intersect/tree", IsPlaneCollision__10SphereTreeRC8t4VectorR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsPlaneCollision(const t4Vector& plane, t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    t4Vector direction;
    t4Vector normal = plane;
    normal.Vector.W = 0.0f;
    direction = normal;
    populateSortAxis(direction);
    worstCase = 0.0f;
    checkPlaneCollision(plane, transCenter, 0, 0, hitPos, hitNorm);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTriCollision__10SphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
bool SphereTree::IsTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& uNorm,
                                t4Vector& overlap, t4Vector& loc)
{
    decompressTree();
    populateSortAxis(uNorm);
    worstCase = 0.0f;
    checkTriCollision(p1, p2, p3, uNorm, transCenter, 0, 0, overlap, loc);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTreeCollision__10SphereTreeR10SphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsTreeCollision(SphereTree& aTree, t4Vector& overlap, t4Vector& loc)
{
    decompressTree();
    aTree.decompressTree();
    return isTreeCollision(aTree, transCenter, 0, 0, overlap, loc);
}
#endif

INCLUDE_ASM("intersect/tree", isTreeCollision__C10SphereTreeRC10SphereTreeRC8t4VectoriiR8t4VectorT5);
#ifdef SKIP_ASM
// Walks this tree's nodes, testing each child sphere against the other tree.
bool SphereTree::isTreeCollision(const SphereTree& aTree, const t4Vector& center, int level, int index,
                                 t4Vector& overlap, t4Vector& loc) const
{
    unsigned char bits = treeInfo->bitTree[index];
    if (level < treeInfo->depth && level < 4 && bits) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((bits >> i) & 1) {
                t4Vector childCenter;
                childCenter = center + axis[i] * offset;
                if (aTree.isSphereCollision(childCenter, treeInfo->levels[level].radius * scale, aTree.transCenter, 0, 0,
                                            overlap, loc)) {
                    if (isTreeCollision(aTree, childCenter, level + 1, index + (i + 1) * treeInfo->levels[level].indexOffset,
                                        overlap, loc)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/tree", isSphereCollision__C10SphereTreeRC8t4VectorfT1iiR8t4VectorT6);
#ifdef SKIP_ASM
// Tests the sphere against this node. A leaf in contact sets hitPos to the overlap vector and hitNorm to the
// contact point (PSP names overlap and loc).
// 87.30%: scheduling around the vector.h asm (docs/problematic_functions.md).
bool SphereTree::isSphereCollision(const t4Vector& aCen, float aRad, const t4Vector& center, int level,
                                   int index, t4Vector& overlap, t4Vector& loc) const
{
    float sum = aRad + treeInfo->levels[level].radius * scale;
    t4Vector delta = aCen - center;
    float distSq = delta * delta;
    if (distSq < sum * sum) {
        float distance;
        unsigned char bits = treeInfo->bitTree[index];
        if (level < treeInfo->depth && bits) {
            distance = treeInfo->levels[level + 1].cenOffset;
            for (int i = 0; i < 8; i++) {
                if ((bits >> i) & 1) {
                    t4Vector childCenter = center + axis[i] * distance;
                    if (isSphereCollision(aCen, aRad, childCenter, level + 1,
                                          (i + 1) * treeInfo->levels[level].indexOffset + index, overlap, loc)) {
                        return true;
                    }
                }
            }
            return false;
        }
        t4Vector dir = !delta;
        distance = sum - EA::Math::fSqrt(distSq);
        overlap = dir * distance;
        loc = aCen - dir * (aRad - distance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/tree", isBoxCollision__C10SphereTreeRC8t3VectorT1RC8t4VectoriiR8t4VectorT6);
#ifdef SKIP_ASM
bool SphereTree::isBoxCollision(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& center, int level,
                                int index, t4Vector& overlap, t4Vector& loc) const
{
    t4Vector normal;
    t4Vector dir;
    float distance;
    if (!gIsBoxSphereInt(bMin, bMax, center, treeInfo->levels[level].radius * scale, normal, dir, distance)) {
        return false;
    }
    unsigned char bits = treeInfo->bitTree[index];
    if (level < treeInfo->depth && bits) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((bits >> i) & 1) {
                t4Vector childCenter = center + axis[i] * offset;
                if (isBoxCollision(bMin, bMax, childCenter, level + 1,
                                   (i + 1) * treeInfo->levels[level].indexOffset + index, overlap, loc)) {
                    return true;
                }
            }
        }
        return false;
    }
    loc = normal;
    overlap = dir * distance;
    return true;
}
#endif

INCLUDE_ASM("intersect/tree", checkPlaneCollision__10SphereTreeRC8t4VectorT1iiR8t4VectorT5);
#ifdef SKIP_ASM
void SphereTree::checkPlaneCollision(const t4Vector& plane, const t4Vector& nodeCenter, int level, int node,
                                     t4Vector& hitPos, t4Vector& hitNorm)
{
    float planeDist = plane * nodeCenter;
    float nodeRadius = treeInfo->levels[level].radius * scale;
    if (!(planeDist < nodeRadius + worstCase)) {
        return;
    }
    float distance;
    unsigned char bits = treeInfo->bitTree[node];
    if (level < treeInfo->depth && bits) {
        distance = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            int k = sortAxis[i];
            if ((bits >> k) & 1) {
                t4Vector childCenter = nodeCenter + axis[k] * distance;
                checkPlaneCollision(plane, childCenter, level + 1, (k + 1) * treeInfo->levels[level].indexOffset + node,
                                    hitPos, hitNorm);
            }
        }
        return;
    }
    distance = planeDist - nodeRadius;
    if (distance < worstCase) {
        // The plane normal with w cleared (built in a temporary, likely an inline helper in the original).
        t4Vector normal;
        {
            t4Vector direction = plane;
            direction.Vector.W = 0.0f;
            normal = direction;
        }
        hitPos = normal * distance;
        hitNorm = nodeCenter - normal * planeDist;
        worstCase = distance;
    }
}
#endif

INCLUDE_ASM("intersect/tree", isSphereInsideTri__C10SphereTreeRC8t4VectorN31f);
#ifdef SKIP_ASM
bool SphereTree::isSphereInsideTri(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3,
                                   const t4Vector& center, float) const
{
    return gIsPointInsideTri(p1, p2, p3, center, 0.0001f);
}
#endif

INCLUDE_ASM("intersect/tree", checkTriCollision__10SphereTreeRC8t4VectorN41iiR8t4VectorT8);
#ifdef SKIP_ASM
// Does the ray from the sphere's offset v (squared length vv) along dir pass within sqrt(rr) of the sphere's centre,
// inside the segment's length? An out-of-line function in the PSP build; inlined here.
static inline bool tree_raySphereIntersect(const t4Vector& l, float l2, const t4Vector& d, float rad2)
{
    float length = ~d;
    float proj = (l * d) / length;
    if (proj < 0.0f) {
        return false;
    }
    float distSq = l2 - proj * proj;
    if (rad2 < distSq) {
        return false;
    }
    if (length < proj - EA::Math::fSqrt(rad2 - distSq)) {
        return false;
    }
    return true;
}

// 89.90%: scheduling and register choice around the vector.h asm (docs/problematic_functions.md).
void SphereTree::checkTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& uNorm,
                                   const t4Vector& center, int level, int index, t4Vector& overlap, t4Vector& loc)
{
    float planeDist = uNorm * (center - p1);
    float radius = treeInfo->levels[level].radius * scale;
    if (level == 0 && planeDist < 0.0f) {
        return;
    }
    if (!(planeDist < radius + worstCase)) {
        return;
    }
    bool leaf = false;
    int bits = treeInfo->bitTree[index];
    if (!(level < treeInfo->depth && level < 3 && bits)) {
        leaf = true;
    }
    t4Vector planePoint = center - uNorm * planeDist;
    if (!isSphereInsideTri(p1, p2, p3, planePoint, radius)) {
        if (leaf) {
            return;
        }
        if (radius < 20.0f) {
            return;
        }
        // Big spheres can still touch the triangle's corner a or one of its edges.
        t4Vector fromA = center - p1;
        float radiusSq = radius * radius;
        float distSqA = fromA * fromA;
        if (radiusSq < distSqA) {
            t4Vector edgeAB = p2 - p1;
            bool miss = !tree_raySphereIntersect(fromA, distSqA, edgeAB, radiusSq);
            if (miss) {
                t4Vector edgeAC = p3 - p1;
                miss = !tree_raySphereIntersect(fromA, distSqA, edgeAC, radiusSq);
                if (miss) {
                    t4Vector fromB = center - p2;
                    float distSqB = fromB * fromB;
                    t4Vector edgeBC = p3 - p2;
                    miss = !tree_raySphereIntersect(fromB, distSqB, edgeBC, radiusSq);
                    if (miss) {
                        return;
                    }
                }
            }
        }
    }
    if (!leaf) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            int k = sortAxis[i];
            if ((bits >> k) & 1) {
                t4Vector childCenter = center + axis[k] * offset;
                checkTriCollision(p1, p2, p3, uNorm, childCenter, level + 1,
                                  (k + 1) * treeInfo->levels[level].indexOffset + index, overlap, loc);
            }
        }
        return;
    }
    float distance = planeDist - radius;
    if (distance < worstCase) {
        overlap = uNorm * -distance;
        loc = planePoint;
        worstCase = distance;
    }
}
#endif

INCLUDE_ASM("intersect/tree", BXSORT_shell__FiPiT1);
#ifdef SKIP_ASM
// Shell sort of the keys, largest first, carrying the values along. kShellSortGaps holds the gaps.
void BXSORT_shell(int items, int* keys, int* index)
{
    int h = 1;
    while (kShellSortGaps[h] < items) {
        h++;
    }
    int gap;
    do {
        gap = kShellSortGaps[--h];
        for (int i = gap; i < items; i++) {
            int key = keys[i];
            int value = index[i];
            int j = i - gap;
            do {
                if (!(keys[j] < key)) {
                    break;
                }
                keys[j + gap] = keys[j];
                index[j + gap] = index[j];
                j -= gap;
            } while (j >= 0);
            keys[j + gap] = key;
            index[j + gap] = value;
        }
    } while (gap > 1);
}
#endif

INCLUDE_ASM("intersect/tree", populateSortAxis__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
// Orders the eight axes by how far they point against the direction.
void SphereTree::populateSortAxis(const t4Vector& norm)
{
    int keys[8];
    t4Vector scaled = norm * -1000.0f;
    for (int i = 0; i < 4; i++) {
        int key = static_cast<int>(axis[i] * scaled);
        keys[i] = key;
        keys[7 - i] = -key;
        sortAxis[i] = i;
        sortAxis[7 - i] = 7 - i;
    }
    BXSORT_shell(8, keys, sortAxis);
}
#endif

INCLUDE_ASM("intersect/tree", initCache__10SphereTreeiiii);
#ifdef SKIP_ASM
// Allocates the node buffers shared by the trees: each holds every node of a tree down to the given depth.
void SphereTree::initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth)
{
    bigBufDepth = bigDepth;
    int size = 0;
    int bigSize = 0;
    int i;
    int levelSize = 1;
    for (i = 0; i <= depth; i++) {
        size += levelSize;
        levelSize *= 8;
    }
    levelSize = 1;
    for (i = 0; i <= bigBufDepth; i++) {
        bigSize += levelSize;
        levelSize *= 8;
    }
    buffers = 0;
    bufID = 0;
    bigBuffers = 0;
    bigBufID = 0;
    if (numBuffers != 0) {
        buffers = new ("SphereTreeCache", 0, 0) unsigned char*[numBuffers];
        bufID = new ("SphereTreeCache", 0, 0) int[numBuffers];
    }
    if (numBigBuffers != 0) {
        bigBuffers = new ("SphereTreeCache", 0, 0) unsigned char*[numBigBuffers];
        bigBufID = new ("SphereTreeCache", 0, 0) int[numBigBuffers];
    }
    for (i = 0; i < numBuffers; i++) {
        buffers[i] = new ("SphereTreeCache", 0, 0) unsigned char[size];
        bufID[i] = -1;
    }
    for (i = 0; i < numBigBuffers; i++) {
        bigBuffers[i] = new ("SphereTreeCache", 0, 0) unsigned char[bigSize];
        bigBufID[i] = -1;
    }
    bufNum = numBuffers;
    bufPtr = 0;
    bigBufNum = numBigBuffers;
    bigBufPtr = 0;
}
#endif

INCLUDE_ASM("intersect/tree", purgeCache__10SphereTree);
#ifdef SKIP_ASM
void SphereTree::purgeCache()
{
    if (buffers) {
        for (int i = 0; i < bufNum; i++) {
            if (buffers[i]) {
                delete[] buffers[i];
            }
        }
        delete[] buffers;
        buffers = 0;
    }
    if (bufID) {
        delete[] bufID;
        bufID = 0;
    }
    if (bigBuffers) {
        for (int i = 0; i < bigBufNum; i++) {
            if (bigBuffers[i]) {
                delete[] bigBuffers[i];
            }
        }
        delete[] bigBuffers;
        bigBuffers = 0;
    }
    if (bigBufID) {
        delete[] bigBufID;
        bigBufID = 0;
    }
}
#endif

INCLUDE_ASM("intersect/tree", AllocBuf__10SphereTreeP12tSphTreeInfo);
#ifdef SKIP_ASM
// Returns the tree's unpacked bits from the cache (the small one, or the big one for deep trees), unpacking it
// into the next buffer round-robin when its last buffer has been reused.
unsigned char* SphereTree::AllocBuf(tSphTreeInfo* info)
{
    int treeID = info->treeID;
    int* last = &info->lastBufID;
    if (info->depth < bigBufDepth) {
        if (bufID[*last] == treeID) {
            return buffers[*last];
        }
        for (int i = 0; i < bufNum; i++) {
            if (bufID[i] == treeID) {
                *last = i;
                return buffers[i];
            }
        }
        sphTreeUnRLE(buffers[bufPtr], info->cmpTree);
        bufID[bufPtr] = treeID;
        *last = bufPtr;
        bufPtr++;
        bufPtr %= bufNum;
        return buffers[*last];
    } else {
        if (bigBufID[*last] == treeID) {
            return bigBuffers[*last];
        }
        for (int i = 0; i < bigBufNum; i++) {
            if (bigBufID[i] == treeID) {
                *last = i;
                return bigBuffers[i];
            }
        }
        sphTreeUnRLE(bigBuffers[bigBufPtr], info->cmpTree);
        bigBufID[bigBufPtr] = treeID;
        *last = bigBufPtr;
        bigBufPtr++;
        bigBufPtr %= bigBufNum;
        return bigBuffers[*last];
    }
}
#endif

INCLUDE_RODATA("intersect/tree", D_0048E540);

