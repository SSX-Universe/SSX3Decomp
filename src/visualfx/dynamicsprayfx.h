#ifndef VISUALFX_DYNAMICSPRAYFX_H
#define VISUALFX_DYNAMICSPRAYFX_H

#include "common.h"
#include "ai/rider.h"
#include "render/particle.h"
#include "object/particlenode.h"
#include "util/surfprop.h"

// One spray emitter's profile: a tParticleData and 0x10 more bytes (stride 0xE8 in the ctor and setupEmitters).
struct tUnknownSprayProfile {
    /* 0x00 */ tParticleData Data;
    /* 0xD8 */ float Unknown[4]; // [0..2] scale the rider velocity / ground normal in the emitter updates
};

// The snow spray particle profiles (July 17 name, from dynamicsprayfx.cpp and _vt$15cDynamicSprayFX$6cRider;
// not in the PSP build). Its ctor fills ten emitter profiles; the members aren't mapped yet.
// One of cRiderHandler's bases on the PS2. It derives from cRider virtually; its pointer to the shared cRider is
// at 0x0 (its in-charge ctor __15cDynamicSprayFXi builds the cRider at 0x130). 0x130 bytes without cRider.
class cDynamicSprayFX : virtual public cRider {
public:
    cDynamicSprayFX();
    virtual ~cDynamicSprayFX();
    // Named like the other rider FX bases' reset, update and render (no PSP or July 17 name): what
    // cRiderHandler::resetRiderFX, updateRiderFX and renderRiderFX call, in that order.
    void reset();
    void update();
    void render();
    // Unnamed: takes a landing (see docs/unnamed_symbols.md).
    void addLanding(const t4Vector& pos, const t4Vector& normal, int surface, float speed, int unknown);
    // Unnamed: sets up each emitter from its particle data (see docs/unnamed_symbols.md).
    void setupEmitters(); // descriptive name
    // Unnamed: set from the rider's view index (see docs/unnamed_symbols.md).
    void resizeForView();
    // Unnamed: sets 0x18 to 1, clears 0x20 and picks 0x24 at random (see docs/unnamed_symbols.md).
    void resetBlink();
    // Unnamed: nudges pos by two random offsets along 0x50 and 0x40 (see docs/unnamed_symbols.md).
    void jitterPosition(t4Vector& pos); // descriptive name
    void updateLOD(); // descriptive name
    void updateHipEmitter(); // updates emitter 9 from the hip skeleton position
    void updateSnowTrail(); // descriptive name
    void updateSnowBuildup(); // updates emitter 8
    void updateBreathPuffs(); // updates emitter 4
    void updateImpact(); // updates emitters 5 and 6 (landing impacts)
    void updateCloudySpray(); // updates emitter 7 (cloudy spray)
    void findBones(); // looks up the skeleton indices
    void updateRockSpray(); // updates emitter 3
    void updateChunkySpray(); // updates emitters 2 and 1 (chunky spray)
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14; // emitter 4's emission count (updateBreathPuffs)
    /* 0x18 */ int Unknown18; // emitter 4 blinks on while set
    /* 0x1C */ float Unknown1C; // emitter 4's glow, 0..1
    /* 0x20 */ float Unknown20; // emitter 4's blink timer
    /* 0x24 */ float Unknown24; // emitter 4's blink period; a random value in [0.4, 0.5) after resetBlink
    /* 0x28 */ cDynamicColourEmitter* Emitters; // ten emitters
    /* 0x2C */ tUnknownSprayProfile* Profiles; // ten, one per emitter
    /* 0x30 */ t4Vector Unknown30;
    /* 0x40 */ t4Vector Unknown40;
    /* 0x50 */ t4Vector Unknown50;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ char Unknown64[0x10];
    /* 0x74 */ float Unknown74; // last frame's speed
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int* Unknown7C; // skeleton indices
    /* 0x80 */ int Unknown80;
    /* 0x84 */ char Unknown84[0xC];
    /* 0x90 */ t4Vector Unknown90;
    /* 0xA0 */ t4Vector UnknownA0;
    /* 0xB0 */ int UnknownB0;
    /* 0xB4 */ float UnknownB4; // its sign picks the side emitter 7 sprays to
    /* 0xB8 */ float UnknownB8;
    /* 0xBC */ float UnknownBC;
    /* 0xC0 */ t4Vector UnknownC0;
    /* 0xD0 */ const tSurfData* UnknownD0; // the surface under the rider
    /* 0xD4 */ int UnknownD4;
    /* 0xD8 */ char UnknownD8[8];
    /* 0xE0 */ float UnknownE0;
    /* 0xE4 */ char UnknownE4[0xC];
    /* 0xF0 */ t4Vector UnknownF0; // the last landing position (addLanding)
    /* 0x100 */ t4Vector Unknown100; // the last landing normal
    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ char Unknown118[8];
    /* 0x120 */ float Unknown120;
    /* 0x124 */ bool Unknown124; // 1 when the rider's view index is not negative
    /* 0x128 */ int Unknown128;
    /* 0x12C */ float Unknown12C;
};

#endif /* VISUALFX_DYNAMICSPRAYFX_H */
