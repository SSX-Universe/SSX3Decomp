#ifndef OBJECT_PARTICLENODE_H
#define OBJECT_PARTICLENODE_H

#include "common.h"
#include "vector.h"
#include "object/movenode.h"
#include "object/instancenode.h"

// A particle effect's parameters (PSP names; only the members used by decompiled code are declared). Size
// 0xD8 (the size cParticleModifier saves to a replay).
struct tParticleData {
    /* 0x00 */ int NumParticles;
    /* 0x04 */ int NumBlur;
    /* 0x08 */ float Duration; // negative plays forever
    /* 0x0C */ float Damp;
    /* 0x10 */ char Unknown10[0x4];
    /* 0x14 */ float Life;
    /* 0x18 */ char Unknown18[0x4];
    /* 0x1C */ float LifeR;
    /* 0x20 */ float BlurStep;
    /* 0x24 */ char Unknown24[0x24];
    /* 0x48 */ float VelX;
    /* 0x4C */ float VelY;
    /* 0x50 */ float VelZ;
    /* 0x54 */ char Unknown54[0x24];
    /* 0x78 */ float ForceX;
    /* 0x7C */ float ForceY;
    /* 0x80 */ float ForceZ;
    /* 0x84 */ char Unknown84[0x40];
    /* 0xC4 */ int TextureId;
    /* 0xC8 */ int BlendMode;
    /* 0xCC */ char UnknownCC[0x4];
    /* 0xD0 */ int NumFlipTextures;
    /* 0xD4 */ float FlipTextureRate;
};

// What a particle node is made from; the same layout as tAddParticleData.
struct tMakeParticleData : public tAddParticleData {
};

// A moving node that emits particles.
class cParticleNode : public cMoveNode {
public:
    cParticleNode(const int id, tInstanceRecord* instance, tMakeParticleData* data, cInstanceNode* oldNode);
    cParticleNode(const int id, cBxReplayFrame* data);
    virtual ~cParticleNode();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
};

// A particle effect made of several emitters. Only what decompiled code uses is declared.
class cStaticEmitter;
struct tResourceID;

class cMultiParticle {
public:
    cMultiParticle(tParticleData* data, int maxInst);
    cMultiParticle(cBxReplayFrame* data);
    void setupMultiParticle();
    ~cMultiParticle();
    void unloadSection(unsigned int sectionId);
    void writeToReplayFrame(cBxReplayFrame* data);
    void update();
    void render();
    void remInst(tResourceID resourceID);
    void addInst(tResourceID resourceID);

    /* 0x00 */ int MaxInst;
    /* 0x04 */ int NumInst;
    /* 0x08 */ tParticleData* Particle;
    /* 0x0C */ tResourceID* InstIds;
    /* 0x10 */ cStaticEmitter* Emitter;
    /* 0x20 */ tBoundBox BoundBox;
    /* 0x40 */ t4Vector Offset;
};

// The multi-particle effects in play. Size 0x10.
class cMultiParticleMan {
public:
    cMultiParticleMan();
    ~cMultiParticleMan();
    void reset();
    void update();
    void render();
    void remInst(int index, tResourceID resourceID);
    void unloadSection(unsigned int sectionId);
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);
    void addParticle(int index, tParticleData* data, int maxInst);
    void addInst(int index, tResourceID resourceID);

    /* 0x0 */ cMultiParticle* Particles[4];

    static cMultiParticleMan* TheMultiParticleMan;
};

#endif /* OBJECT_PARTICLENODE_H */
