#ifndef PATH_PATHSYS_H
#define PATH_PATHSYS_H

#include "common.h"
#include "vector.h"
#include "path/basepath.h"

class cTrackPath;
class cAIPath;

enum tPathStartType {
    kPATH_START_Null = 0,
    kPATH_START_Default = 1,
    kPATH_START_Session = 2,
    kPATH_START_Num = 3,
};

// The ID each start point type has in the path data.
extern int kPathStartToUID[kPATH_START_Num];

// A place a rider can start from. Only the members used by decompiled code are declared. Size 0x28.
struct tPathStartpoint {
    /* 0x00 */ int Arg;
    /* 0x04 */ tPathStartType Type;
    /* 0x08 */ t3Vector Pos;
    /* 0x14 */ t3Vector Dir;
    /* 0x20 */ cTrackPath* InitTrackPath;
    /* 0x24 */ cAIPath* InitAIPath;
};

// An AI rider's path. Size 0x40 (the PS2 build frees the array without destructors).
class cAIPath : public cPath {
public:
    t4Vector getResetPos(float& dist) const; // PSP name
    int getPathAttributes() const;
    int getIsResetPath() const;
    /* 0x38 */ int PathAttributes;
    /* 0x3C */ bool IsResetPath;
};

// A track's main path. Size 0x3C; no members declared yet.
class cTrackPath : public cPath {
public:
    // The only override declared so far, so the vtable (0x00481448) lives with its definition, elsewhere.
    virtual void populateData(char* data, int type, int size);
    float getBaseDistanceLeft() const;
    float getFinishLineParam(); // PSP name; -1 when the path has no finish line

    /* 0x38 */ float BaseDistanceLeft;
};

// A checkpoint along the track. Size 0x8.
struct tPathCheckpoint {
    /* 0x0 */ int TimeBonusSec;
    /* 0x4 */ float DistanceLeft;
};

// The track's paths and start points. The PS2 build starts with the start point list (the PSP build has
// dummy and debug data first). Only the members used by decompiled code are declared.
class cPathSys {
public:
    tPathStartpoint* getStartpoint(tPathStartType type, int arg) const;
    bool isStartpoint(tPathStartType type, int arg) const;
    void purgePaths();
    void loadPaths(const char* fileName);
    void removeInjectedPathFile();
    bool isPathfileLoaded();
    // Loads the AI and track paths of another path file over the current ones.
    void appendPaths(const char* fileName);
    tPathStartpoint* getStartpointByIndex(int index);
    // The nearest session start point offered at the current location: its argument, or -1.
    int getNearestSessionPoint(t3Vector& position) const;
    bool loadInjectedPaths(char* data);
    void resolvePaths();
    int loadStartpoints(char* data);
    int loadCheckpoints(char* data);
    int loadTrackPaths(char* data);
    int loadAIPaths(char* data);
    cAIPath* getAIPath(int index);
    cTrackPath* getTrackPath(int index);
    int getTrackPathIndex(const cTrackPath* path) const;
    int getAIPathIndex(const cAIPath* path) const;
    int getNearAIPaths(const t4Vector& position, cAIPath** paths, int maxPaths, bool resetOnly) const;
    int getNearResetPaths(const t4Vector& position, cAIPath** paths, int maxPaths) const;
    // Fills paths with up to maxPaths track paths: first those position is within, then the nearest others.
    int getNearTrackPaths(const t4Vector& position, cTrackPath** paths, int maxPaths) const;

    /* 0x00 */ int NumStartpoints;
    /* 0x04 */ tPathStartpoint* Startpoints;
    /* 0x08 */ int NumAIPaths;
    /* 0x0C */ cAIPath* AIPaths;
    /* 0x10 */ int NumTrackPaths;
    /* 0x14 */ cTrackPath* TrackPaths;
    /* 0x18 */ tPathCheckpoint CheckpointList[6];
    /* 0x48 */ char* Data;
    /* 0x4C */ bool m_bIsFileLoaded;
};

// The game's path system (unnamed global).
extern cPathSys D_004D33A0;

struct t3Vector;

// Copy a value out of path data.
void pathREAD_t3Vector(t3Vector* dest, const char* src);
void pathREAD_tInt32(int* dest, const char* src);
void pathREAD_float(float* dest, const char* src);

#endif /* PATH_PATHSYS_H */
