#ifndef PATH_BASEPATH_H
#define PATH_BASEPATH_H

#include "common.h"
#include "vector.h"

// What happens at a point along a path (PSP values).
enum tPathEventType {
    PE_Null = 0,
    PE_FinishLine = 1,
    PE_Lap = 2,
    PE_Start = 3,
    PE_Shortcut = 4,
    PE_ShortcutOut = 5,
    PE_NearlyDone = 6,
    PE_OutOfGate = 7,
    PE_Tunnel = 8,
    PE_HalfWayPoint = 9,
    PE_End = 10,
    PE_Chapter = 11,
    PE_ResetZoneStart = 12,
    PE_DisableReset = 13,
    PE_ResetZoneEnd = 14,
    PE_Railslide = 15,
    PE_Jump = 16,
    PE_SpeedZone = 17,
    PE_UserFork = 18,
    PE_BoardPress = 19,
    PE_Fork = 20,
    PE_Num = 21,
};

// An event on a path. Size 0x10.
struct tPathEventNode {
    /* 0x0 */ tPathEventType Type;
    /* 0x4 */ int Arg;
    /* 0x8 */ float ParamStart;
    /* 0xC */ float ParamEnd;
};

// The ID each event type has in the path data.
extern int kEventTypeToUID[PE_Num];

// A path through the track. Only the members used by decompiled code are declared.
class cPath {
public:
    // One segment of the path: its direction and length. Size 0x10.
    struct tPathNode {
        /* 0x00 */ t3Vector Dir;
        /* 0x0C */ float Len;
    };

    void populateNode(char* data, tPathNode* node);
    void populateEvent(char* data, tPathEventNode* node);
};

#endif /* PATH_BASEPATH_H */
