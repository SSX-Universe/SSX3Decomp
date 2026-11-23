#ifndef RENDER_PARTICLE_H
#define RENDER_PARTICLE_H

#include "common.h"
#include "vector.h"

// Base of the particle emitters whose particles are simulated each frame. Same offsets as the PSP build up
// to m_initialized; the PS2 bools are 4 bytes, so m_numSubEmitters is at 0x178 (PSP 0x174). Only the members
// used by decompiled code are declared.
class cBaseClass_DynamicEmitter {
public:
    void purge(bool full);

    /* 0x000 */ char Unknown000[0x170];
    /* 0x170 */ bool m_initialized;
    /* 0x174 */ bool m_enabled;
    /* 0x178 */ int m_numSubEmitters;
    /* 0x17C */ int m_subEmitterId;
    /* 0x180 */ char Unknown180[0x20]; // m_boundBox
    /* 0x1A0 */ t4Vector* m_positions;
    /* 0x1A4 */ t4Vector* m_velocities;
};

// A dynamic emitter whose particles each have a colour.
class cDynamicColourEmitter : public cBaseClass_DynamicEmitter {
public:
    void purge(bool full);

    /* 0x1A8 */ char Unknown1A8[0x5C];
    /* 0x204 */ t4Vector* m_colours;
};

#endif /* RENDER_PARTICLE_H */
