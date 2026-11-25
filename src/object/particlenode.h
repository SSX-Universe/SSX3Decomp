#ifndef OBJECT_PARTICLENODE_H
#define OBJECT_PARTICLENODE_H

#include "common.h"

// A particle effect made of several emitters. Only what decompiled code uses is declared.
class cMultiParticle {
public:
    ~cMultiParticle();
};

// The multi-particle effects in play. Size 0x10.
class cMultiParticleMan {
public:
    void reset();

    /* 0x0 */ cMultiParticle* Particles[4];
};

#endif /* OBJECT_PARTICLENODE_H */
