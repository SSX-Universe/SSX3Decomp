#ifndef OBJECT_EFFECTMODIFIER_H
#define OBJECT_EFFECTMODIFIER_H

#include "common.h"
#include "wscript/wscriptnulltype.h"
#include "render/particle.h"
#include "wscript/wscriptman.h"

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
    int getType();
    void update();
    void render();
    void writeToReplayFrame(cBxReplayFrame* data);

    static int ParticleCount;

    /* 0x010 */ t4Matrix Transform;
    /* 0x050 */ cStaticEmitter Emitter;
    /* 0x1E0 */ tParticleData* ParticleData;
    /* 0x1E4 */ bool Complete;
};

// What it takes to add a halo (PSP layout). Size 0x28.
struct tAddHaloData {
    tAddHaloData()
    {
        InstId.m_ID = 0xFFFFFFFF;
    }
    tAddHaloData(const WScriptNullType& null)
    {
        InstId.m_ID = 0xFFFFFFFF;
        Type = 0;
        Mesh = -1;
        ColourA = 1.0f;
        ColourR = 1.0f;
        ColourG = 1.0f;
        ColourB = 1.0f;
        Radius = 100.0f;
        Speed = 0;
        Null = null;
    }

    /* 0x00 */ tResourceID InstId;
    /* 0x04 */ int Type;
    /* 0x08 */ int Mesh;
    /* 0x0C */ float ColourA;
    /* 0x10 */ float ColourR;
    /* 0x14 */ float ColourG;
    /* 0x18 */ float ColourB;
    /* 0x1C */ float Radius;
    /* 0x20 */ int Speed;
    /* 0x24 */ WScriptNullType Null;
};

// The part of a halo effect that describes how it looks (PSP layout). Size 0x30.
struct cHaloModifierState {
    /* 0x00 */ t4Vector Color;
    /* 0x10 */ float Radius;
    /* 0x14 */ int Type;
    /* 0x18 */ int Mesh;
    /* 0x1C */ int Speed;
    /* 0x20 */ float Angle;
};

// A halo effect. Size 0x40.
class cHaloModifier : public cEffectModifier, public cHaloModifierState {
public:
    cHaloModifier(const tAddHaloData& data, tInstanceRecord* instance);
    cHaloModifier(cBxReplayFrame* data);
    ~cHaloModifier();

    static int HaloCount;
};

#endif /* OBJECT_EFFECTMODIFIER_H */
