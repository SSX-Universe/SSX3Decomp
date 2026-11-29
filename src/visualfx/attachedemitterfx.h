#ifndef VISUALFX_ATTACHEDEMITTERFX_H
#define VISUALFX_ATTACHEDEMITTERFX_H

#include "common.h"
#include "render/particle.h"

class cAnimModel;
class cRider;
class cFERider;

// One entry of the emitter type table (no source name). Size 0x110; it starts with the particle data.
struct tUnknownAttachedEmitterType {
    /* 0x000 */ char Unknown000[0x110];
};

// The emitter type table (20 entries) and the number of cAttachedEmitterFX objects using it.
extern tUnknownAttachedEmitterType* D_004A3BB0;
extern int D_004A3BB4;

// Load the emitter type data; each is defined in its own _Unknown unit.
void func_002F83B0();
void func_002F9838();
// Empty on the PS2; each is defined in its own _Unknown unit.
void func_002F8FF8();
void func_002FA5F8();

// A dynamic emitter attached to a rider. The name is the retail allocation tag. Size 0x210.
class cAttachedDynamicEmitter : public cDynamicEmitter {
public:
    cAttachedDynamicEmitter();
    virtual ~cAttachedDynamicEmitter();

    /* 0x200 */ int Unknown200; // set from the second argument of func_002F2130
    /* 0x204 */ int Unknown204; // 1 while func_002F2268 has set it
    /* 0x208 */ int Unknown208;
    /* 0x20C */ tUnknownAttachedEmitterType* mType;
};

// The emitters attached to one rider (or front-end rider). The name is the retail allocation tag. Size 0xA8.
class cAttachedEmitterFX {
public:
    cAttachedEmitterFX(cRider* rider);
    cAttachedEmitterFX(cFERider* rider);
    virtual ~cAttachedEmitterFX();
    void func_002F18D8(); // takes a reference on the type table and clears the emitters
    void func_002F19F0(cAnimModel* model);
    void func_002F1A00();
    void func_002F2088(); // renders the emitters
    int func_002F2130(int type, int unknown); // starts an emitter of the type; returns its slot or -1
    void func_002F2218(int slot);             // deletes the emitter in the slot
    void func_002F2268(int slot);
    void func_002F2280(int slot);
    void func_002F2298(int slot);
    void func_002F22B0(int slot);
    void func_002F22C8(); // looks up the bone indices

    /* 0x00 */ int mBonesFound;
    /* 0x04 */ int mBoneIndices[26];
    /* 0x6C */ cAttachedDynamicEmitter* mEmitters[10];
    /* 0x94 */ cAnimModel* mAnimModel;
    /* 0x98 */ cRider* mRider;
    /* 0x9C */ cFERider* mFERider;
    /* 0xA0 */ int UnknownA0;
    /* 0xA4 */ // vtable pointer (0x004881D0)
};

// Load and free the emitter type table.
void func_002F17D0();
void func_002F1810();

#endif /* VISUALFX_ATTACHEDEMITTERFX_H */
