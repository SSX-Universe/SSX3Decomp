#ifndef OBJECT_EFFECTMODIFIER_H
#define OBJECT_EFFECTMODIFIER_H

#include "common.h"
#include "render/particle.h"

struct tInstanceRecord;
class cBxReplayFrame;

// A link in an instance's effect list. Size 0xC, vtable pointer at 0x8.
class cEffectLink {
public:
    cEffectLink() {}
    virtual ~cEffectLink() { unlink(); }
    virtual int getType();
    virtual void fadeEffect();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    cEffectLink* getNext() const { return Next; }
    void clear()
    {
        Next = 0;
        Prev = 0;
    }
    void add(cEffectLink* link);
    void append(cEffectLink* link);
    void unlink();

    /* 0x0 */ cEffectLink* Next;
    /* 0x4 */ cEffectLink* Prev;
};

// An effect attached to an instance. Size 0x10.
class cEffectModifier : public cEffectLink {
public:
    cEffectModifier(tInstanceRecord* instance);
    cEffectModifier(cBxReplayFrame* data);
    ~cEffectModifier();
    virtual void update();
    virtual void render();
    virtual void signal(int signal, float value);
    virtual void writeToReplayFrame(cBxReplayFrame* data);

    static int EffectCount;

    /* 0xC */ tInstanceRecord* Instance;
};

struct tParticleData;

// A particle effect attached to an instance. Size 0x1F0 in the PSP build.
class cParticleModifier : public cEffectModifier {
public:
    cParticleModifier(tInstanceRecord* instance);
    cParticleModifier(tParticleData* data, tInstanceRecord* instance);
    cParticleModifier(cBxReplayFrame* data);
    ~cParticleModifier();
    void update();
    void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    static int ParticleCount;

    /* 0x010 */ t4Matrix Transform;
    /* 0x050 */ cStaticEmitter Emitter;
    /* 0x1E0 */ tParticleData* ParticleData;
    /* 0x1E4 */ bool Complete;
};

struct tAddHaloData;

// A halo effect. Size 0x40; only the constructor is declared.
class cHaloModifier : public cEffectModifier {
public:
    cHaloModifier(const tAddHaloData& data, tInstanceRecord* instance);

    /* 0x10 */ char Unknown10[0x30];
};

#endif /* OBJECT_EFFECTMODIFIER_H */
