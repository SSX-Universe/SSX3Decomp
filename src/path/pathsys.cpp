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

// The playback file paths cPlaybackMan builds from (no source names). Their strings are in this unit's .rodata
// block D_00481478 ("data\missions", "%s%s\%s_%08x.pb" and "|%s\playback.big").
extern char D_00481478[];
const char* kPlaybackPath = D_00481478 + 0xA0;
const char* kpPlaybackFileFormat = D_00481478 + 0xB0;
const char* kpPlaybackBigFile = D_00481478 + 0xC0;

INCLUDE_ASM("path/pathsys", getProximity__C5cPathRC8t4Vector);
#ifdef SKIP_ASM
float cPath::getProximity(const t4Vector& position) const
{
    float dx = 0.0f;
    float dy = 0.0f;
    float dz = 0.0f;
    if (position.x < MinBound.x) {
        dx = MinBound.x - position.x;
    } else if (position.x > MaxBound.x) {
        dx = position.x - MaxBound.x;
    }
    if (position.y < MinBound.y) {
        dy = MinBound.y - position.y;
    } else if (position.y > MaxBound.y) {
        dy = position.y - MaxBound.y;
    }
    if (position.z < MinBound.z) {
        dz = MinBound.z - position.z;
    } else if (position.z > MaxBound.z) {
        dz = position.z - MaxBound.z;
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
int cPath::getEventsInRange(float start, float end, tPathEventNode* events, int maxEvents)
{
    if (end < start) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < NumEvents; i++) {
        if (!(end < Events[i].ParamStart) && !(Events[i].ParamEnd < start)) {
            events[count++] = Events[i];
            if (count == maxEvents) {
                break;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", getPathPos__C5cPathfPb);
#ifdef SKIP_ASM
// Walks the segments until the distance falls inside one. Past the end it returns the last point, and clears
// the flag.
t4Vector cPath::getPathPos(float distance, bool* flag) const
{
    t4Vector pos(Start, 1.0f);
    if (flag) {
        *flag = true;
    }
    for (int i = 0;; i++) {
        const tPathNode* node = &Nodes[i];
        if (i == NumNodes) {
            if (flag) {
                *flag = false;
            }
            return pos;
        }
        float len = node->Len;
        if (distance < len) {
            return pos + t4Vector(node->Dir, 0.0f) * distance;
        }
        distance -= len;
        pos += t4Vector(node->Dir, 0.0f) * len;
    }
}
#endif

INCLUDE_ASM("path/pathsys", getLength__C5cPath);
#ifdef SKIP_ASM
float cPath::getLength() const
{
    float length = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        length += Nodes[i].Len;
    }
    return length;
}
#endif

INCLUDE_ASM("path/pathsys", isForkInPath__5cPathff);
#ifdef SKIP_ASM
bool cPath::isForkInPath(float start, float end)
{
    for (int i = 0; i < NumEvents; i++) {
        if (!(end < Events[i].ParamStart) && !(Events[i].ParamEnd < start)) {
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
    if (boxMax.x < MinBound.x) {
        return false;
    }
    if (boxMax.y < MinBound.y) {
        return false;
    }
    if (boxMin.x > MaxBound.x) {
        return false;
    }
    if (boxMin.y > MaxBound.y) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("path/pathsys", loadInjectedPaths__8cPathSysPc);
#ifdef SKIP_ASM
// Uses path data that is already in memory.
bool cPathSys::loadInjectedPaths(char* data)
{
    Data = data;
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
void cPathSys::loadPaths(const char* fileName)
{
    Data = FILE_loadpack(fileName, 0);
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
int cPathSys::getNearResetPaths(const t4Vector& position, cAIPath** paths, int maxListLen) const
{
    return getNearAIPaths(position, paths, maxListLen, true);
}
#endif

INCLUDE_ASM("path/pathsys", getNearAIPaths__C8cPathSysRC8t4VectorPP7cAIPathib);
#ifdef SKIP_ASM
// Fills paths with up to maxListLen AI paths: first those position is within, then the nearest others.
// With resetOnly, paths that aren't reset paths are left out of the first pass and ranked as taken.
int cPathSys::getNearAIPaths(const t4Vector& position, cAIPath** paths, int maxListLen, bool resetOnly) const
{
    if (NumAIPaths < maxListLen) {
        maxListLen = NumAIPaths;
    }
    float distances[200];
    int count = 0;
    int i;

    for (i = 0; i < NumAIPaths; i++) {
        distances[i] = AIPaths[i].getProximity(position);
        if (resetOnly && !AIPaths[i].IsResetPath) {
            distances[i] = 1.0e37f; // taken
        }
        if (distances[i] == 0.0f) {
            distances[i] = 1.0e37f;
            paths[count] = &AIPaths[i];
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
        paths[count] = &AIPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", getNearTrackPaths__C8cPathSysRC8t4VectorPP10cTrackPathi);
#ifdef SKIP_ASM
int cPathSys::getNearTrackPaths(const t4Vector& position, cTrackPath** paths, int maxListLen) const
{
    int numWanted = maxListLen;
    if (NumTrackPaths < maxListLen) {
        numWanted = NumTrackPaths;
    }
    float distances[50];
    int count = 0;
    int i;

    for (i = 0; i < NumTrackPaths; i++) {
        distances[i] = TrackPaths[i].getProximity(position);
        if (distances[i] == 0.0f) {
            distances[i] = 1.0e37f; // taken
            paths[count] = &TrackPaths[i];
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
        paths[count] = &TrackPaths[nearest];
    }
    return count;
}
#endif

INCLUDE_ASM("path/pathsys", loadTrackPaths__8cPathSysPc);
#ifdef SKIP_ASM
int cPathSys::loadTrackPaths(char* data)
{
    char* start = data;
    cTrackPath*& paths = TrackPaths;
    int count;
    pathREAD_tInt32(&count, data);
    data += 4;
    NumTrackPaths = count;
    paths = new ("TrackPaths", 0, 0) cTrackPath[count];
    for (int i = 0; i < NumTrackPaths; i++) {
        data += TrackPaths[i].initPath(data);
    }
    return data - start;
}
#endif

INCLUDE_ASM("path/pathsys", loadAIPaths__8cPathSysPc);
#ifdef SKIP_ASM
int cPathSys::loadAIPaths(char* data)
{
    char* start = data;
    cAIPath*& paths = AIPaths;
    int count;
    pathREAD_tInt32(&count, data);
    data += 4;
    NumAIPaths = count;
    paths = new ("AIPaths", 0, 0) cAIPath[count];
    for (int i = 0; i < NumAIPaths; i++) {
        data += AIPaths[i].initPath(data);
    }
    return data - start;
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
tPathStartpoint* cPathSys::getStartpointByIndex(int index)
{
    if (NumStartpoints <= 0 || index >= NumStartpoints || index < 0) {
        return 0;
    }
    return &Startpoints[index];
}
#endif

INCLUDE_ASM("path/pathsys", getNearestSessionPoint__C8cPathSysR8t3Vector);
#ifdef SKIP_ASM
int cPathSys::getNearestSessionPoint(t3Vector& position) const
{
    float nearest = 10000000.0f;
    int sessionPoint = -1;
    for (int i = 0; i < NumStartpoints; i++) {
        if (Startpoints[i].Type == kPATH_START_Session && Startpoints[i].Arg != 0) {
            cBEMissionInterface* mission =
                static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
            if (mission->isSessionPoint(Startpoints[i].Arg,
                    SSXApp->getGame()->getSectionMan()->mBELocationID)) {
                t3Vector difference = Startpoints[i].Pos - position;
                float distance = EA::Math::fSqrt(difference.x * difference.x + difference.y * difference.y
                    + difference.z * difference.z);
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
int cPathSys::loadCheckpoints(char* data)
{
    char* start = data;
    cAIPath*& paths = AIPaths;
    int count;
    pathREAD_tInt32(&count, data);
    data += 4;
    for (int i = 0; i < count; i++) {
        pathREAD_float(&CheckpointList[i].DistanceLeft, data);
        data += 4;
        pathREAD_tInt32(&CheckpointList[i].TimeBonusSec, data);
        data += 4;
    }
    return data - start;
}
#endif

INCLUDE_ASM("path/pathsys", loadStartpoints__8cPathSysPc);
#ifdef SKIP_ASM
// Reads the start points, which stay in the file's data; returns the bytes used.
int cPathSys::loadStartpoints(char* data)
{
    char* start = data;
    int value;
    pathREAD_tInt32(&value, data);
    data += 4;
    Startpoints = reinterpret_cast<tPathStartpoint*>(data);
    NumStartpoints = value;
    for (int i = 0; i < NumStartpoints; i++) {
        pathREAD_tInt32(&Startpoints[i].Arg, data);
        data += 4;
        pathREAD_tInt32(&value, data);
        data += 4;
        pathREAD_t3Vector(&Startpoints[i].Pos, data);
        data += 0xC;
        pathREAD_t3Vector(&Startpoints[i].Dir, data);
        data += 0xC;
        int aiPathIndex;
        int trackPathIndex;
        pathREAD_tInt32(&aiPathIndex, data);
        data += 4;
        pathREAD_tInt32(&trackPathIndex, data);
        data += 4;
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
    return data - start;
}
#endif

INCLUDE_RODATA("path/pathsys", _vt$18tSetupUnreadyEvent);

INCLUDE_RODATA("path/pathsys", _vt$16tSetupReadyEvent);

INCLUDE_RODATA("path/pathsys", D_00481438);

INCLUDE_RODATA("path/pathsys", _vt$10cTrackPath);

INCLUDE_RODATA("path/pathsys", D_00481478);

INCLUDE_ASM("path/pathsys", pathREAD_t3Vector__FP8t3VectorPCc);
#ifdef SKIP_ASM
void pathREAD_t3Vector(t3Vector* dest, const char* src)
{
    if ((const char*)dest != src)
    {
        MEM_copy(dest, src, sizeof(t3Vector));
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
    pos.x = Start.x;
    pos.y = Start.y;
    pos.z = Start.z;
    pos.w = 1.0f;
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
void cPath::populateData(char* data, int type, int size) {}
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
