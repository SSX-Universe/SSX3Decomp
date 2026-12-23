#ifndef PATH_PATHSYS_H
#define PATH_PATHSYS_H

#include "common.h"
#include "vector.h"
#include "path/basepath.h"

class cTrackPath;
class cAIPath;

// Where a position meets a path (PSP names and layout). Size 0x20.
struct tPathIntersectInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ float Param;
    /* 0x14 */ int NodeID;
};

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
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);
    t4Vector getResetPos(float& param) const; // PSP name
    bool isResetPermitted(float dist) const; // PSP name (psp_class order: right after getResetPos)
    int getPathAttributes() const;
    int getIsResetPath() const;
    /* 0x38 */ int PathAttributes;
    /* 0x3C */ int IsResetPath; // an int on the PSP too
};

// Centimetres per second to km/h (a PSP header inline).
inline float cps2kph(float cps) { return cps * 0.036f; }

// km/h to centimetres per second (a PSP header inline).
inline float kph2cps(float kph) { return kph * (100.0f / 3.6f); }

// A path's speed limit code in km/h: 1-6 give 20-120, anything else 0 (PSP inline; it takes a tSpeedLimit,
// whose PS2 values aren't confirmed).
inline int SpeedLimitConvert(int limit)
{
    if (limit == 1) {
        return 20;
    } else if (limit == 2) {
        return 40;
    } else if (limit == 3) {
        return 60;
    } else if (limit == 4) {
        return 80;
    } else if (limit == 5) {
        return 100;
    } else if (limit == 6) {
        return 120;
    }
    return 0;
}

// Unpacks an AI path's attribute word (PSP inline): a speed (bits 10 up, in tens), the speed rule (bits 4-6),
// the speed limit code (bits 7-9) and the easy, medium, hard and shortcut flags (bits 3 to 0).
inline void decodePathAttributes(int arg, int& score, int& speedtype, int& speedlimit, bool& isEasy,
                                 bool& isMedium, bool& isHard, bool& isShortcut)
{
    score = (arg >> 10) * 10;
    speedlimit = (arg >> 7) & 7;
    speedtype = (arg >> 4) & 7;
    isEasy = (arg >> 3) & 1;
    isMedium = (arg >> 2) & 1;
    isHard = (arg >> 1) & 1;
    isShortcut = arg & 1;
    if (speedlimit >= 9) {
        speedlimit = 0;
    }
}

// A track's main path. Size 0x3C; no members declared yet.
class cTrackPath : public cPath {
public:
    // Distances on the track path run back from the finish (BaseDistanceLeft); these overrides turn them around.
    virtual int getEventsInRange(float ldist, float hdist, tPathEventNode* events, int maxEvents);
    virtual bool isForkInPath(float ldist, float hdist);
    virtual void populateDataWithDefaults();
    virtual void populateData(char* p, int id, int size);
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
    void loadPaths(const char* fn);
    void removeInjectedPathFile();
    bool isPathfileLoaded();
    // Loads the AI and track paths of another path file over the current ones.
    void appendPaths(const char* fileName);
    tPathStartpoint* getStartpointByIndex(int arg);
    // The nearest session start point offered at the current location: its argument, or -1.
    int getNearestSessionPoint(t3Vector& pos) const;
    bool loadInjectedPaths(char* p);
    void resolvePaths();
    int loadStartpoints(char* p);
    int loadCheckpoints(char* p);
    int loadTrackPaths(char* p);
    int loadAIPaths(char* p);
    cAIPath* getAIPath(int index);
    cTrackPath* getTrackPath(int index);
    int getTrackPathIndex(const cTrackPath* path) const;
    int getAIPathIndex(const cAIPath* path) const;
    int getNearAIPaths(const t4Vector& pos, cAIPath** pathList, int maxListLen, bool onlyResetPaths) const;
    int getNearResetPaths(const t4Vector& pos, cAIPath** pathList, int maxListLen) const;
    // Fills paths with up to maxListLen track paths: first those position is within, then the nearest others.
    int getNearTrackPaths(const t4Vector& pos, cTrackPath** pathList, int maxListLen) const;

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
extern cPathSys gPaths;

struct t3Vector;

// Copy a value out of path data.
void pathREAD_t3Vector(t3Vector* dest, const char* srcVect);
void pathREAD_tInt32(int* dest, const char* src);
void pathREAD_float(float* dest, const char* src);

// The directory and path format of the playback file (PSP names; path/pathsys), and a playback file's path format
// and extension (unnamed; see docs/unnamed_symbols.md).
extern const char* kPlaybackPath;
extern const char* kPlaybackBigFmt;
extern const char* kpPlaybackFileFormat;

#endif /* PATH_PATHSYS_H */
