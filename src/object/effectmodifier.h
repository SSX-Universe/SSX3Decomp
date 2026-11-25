#ifndef OBJECT_EFFECTMODIFIER_H
#define OBJECT_EFFECTMODIFIER_H

#include "common.h"

struct tInstanceRecord;
class cBxReplayFrame;

// A link in an instance's effect list. Size 0xC, vtable pointer at 0x8.
class cEffectLink {
public:
    cEffectLink() {}
    virtual ~cEffectLink() { unlink(); }
    void add(cEffectLink* link);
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

    static int EffectCount;

    /* 0xC */ tInstanceRecord* Instance;
};

#endif /* OBJECT_EFFECTMODIFIER_H */
