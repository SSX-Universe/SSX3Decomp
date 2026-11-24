#ifndef PATH_PATHSYS_H
#define PATH_PATHSYS_H

#include "common.h"

enum tPathStartType {
    kPATH_START_Null = 0,
    kPATH_START_Default = 1,
    kPATH_START_Session = 2,
    kPATH_START_Num = 3,
};

// A place a rider can start from. Only the members used by decompiled code are declared. Size 0x28.
struct tPathStartpoint {
    /* 0x00 */ int Arg;
    /* 0x04 */ tPathStartType Type;
    /* 0x08 */ char Unknown08[0x20];
};

// The track's paths and start points. The PS2 build starts with the start point list (the PSP build has
// dummy and debug data first). Only the members used by decompiled code are declared.
class cPathSys {
public:
    tPathStartpoint* getStartpoint(tPathStartType type, int arg) const;
    bool isStartpoint(tPathStartType type, int arg) const;

    /* 0x0 */ int NumStartpoints;
    /* 0x4 */ tPathStartpoint* Startpoints;
};

struct t3Vector;

// Copy a value out of path data.
void pathREAD_t3Vector(t3Vector* dest, const char* src);
void pathREAD_tInt32(int* dest, const char* src);
void pathREAD_float(float* dest, const char* src);

#endif /* PATH_PATHSYS_H */
