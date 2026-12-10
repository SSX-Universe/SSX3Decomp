#include "common.h"
#include "bx/bxutil.h"

extern cRandom BXrandom;
extern cRandom AIrandom;
extern const unsigned int InitSeed[6];

INCLUDE_ASM("bx/bxutil", BXsrand__FUi);
#ifdef SKIP_ASM
void BXsrand(unsigned int seed)
{
    BXrandom.seed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", BXrand__Fv);
#ifdef SKIP_ASM
unsigned int BXrand()
{
    return BXrandom.random();
}
#endif

// Called _AIrand in the PSP build.
INCLUDE_ASM("bx/bxutil", _AIrand__Fv);
#ifdef SKIP_ASM
unsigned int _AIrand()
{
    return AIrandom.random();
}
#endif

INCLUDE_ASM("bx/bxutil", AIfrand__Fff);
#ifdef SKIP_ASM
// A float in [lo, hi): random mantissa bits with the exponent of 1.0 give a value in [1, 2).
float AIfrand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } v;

    v.i = (_AIrand() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (v.f - 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", AIrangernd__Fff);
#ifdef SKIP_ASM
// A float in [c - r, c + r).
float AIrangernd(float c, float r)
{
    return c + r * AIfrand(-1.0f, 1.0f);
}
#endif

INCLUDE_ASM("bx/bxutil", AIgetseed__FPUi);
#ifdef SKIP_ASM
void AIgetseed(unsigned int* seed)
{
    AIrandom.getSeed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", AIsetseed__FPUi);
#ifdef SKIP_ASM
void AIsetseed(unsigned int* seed)
{
    AIrandom.setSeed(seed);
}
#endif

INCLUDE_ASM("bx/bxutil", init__7cRandom);
#ifdef SKIP_ASM
void cRandom::init()
{
    MEM_copy(Seed, InitSeed, sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/bxutil", seed__7cRandomUi);
#ifdef SKIP_ASM
void cRandom::seed(unsigned int seed)
{
    unsigned long ax = seed;

    ax += 0xF22D0E56;
    Seed[0] = ax;
    ax += 0x96041893;
    Seed[1] = ax;
    ax += 0x3DF3B646;
    Seed[2] = ax;
    ax += 0x40DDE76D;
    Seed[3] = ax;
    ax += 0x97327AE1;
    Seed[4] = ax;
    ax += 0xD1A9FBE7;
    Seed[5] = ax;
}
#endif

INCLUDE_ASM("bx/bxutil", random__7cRandom);
#ifdef SKIP_ASM
// Adds the state to itself shifted by one word (carrying from word to word), then increments the
// state as a 192-bit counter.
unsigned int cRandom::random()
{
    unsigned int ax;
    unsigned int c = 0;

    ax = Seed[5] + Seed[4] + c;
    c = (ax < Seed[5] || ax < Seed[4]) ? 1 : 0;
    Seed[4] = ax;
    ax = ax + Seed[3] + c;
    c = ax < Seed[3];
    Seed[3] = ax;
    ax = ax + Seed[2] + c;
    c = ax < Seed[2];
    Seed[2] = ax;
    ax = ax + Seed[1] + c;
    c = ax < Seed[1];
    Seed[1] = ax;
    ax = ax + Seed[0] + c;
    c = ax < Seed[0];
    Seed[0] = ax;

    if (++Seed[5] == 0 && ++Seed[4] == 0 && ++Seed[3] == 0 && ++Seed[2] == 0 && ++Seed[1] == 0)
    {
        ++Seed[0];
        ++ax;
    }
    return ax;
}
#endif
