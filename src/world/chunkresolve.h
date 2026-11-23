#ifndef WORLD_CHUNKRESOLVE_H
#define WORLD_CHUNKRESOLVE_H

#include "common.h"

struct tParticleVolumeRecord;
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

// A particle volume reference: an offset from the start of its mesh record until it's resolved.
union tParticleVolumeID {
    int m_iVolume;
    tParticleVolumeRecord* m_pVolume;
};

// The PSP build has m_ParticleVolumes at 0x24. Only the members used by decompiled code are declared.
struct tParticleMeshRecord {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ tParticleVolumeID m_ParticleVolumes;
};

// Turns the offsets in a loaded world chunk into pointers. Only the members used by decompiled code are
// declared.
class cChunkResolve {
public:
    bool resolveParticleMesh(tParticleMeshRecord* mesh);
    bool resolveChannel(tChannelRecord* channel, void* base);
};

#endif /* WORLD_CHUNKRESOLVE_H */
