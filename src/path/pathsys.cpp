#include "common.h"
#include "path/basepath.h"
#include "path/pathsys.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "filesys.h"
#include "vector.h"
#include "eamath.h"
#include "be/be.h"
#include "be/beintmission.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"

#include "argb.h"
#include "worldpainter/worldpainterlayer.h"
#include "confman/cfm_sav.h"

#ifdef SKIP_ASM
// The path editor's colours (PSP names; the PSP's kPEEventColors has 21 entries, the PS2's 3).
static tRGB kColorAIFocus = tRGB(1.0f, 0.0f, 0.5f);
static tRGB kColorAINoFocus = tRGB(0.5f, 0.0f, 0.0f);
static tRGB kColorTrackFocus = tRGB(0.0f, 0.5f, 1.0f);
static tRGB kColorTrackNoFocus = tRGB(0.0f, 0.0f, 0.5f);
static tRGB kPEEventColors[3] = { tRGB(1.0f, 1.0f, 1.0f), tRGB(0.5f, 0.5f, 0.5f), tRGB(0.8f, 0.3f, 0.8f) };

// The unit's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF), the same as
// animation/gameanimmap's. No source name; a descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(0xFF, 0xFFFFFF);
#endif

int kPathStartToUID[kPATH_START_Num] = { -1, 0, 1 };

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3408[] = "AIPaths";
#endif

// The playback file paths cPlaybackMan builds from (no source names).
#ifdef SKIP_ASM
const char* kPlaybackPath = "data\\missions";
const char* kpPlaybackFileFormat = "%s%s\\%s_%08x.pb";
const char* kPlaybackBigFmt = "|%s\\playback.big";
#else
// The asm build has the strings in this unit's .rodata block D_00481478 (INCLUDE_RODATA below, where retail has
// them); literals here would put them in .rodata a second time, at the wrong place.
extern char D_00481478[];
const char* kPlaybackPath = D_00481478 + 0xA0;
const char* kpPlaybackFileFormat = D_00481478 + 0xB0;
const char* kPlaybackBigFmt = D_00481478 + 0xC0;
#endif

cPathSys gPaths;

INCLUDE_ASM("path/pathsys", getProximity__C5cPathRC8t4Vector);
#ifdef SKIP_ASM
float cPath::getProximity(const t4Vector& pos) const
{
    float dx = 0.0f;
    float dy = 0.0f;
    float dz = 0.0f;
    if (pos.Vector.X < MinBound.Vector.X) {
        dx = MinBound.Vector.X - pos.Vector.X;
    } else if (pos.Vector.X > MaxBound.Vector.X) {
        dx = pos.Vector.X - MaxBound.Vector.X;
    }
    if (pos.Vector.Y < MinBound.Vector.Y) {
        dy = MinBound.Vector.Y - pos.Vector.Y;
    } else if (pos.Vector.Y > MaxBound.Vector.Y) {
        dy = pos.Vector.Y - MaxBound.Vector.Y;
    }
    if (pos.Vector.Z < MinBound.Vector.Z) {
        dz = MinBound.Vector.Z - pos.Vector.Z;
    } else if (pos.Vector.Z > MaxBound.Vector.Z) {
        dz = pos.Vector.Z - MaxBound.Vector.Z;
    }
    if (dx > dy) {
        if (dx < dz) {
            return dz;
        }
        return dx;
    }
    if (dy < dz) {
        return dz;
    }
    return dy;
}
#endif

INCLUDE_ASM("path/pathsys", getEventsInRange__5cPathffP14tPathEventNodei);
#ifdef SKIP_ASM
int cPath::getEventsInRange(float l, float h, tPathEventNode* events, int maxEvents)
{
    if (h < l) {
        return 0;
    }
    int n = 0;
    for (int i = 0; i < NumEvents; i++) {
        if (!(h < Events[i].ParamStart) && !(Events[i].ParamEnd < l)) {
            events[n++] = Events[i];
            if (n == maxEvents) {
                break;
            }
        }
    }
    return n;
}
#endif

INCLUDE_ASM("path/pathsys", getPathPos__C5cPathfPb);
#ifdef SKIP_ASM
// Walks the segments until the distance falls inside one. Past the end it returns the last point, and clears
// the flag.
t4Vector cPath::getPathPos(float param, bool* isOnPath) const
{
    t4Vector pos(Start, 1.0f);
    if (isOnPath) {
        *isOnPath = true;
    }
    for (int i = 0;; i++) {
        const tPathNode* node = &Nodes[i];
        if (i == NumNodes) {
            if (isOnPath) {
                *isOnPath = false;
            }
            return pos;
        }
        float len = node->Len;
        if (param < len) {
            return pos + t4Vector(node->Dir, 0.0f) * param;
        }
        param -= len;
        pos += t4Vector(node->Dir, 0.0f) * len;
    }
}
#endif

INCLUDE_ASM("path/pathsys", getLength__C5cPath);
#ifdef SKIP_ASM
float cPath::getLength() const
{
    float len = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        len += Nodes[i].Len;
    }
    return len;
}
#endif

INCLUDE_ASM("path/pathsys", isForkInPath__5cPathff);
#ifdef SKIP_ASM
bool cPath::isForkInPath(float l, float h)
{
    for (int i = 0; i < NumEvents; i++) {
        if (!(h < Events[i].ParamStart) && !(Events[i].ParamEnd < l)) {
            if (Events[i].Type == PE_Fork || Events[i].Type == PE_UserFork) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("path/pathsys", isPathInBox__C5cPathRC8t3VectorT1);
#ifdef SKIP_ASM
bool cPath::isPathInBox(const t3Vector& boxMin, const t3Vector& boxMax) const
{
    if (boxMax.Vector.X < MinBound.Vector.X) {
        return false;
    }
    if (boxMax.Vector.Y < MinBound.Vector.Y) {
        return false;
    }
    if (boxMin.Vector.X > MaxBound.Vector.X) {
        return false;
    }
    if (boxMin.Vector.Y > MaxBound.Vector.Y) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("path/pathsys", loadInjectedPaths__8cPathSysPc);
#ifdef SKIP_ASM
// Uses path data that is already in memory.
bool cPathSys::loadInjectedPaths(char* p)
{
    Data = p;
    m_bIsFileLoaded = true;
    resolvePaths();
    return true;
}
#endif

INCLUDE_ASM("path/pathsys", removeInjectedPathFile__8cPathSys);
#ifdef SKIP_ASM
void cPathSys::removeInjectedPathFile() {}
#endif

INCLUDE_ASM("path/pathsys", loadPaths__8cPathSysPCc);
#ifdef SKIP_ASM
void cPathSys::loadPaths(const char* fn)
{
    Data = FILE_loadpack(fn, 0);
    m_bIsFileLoaded = true;
    resolvePaths();
}
#endif

INCLUDE_ASM("path/pathsys", isPathfileLoaded__8cPathSys);
#ifdef SKIP_ASM
bool cPathSys::isPathfileLoaded()
{
    return m_bIsFileLoaded;
}
#endif

INCLUDE_ASM("path/pathsys", resolvePaths__8cPathSys);
#ifdef SKIP_ASM
// Reads the paths out of the loaded data: a version word, then the AI paths, track paths, checkpoints and
// start points, each loader returning the bytes it used.
void cPathSys::resolvePaths()
{
    char* data = Data;
    NumAIPaths = 0;
    NumTrackPaths = 0;
    NumStartpoints = 0;
    int version;
    pathREAD_tInt32(&version, data);
    data += 4;
    data += loadAIPaths(data);
    data += loadTrackPaths(data);
    data += loadCheckpoints(data);
    loadStartpoints(data);
}
#endif

INCLUDE_ASM("path/pathsys", appendPaths__8cPathSysPCc);
#ifdef SKIP_ASM
void cPathSys::appendPaths(const char* fileName)
{
    if (Data) {
        delete[] Data;
    } else {
        loadPaths(fileName);
    }
    Data = 0;
    char* data = FILE_loadpack(fileName, 0);
    Data = data;
    int version;
    pathREAD_tInt32(&version, data);
    data += 4;
    data += loadAIPaths(data);
    loadTrackPaths(data);
}
#endif

INCLUDE_ASM("path/pathsys", purgePaths__8cPathSys);
#ifdef SKIP_ASM
// Frees the path arrays, and the path file if this system loaded it.
void cPathSys::purgePaths()
{
    delete[] AIPaths;
    AIPaths = 0;
    delete[] TrackPaths;
    TrackPaths = 0;
    if (Data != 0 && m_bIsFileLoaded) {
        delete[] Data;
    }
    Data = 0;
    m_bIsFileLoaded = false;
}
#endif

INCLUDE_ASM("path/pathsys", getTrackPath__8cPathSysi);
#ifdef SKIP_ASM
cTrackPath* cPathSys::getTrackPath(int index)
{
    return &TrackPaths[index];
}
#endif

INCLUDE_ASM("path/pathsys", getAIPath__8cPathSysi);
#ifdef SKIP_ASM
cAIPath* cPathSys::getAIPath(int index)
{
    return &AIPaths[index];
}
#endif

INCLUDE_ASM("path/pathsys", getNearResetPaths__C8cPathSysRC8t4VectorPP7cAIPathi);
#ifdef SKIP_ASM
int cPathSys::getNearResetPaths(const t4Vector& pos, cAIPath** pathList, int maxListLen) const
{
    return getNearAIPaths(pos, pathList, maxListLen, true);
}
#endif

INCLUDE_ASM("path/pathsys", getNearAIPaths__C8cPathSysRC8t4VectorPP7cAIPathib);
#ifdef SKIP_ASM
// Fills paths with up to maxListLen AI paths: first those position is within, then the nearest others.
// With resetOnly, paths that aren't reset paths are left out of the first pass and ranked as taken.
int cPathSys::getNearAIPaths(const t4Vector& pos, cAIPath** pathList, int maxListLen, bool onlyResetPaths) const
{
    if (NumAIPaths < maxListLen) {
        maxListLen = NumAIPaths;
    }
    float distances[200];
    int count = 0;
    int i;

    for (i = 0; i < NumAIPaths; i++) {
        distances[i] = AIPaths[i].getProximity(pos);
        if (onlyResetPaths && !AIPaths[i].IsResetPath) {
            distances[i] = 1.0e37f; // taken
        }
        if (distances[i] == 0.0f) {
            distances[i] = 1.0e37f;
            pathList[count] = &AIPaths[i];
            count++;
            if (count == maxListLen) {
                break;
            }
        }
    }

    for (; count < maxListLen; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumAIPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1.0e37f;
        pathList[count] = &AIPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", getNearTrackPaths__C8cPathSysRC8t4VectorPP10cTrackPathi);
#ifdef SKIP_ASM
int cPathSys::getNearTrackPaths(const t4Vector& pos, cTrackPath** pathList, int maxListLen) const
{
    int numWanted = maxListLen;
    if (NumTrackPaths < maxListLen) {
        numWanted = NumTrackPaths;
    }
    float distances[50];
    int count = 0;
    int i;

    for (i = 0; i < NumTrackPaths; i++) {
        distances[i] = TrackPaths[i].getProximity(pos);
        if (distances[i] == 0.0f) {
            distances[i] = 1.0e37f; // taken
            pathList[count] = &TrackPaths[i];
            count++;
            if (count == numWanted) {
                break;
            }
        }
    }

    for (; count < numWanted; count++) {
        float nearestDistance = distances[0];
        int nearest = 0;
        for (i = 1; i < NumTrackPaths; i++) {
            if (distances[i] < nearestDistance) {
                nearestDistance = distances[i];
                nearest = i;
            }
        }
        distances[nearest] = 1.0e37f;
        pathList[count] = &TrackPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", loadTrackPaths__8cPathSysPc);
#ifdef SKIP_ASM
int cPathSys::loadTrackPaths(char* p)
{
    char* start = p;
    cTrackPath*& paths = TrackPaths;
    int count;
    pathREAD_tInt32(&count, p);
    p += 4;
    NumTrackPaths = count;
    paths = new ("TrackPaths", 0, 0) cTrackPath[count];
    for (int i = 0; i < NumTrackPaths; i++) {
        p += TrackPaths[i].initPath(p);
    }
    return p - start;
}
#endif

INCLUDE_ASM("path/pathsys", loadAIPaths__8cPathSysPc);
#ifdef SKIP_ASM
int cPathSys::loadAIPaths(char* p)
{
    char* start = p;
    cAIPath*& paths = AIPaths;
    int count;
    pathREAD_tInt32(&count, p);
    p += 4;
    NumAIPaths = count;
    paths = new ("AIPaths", 0, 0) cAIPath[count];
    for (int i = 0; i < NumAIPaths; i++) {
        p += AIPaths[i].initPath(p);
    }
    return p - start;
}
#endif

INCLUDE_ASM("path/pathsys", getTrackPathIndex__C8cPathSysPC10cTrackPath);
#ifdef SKIP_ASM
// Returns the index of a track path, or -1 if it isn't one of them.
int cPathSys::getTrackPathIndex(const cTrackPath* path) const
{
    if (path) {
        for (int i = 0; i < NumTrackPaths; i++) {
            if (&TrackPaths[i] == path) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", getAIPathIndex__C8cPathSysPC7cAIPath);
#ifdef SKIP_ASM
// Returns the index of an AI path, or -1 if it isn't one of them.
int cPathSys::getAIPathIndex(const cAIPath* path) const
{
    if (path) {
        for (int i = 0; i < NumAIPaths; i++) {
            if (&AIPaths[i] == path) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("path/pathsys", isStartpoint__C8cPathSys14tPathStartTypei);
#ifdef SKIP_ASM
bool cPathSys::isStartpoint(tPathStartType type, int arg) const
{
    for (int i = 0; i < NumStartpoints; i++)
    {
        if (Startpoints[i].Type == type && Startpoints[i].Arg == arg)
        {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("path/pathsys", getStartpoint__C8cPathSys14tPathStartTypei);
#ifdef SKIP_ASM
// Falls back to the first start point when there's no exact one.
tPathStartpoint* cPathSys::getStartpoint(tPathStartType type, int arg) const
{
    for (int i = 0; i < NumStartpoints; i++)
    {
        if (Startpoints[i].Type == type && Startpoints[i].Arg == arg)
        {
            return &Startpoints[i];
        }
    }
    if (NumStartpoints > 0)
    {
        return Startpoints;
    }
    return 0;
}
#endif

INCLUDE_ASM("path/pathsys", getStartpointByIndex__8cPathSysi);
#ifdef SKIP_ASM
tPathStartpoint* cPathSys::getStartpointByIndex(int arg)
{
    if (NumStartpoints <= 0 || arg >= NumStartpoints || arg < 0) {
        return 0;
    }
    return &Startpoints[arg];
}
#endif

INCLUDE_ASM("path/pathsys", getNearestSessionPoint__C8cPathSysR8t3Vector);
#ifdef SKIP_ASM
int cPathSys::getNearestSessionPoint(t3Vector& pos) const
{
    float nearest = 10000000.0f;
    int sessionPoint = -1;
    for (int i = 0; i < NumStartpoints; i++) {
        if (Startpoints[i].Type == kPATH_START_Session && Startpoints[i].Arg != 0) {
            cBEMissionInterface* mission =
                static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
            if (mission->isSessionPoint(Startpoints[i].Arg,
                    SSXApp->getGame()->getSectionMan()->mBELocationID)) {
                t3Vector difference = Startpoints[i].Pos - pos;
                float distance = EA::Math::fSqrt(difference.Vector.X * difference.Vector.X + difference.Vector.Y * difference.Vector.Y
                    + difference.Vector.Z * difference.Vector.Z);
                if (distance < nearest) {
                    nearest = distance;
                    sessionPoint = Startpoints[i].Arg;
                }
            }
        }
    }
    return sessionPoint;
}
#endif

INCLUDE_ASM("path/pathsys", loadCheckpoints__8cPathSysPc);
#ifdef SKIP_ASM
// Reads a count, then each checkpoint's distance and time bonus; returns the bytes used.
int cPathSys::loadCheckpoints(char* p)
{
    char* start = p;
    cAIPath*& paths = AIPaths;
    int count;
    pathREAD_tInt32(&count, p);
    p += 4;
    for (int i = 0; i < count; i++) {
        pathREAD_float(&CheckpointList[i].DistanceLeft, p);
        p += 4;
        pathREAD_tInt32(&CheckpointList[i].TimeBonusSec, p);
        p += 4;
    }
    return p - start;
}
#endif

INCLUDE_ASM("path/pathsys", loadStartpoints__8cPathSysPc);
#ifdef SKIP_ASM
// Reads the start points, which stay in the file's data; returns the bytes used.
int cPathSys::loadStartpoints(char* p)
{
    char* start = p;
    int value;
    pathREAD_tInt32(&value, p);
    p += 4;
    Startpoints = reinterpret_cast<tPathStartpoint*>(p);
    NumStartpoints = value;
    for (int i = 0; i < NumStartpoints; i++) {
        pathREAD_tInt32(&Startpoints[i].Arg, p);
        p += 4;
        pathREAD_tInt32(&value, p);
        p += 4;
        pathREAD_t3Vector(&Startpoints[i].Pos, p);
        p += 0xC;
        pathREAD_t3Vector(&Startpoints[i].Dir, p);
        p += 0xC;
        int aiPathIndex;
        int trackPathIndex;
        pathREAD_tInt32(&aiPathIndex, p);
        p += 4;
        pathREAD_tInt32(&trackPathIndex, p);
        p += 4;
        Startpoints[i].Type = kPATH_START_Null;
        for (int type = 0; type < kPATH_START_Num; type++) {
            if (kPathStartToUID[type] == value) {
                Startpoints[i].Type = static_cast<tPathStartType>(type);
                break;
            }
        }
        Startpoints[i].InitAIPath = &AIPaths[aiPathIndex];
        Startpoints[i].InitTrackPath = &TrackPaths[trackPathIndex];
    }
    return p - start;
}
#endif

INCLUDE_RODATA("path/pathsys", _vt$18tSetupUnreadyEvent);

INCLUDE_RODATA("path/pathsys", _vt$16tSetupReadyEvent);

INCLUDE_RODATA("path/pathsys", D_00481438);

INCLUDE_RODATA("path/pathsys", _vt$10cTrackPath);

INCLUDE_RODATA("path/pathsys", D_00481478);

INCLUDE_ASM("path/pathsys", pathREAD_t3Vector__FP8t3VectorPCc);
#ifdef SKIP_ASM
void pathREAD_t3Vector(t3Vector* dest, const char* srcVect)
{
    if ((const char*)dest != srcVect)
    {
        MEM_copy(dest, srcVect, sizeof(t3Vector));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_tInt32__FPiPCc);
#ifdef SKIP_ASM
void pathREAD_tInt32(int* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(int));
    }
}
#endif

INCLUDE_ASM("path/pathsys", pathREAD_float__FPfPCc);
#ifdef SKIP_ASM
void pathREAD_float(float* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(float));
    }
}
#endif

INCLUDE_ASM("path/pathsys", func_0026BAA8__FPve);
#ifdef SKIP_ASM
void* func_0026BAA8(void* first, ...)
{
    return first;
}
#endif

INCLUDE_ASM("path/pathsys", func_0026BAE8);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours, the path editor's colours and the region
// type above. Its symbol and its $I stub (func_0026C438) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("path/pathsys", getStart__C5cPath);
#ifdef SKIP_ASM
t4Vector cPath::getStart() const return pos
{
    pos.Vector.X = Start.Vector.X;
    pos.Vector.Y = Start.Vector.Y;
    pos.Vector.Z = Start.Vector.Z;
    pos.Vector.W = 1.0f;
}
#endif

INCLUDE_ASM("path/pathsys", getAllEvents__5cPath);
#ifdef SKIP_ASM
tPathEventNode* cPath::getAllEvents()
{
    return Events;
}
#endif

INCLUDE_ASM("path/pathsys", getNumEvents__C5cPath);
#ifdef SKIP_ASM
int cPath::getNumEvents() const
{
    return NumEvents;
}
#endif

INCLUDE_ASM("path/pathsys", populateDataWithDefaults__5cPath);
#ifdef SKIP_ASM
void cPath::populateDataWithDefaults() {}
#endif

INCLUDE_ASM("path/pathsys", populateData__5cPathPcii);
#ifdef SKIP_ASM
void cPath::populateData(char* p, int id, int size) {}
#endif

INCLUDE_ASM("path/pathsys", getPathAttributes__C7cAIPath);
#ifdef SKIP_ASM
int cAIPath::getPathAttributes() const
{
    return PathAttributes;
}
#endif

INCLUDE_ASM("path/pathsys", getIsResetPath__C7cAIPath);
#ifdef SKIP_ASM
int cAIPath::getIsResetPath() const
{
    return IsResetPath;
}
#endif

INCLUDE_ASM("path/pathsys", getBaseDistanceLeft__C10cTrackPath);
#ifdef SKIP_ASM
float cTrackPath::getBaseDistanceLeft() const
{
    return BaseDistanceLeft;
}
#endif

INCLUDE_ASM("path/pathsys", func_0026C438);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
