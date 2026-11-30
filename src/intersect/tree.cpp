#include "common.h"
#include "intersect/tree.h"
#include "bx/memman.h"

#ifdef SKIP_ASM
// The eight starting axes (unnamed; see docs/unnamed_symbols.md).
extern const t4Vector D_004FF640[8];
// Shell sort gap sizes (unnamed; see docs/unnamed_symbols.md).
extern const int D_0044AF98[];

bool gIsPointInsideTri(const t4Vector& point, const t4Vector& a, const t4Vector& b, const t4Vector& c, float epsilon);
void func_0032DA40(int num, int* keys, int* values);
#endif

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
        axis[i] = D_004FF640[i];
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
// 95.95%: retail stores scale after the matrix product (docs/problematic_functions.md).
// Like TransformRel, but from the starting axes and the root centre.
void SphereTree::TransformAbs(const t4Matrix& matrix, float s)
{
    for (int i = 0; i < 4; i++) {
        axis[i] = matrix * (D_004FF640[i] * s);
        axis[7 - i] = axis[i] * -1.0f;
    }
    const t3Vector& center = treeInfo->rootCenter;
    scale = s;
    transCenter = matrix * t4Vector(t3Vector(center.x * s, center.y * s, center.z * s), 1.0f);
}
#endif

INCLUDE_ASM("intersect/tree", TransformRel__10SphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// 99.32%: f0/f1 swapped in the tail (docs/problematic_functions.md).
// Rotates the first four axes by the matrix, mirrors them into the other four, then moves the centre.
void SphereTree::TransformRel(const t4Matrix& matrix, float s)
{
    for (int i = 0; i < 4; i++) {
        axis[i] = (matrix * axis[i]) * s;
        axis[7 - i] = axis[i] * -1.0f;
    }
    t4Vector result;
    {
        t4Vector center = matrix * transCenter;
        t4Vector factor;
        factor.x = s;
        factor.y = s;
        factor.z = s;
        factor.w = 1.0f;
        result.x = center.x * factor.x;
        result.y = center.y * factor.y;
        result.z = center.z * factor.z;
        result.w = center.w;
    }
    transCenter = result;
    scale *= s;
}
#endif

INCLUDE_ASM("intersect/tree", IsSphereCollision__10SphereTreeRC8t4VectorfR8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsSphereCollision(const t4Vector& center, float radius, t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    return isSphereCollision(center, radius, transCenter, 0, 0, hitPos, hitNorm);
}
#endif

INCLUDE_ASM("intersect/tree", IsBoxCollision__10SphereTreeRC8t3VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    return isBoxCollision(boxMin, boxMax, transCenter, 0, 0, hitPos, hitNorm);
}
#endif

INCLUDE_ASM("intersect/tree", IsPlaneCollision__10SphereTreeRC8t4VectorR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsPlaneCollision(const t4Vector& plane, t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    t4Vector direction;
    t4Vector normal = plane;
    normal.w = 0.0f;
    direction = normal;
    populateSortAxis(direction);
    worstCase = 0.0f;
    checkPlaneCollision(plane, transCenter, 0, 0, hitPos, hitNorm);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTriCollision__10SphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
bool SphereTree::IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                                t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    populateSortAxis(normal);
    worstCase = 0.0f;
    checkTriCollision(a, b, c, normal, transCenter, 0, 0, hitPos, hitNorm);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTreeCollision__10SphereTreeR10SphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsTreeCollision(SphereTree& other, t4Vector& hitPos, t4Vector& hitNorm)
{
    decompressTree();
    other.decompressTree();
    return isTreeCollision(other, transCenter, 0, 0, hitPos, hitNorm);
}
#endif

INCLUDE_ASM("intersect/tree", isTreeCollision__C10SphereTreeRC10SphereTreeRC8t4VectoriiR8t4VectorT5);
#ifdef SKIP_ASM
// Walks this tree's nodes, testing each child sphere against the other tree.
bool SphereTree::isTreeCollision(const SphereTree& other, const t4Vector& nodeCenter, int level, int node,
                                 t4Vector& hitPos, t4Vector& hitNorm) const
{
    unsigned char bits = treeInfo->bitTree[node];
    if (level < treeInfo->depth && level < 4 && bits) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((bits >> i) & 1) {
                t4Vector childCenter;
                childCenter = nodeCenter + axis[i] * offset;
                if (other.isSphereCollision(childCenter, treeInfo->levels[level].radius * scale, other.transCenter, 0, 0,
                                            hitPos, hitNorm)) {
                    if (isTreeCollision(other, childCenter, level + 1, node + (i + 1) * treeInfo->levels[level].indexOffset,
                                        hitPos, hitNorm)) {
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

INCLUDE_ASM("intersect/tree", isBoxCollision__C10SphereTreeRC8t3VectorT1RC8t4VectoriiR8t4VectorT6);

INCLUDE_ASM("intersect/tree", checkPlaneCollision__10SphereTreeRC8t4VectorT1iiR8t4VectorT5);

INCLUDE_ASM("intersect/tree", isSphereInsideTri__C10SphereTreeRC8t4VectorN31f);
#ifdef SKIP_ASM
bool SphereTree::isSphereInsideTri(const t4Vector& center, const t4Vector& a, const t4Vector& b,
                                   const t4Vector& c, float) const
{
    return gIsPointInsideTri(center, a, b, c, 0.0001f);
}
#endif

INCLUDE_ASM("intersect/tree", checkTriCollision__10SphereTreeRC8t4VectorN41iiR8t4VectorT8);

INCLUDE_ASM("intersect/tree", func_0032DA40__FiPiT1);
#ifdef SKIP_ASM
// Shell sort of the keys, largest first, carrying the values along. D_0044AF98 holds the gaps.
void func_0032DA40(int num, int* keys, int* values)
{
    int h = 1;
    while (D_0044AF98[h] < num) {
        h++;
    }
    int gap;
    do {
        gap = D_0044AF98[--h];
        for (int i = gap; i < num; i++) {
            int key = keys[i];
            int value = values[i];
            int j = i - gap;
            do {
                if (!(keys[j] < key)) {
                    break;
                }
                keys[j + gap] = keys[j];
                values[j + gap] = values[j];
                j -= gap;
            } while (j >= 0);
            keys[j + gap] = key;
            values[j + gap] = value;
        }
    } while (gap > 1);
}
#endif

INCLUDE_ASM("intersect/tree", populateSortAxis__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
// 96.50%: loop pointer registers (docs/problematic_functions.md).
// Orders the eight axes by how far they point against the direction.
void SphereTree::populateSortAxis(const t4Vector& direction)
{
    int keys[8];
    t4Vector scaled = direction * -1000.0f;
    for (int i = 0; i < 4; i++) {
        int key = static_cast<int>(axis[i] * scaled);
        sortAxis[i] = i;
        sortAxis[7 - i] = 7 - i;
        keys[i] = key;
        keys[7 - i] = -key;
    }
    func_0032DA40(8, keys, sortAxis);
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

