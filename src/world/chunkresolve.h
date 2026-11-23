#ifndef WORLD_CHUNKRESOLVE_H
#define WORLD_CHUNKRESOLVE_H

#include "common.h"

struct tParticleVolumeRecord;
struct tTextureFlipRecord;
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

// A texture flip (animated texture) reference: -1 for none until it's resolved.
union tTextureFlipID {
    int m_iTextureFlip;
    tTextureFlipRecord* m_pTextureFlip;
};

// A material. The flip data follows the record. Only the members used by decompiled code are declared.
struct tMaterialRecord {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ tTextureFlipID m_TextureFlip;
};

enum eNEWLightType {
    eNEWLight_Directional = 0,
    eNEWLight_Spot = 1,
    eNEWLight_Point = 2,
    eNEWLight_Ambient = 3,
    eNEWLight_Num = 4,
    eNEWLight_Unknown = 5,
};

// A light. The PS2 build has the flags before the type (the PSP build the other way round). Only the members
// used by decompiled code are declared.
struct tLightRecord {
    /* 0x00 */ int m_iIntersect[3];
    /* 0x0C */ unsigned int m_iFlags;
    /* 0x10 */ eNEWLightType m_eLightType;
    /* 0x14 */ float m_fIntensity;
    /* 0x18 */ float m_fRGBIntensity;
    /* 0x1C */ float m_fMaxDistance;
};

// Turns the offsets in a loaded world chunk into pointers. Only the members used by decompiled code are
// declared.
class cChunkResolve {
public:
    bool resolveParticleMesh(tParticleMeshRecord* mesh);
    bool resolveChannel(tChannelRecord* channel, void* base);
    bool resolveMaterial(tMaterialRecord* material);
    bool resolveLight(tLightRecord* light);
    bool unresolveLight(tLightRecord* light);
};

#endif /* WORLD_CHUNKRESOLVE_H */
