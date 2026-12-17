#include "common.h"
#include "eamath.h"
#include "path/basepath.h"
#include "path/pathsys.h"
#include "path/basepath.h"

int kEventTypeToUID[PE_Num] = {
    -1, 0, 1, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 100, 101,
    102, 103, 110, 111, 112, 113, 300
};

INCLUDE_ASM("path/basepath", initPath__5cPathPc);
#ifdef SKIP_ASM
// The data starts with a list of extra blocks (type, size, contents), then the counts, the start point and
// bounds, and the nodes and events.
int cPath::initPath(char* p)
{
    char* start = p;
    populateDataWithDefaults();
    int numBlocks;
    pathREAD_tInt32(&numBlocks, p);
    p += 4;
    for (int i = 0; i < numBlocks; i++) {
        int type;
        int size;
        pathREAD_tInt32(&type, p);
        p += 4;
        pathREAD_tInt32(&size, p);
        p += 4;
        populateData(p, type, size);
        p += size;
    }
    int value;
    pathREAD_tInt32(&value, p);
    p += 4;
    NumNodes = value;
    pathREAD_tInt32(&value, p);
    p += 4;
    NumEvents = value;
    pathREAD_t3Vector(&Start, p);
    p += sizeof(t3Vector);
    pathREAD_t3Vector(&MinBound, p);
    p += sizeof(t3Vector);
    pathREAD_t3Vector(&MaxBound, p);
    p += sizeof(t3Vector);
    Nodes = reinterpret_cast<tPathNode*>(p);
    for (int i = 0; i < NumNodes; i++) {
        populateNode(p, &Nodes[i]);
        p += sizeof(tPathNode);
    }
    Events = reinterpret_cast<tPathEventNode*>(p);
    for (int i = 0; i < NumEvents; i++) {
        populateEvent(p, &Events[i]);
        p += sizeof(tPathEventNode);
    }
    return p - start;
}
#endif

INCLUDE_ASM("path/basepath", populateNode__5cPathPcPQ25cPath9tPathNode);
#ifdef SKIP_ASM
void cPath::populateNode(char* p, tPathNode* node)
{
    pathREAD_t3Vector(&node->Dir, p);
    pathREAD_float(&node->Len, p + 0xC);
}
#endif

INCLUDE_ASM("path/basepath", populateEvent__5cPathPcP14tPathEventNode);
#ifdef SKIP_ASM
// Reads an event: its type's ID, argument, and the stretch of the path it covers.
void cPath::populateEvent(char* p, tPathEventNode* node)
{
    int uid;
    pathREAD_tInt32(&uid, p);
    p += 4;
    node->Type = PE_Null;
    for (int i = 0; i < PE_Num; i++) {
        if (kEventTypeToUID[i] == uid) {
            node->Type = static_cast<tPathEventType>(i);
            break;
        }
    }
    pathREAD_tInt32(&node->Arg, p);
    p += 4;
    pathREAD_float(&node->ParamStart, p);
    p += 4;
    pathREAD_float(&node->ParamEnd, p);
}
#endif

INCLUDE_ASM("path/basepath", intersectPath__C5cPathRC8t4VectorR8t4VectorRfb);

#ifdef SKIP_ASM
// The distance along the path of the point on it nearest pos. point gets that point and dist its distance from pos
// in x and y. With xyOnly set the search measures in x and y only.
float cPath::intersectPath(const t4Vector& cursor, t4Vector& iPos, float& iDistXY, bool is2D) const
{
    t4Vector cur(Start, 1.0f);
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    float total = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = cursor - cur;
        float along;
        if (is2D) {
            along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        } else {
            along = diff * dir;
        }
        float t = bracket(0.0f, along, len);
        t4Vector nearest = cur + dir * t;
        diff = cursor - nearest;
        float sq;
        if (is2D) {
            sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        } else {
            sq = diff * diff;
        }
        if (sq < bestDistSq) {
            bestDistSq = sq;
            if (is2D) {
                distSq = sq;
            } else {
                distSq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
            }
            param = total + t;
            iPos = nearest;
        }
        cur += dir * len;
        total += len;
    }
    iDistXY = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", intersectPath__C5cPathRC8t4VectorR8t4VectorRfR18tPathIntersectInfob);

#ifdef SKIP_ASM
// As the other intersectPath, but resumes from info (the last result) when it holds a node, and stores the
// segment the nearest point is on back into it. A resumed search stops at the first segment whose nearest point
// is inside it, or once it is more than 3000 units past where it started.
float cPath::intersectPath(const t4Vector& cursor, t4Vector& iPos, float& iDistXY, tPathIntersectInfo& pi,
                           bool is2D) const
{
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    bool resume = pi.NodeID >= 0;
    t4Vector cur;
    float total;
    float limit;
    int i;
    if (resume) {
        total = pi.Param;
        i = pi.NodeID;
        cur = pi.Pos;
        limit = total + 3000.0f;
    } else {
        i = 0;
        total = 0.0f;
        limit = 1e37f;
        cur = t4Vector(Start, 1.0f);
    }
    for (; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = cursor - cur;
        float along;
        if (is2D) {
            along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        } else {
            along = diff * dir;
        }
        float t = bracket(0.0f, along, len);
        t4Vector nearest = cur + dir * t;
        diff = cursor - nearest;
        float sq;
        if (is2D) {
            sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        } else {
            sq = diff * diff;
        }
        if (sq < bestDistSq) {
            bestDistSq = sq;
            if (is2D) {
                distSq = sq;
            } else {
                distSq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
            }
            param = total + t;
            iPos = nearest;
            pi.Pos = cur;
            pi.Param = total;
            pi.NodeID = i;
            if (resume && t == along) {
                break;
            }
        }
        if (total > limit) {
            break;
        }
        cur += dir * len;
        total += len;
    }
    iDistXY = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", getPathHeading__5cPathf);
#ifdef SKIP_ASM
// The direction of the segment that holds the distance (the last one past the end).
t4Vector cPath::getPathHeading(float distance) return heading;
{
    for (int i = 0;; i++) {
        tPathNode* node = &Nodes[i];
        if (i == NumNodes - 1 || distance <= node->Len) {
            heading.Vector.X = node->Dir.Vector.X;
            heading.Vector.Y = node->Dir.Vector.Y;
            heading.Vector.Z = node->Dir.Vector.Z;
            heading.Vector.W = 0.0f;
            return;
        }
        distance -= node->Len;
    }
}
#endif

INCLUDE_ASM("path/basepath", findKeyedRecord__FP16tKeyedRecordListii);
#ifdef SKIP_ASM
// Finds the entry whose first two words equal key0 and key1 (see the one-key overload below), or 0. Descriptive name.
tKeyedRecord* findKeyedRecord(tKeyedRecordList* list, int key0, int key1)
{
    tKeyedRecord* e = list->Records;
    for (int i = 0; i < list->Count; i++, e++) {
        if (e->Key0 == key0 && e->Key1 == key1)
            return e;
    }
    return 0;
}
#endif

INCLUDE_ASM("path/basepath", findKeyedRecord__FP16tKeyedRecordListi);
#ifdef SKIP_ASM
// Finds the entry whose first word equals key (a list of 16-byte entries: count, then the array), or 0.
// Descriptive name.
tKeyedRecord* findKeyedRecord(tKeyedRecordList* list, int key)
{
    tKeyedRecord* e = list->Records;
    for (int i = 0; i < list->Count; i++, e++) {
        if (e->Key0 == key)
            return e;
    }
    return 0;
}
#endif
