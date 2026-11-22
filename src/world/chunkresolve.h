#ifndef WORLD_CHUNKRESOLVE_H
#define WORLD_CHUNKRESOLVE_H

#include "common.h"

struct tSegmentRecord;

// A segment reference in a loaded chunk: a file offset until it's resolved into a pointer.
union tSegmentID {
    int m_iSegment;
    tSegmentRecord* m_pSegment;
};

// Size 0x8.
struct tChannelRecord {
    /* 0x0 */ int m_NumSegments;
    /* 0x4 */ tSegmentID m_Segments;
};

// Turns the offsets in a loaded world chunk into pointers. Only the members used by decompiled code are
// declared.
class cChunkResolve {
public:
    bool resolveChannel(tChannelRecord* channel, void* base);
};

#endif /* WORLD_CHUNKRESOLVE_H */
