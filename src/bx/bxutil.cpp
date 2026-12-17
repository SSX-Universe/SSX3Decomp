#include "common.h"
#include "bx/bxutil.h"
#include "vector.h"
#include "eamath.h"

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

INCLUDE_ASM("bx/bxutil", UpdateFloatRange__FP12tSampleStatsf);
#ifdef SKIP_ASM
// Running statistics of the samples added (unnamed): their sum and sum of squares, the smallest and largest, and
// how many there are.
struct tSampleStats {
    /* 0x00 */ float Sum;
    /* 0x04 */ float SumOfSquares;
    /* 0x08 */ float Min;
    /* 0x0C */ float Max;
    /* 0x10 */ int Count;
};

void UpdateFloatRange(tSampleStats* stats, float sample)
{
    if (stats->Count == 0) {
        stats->Max = sample;
        stats->Min = sample;
    } else {
        if (sample < stats->Min) {
            stats->Min = sample;
        }
        if (stats->Max < sample) {
            stats->Max = sample;
        }
    }
    stats->Sum += sample;
    stats->SumOfSquares += sample * sample;
    stats->Count++;
}
#endif

INCLUDE_ASM("bx/bxutil", setPlaneFacing__FP8t4VectorN30);
#ifdef SKIP_ASM
// The plane through a point with a normal: w = -dot(normal, point). Inlined in the original.
static inline void SetPlane(t4Vector* out, const t4Vector& normal, const t4Vector& point)
{
    *out = normal;
    out->Vector.W = (normal * -1.0f) * point;
}

// Sets a half-space: the plane through point with the normal, flipped so that frontPoint ends up on its positive
// side (devvy: tSemiSpace_set).
void setPlaneFacing(t4Vector* out, t4Vector* normal, t4Vector* point, t4Vector* frontPoint)
{
    SetPlane(out, *normal, *point);
    if (*out * *frontPoint < 0.0f) {
        SetPlane(out, *normal * -1.0f, *point);
    }
}
#endif

INCLUDE_ASM("bx/bxutil", isSimilar__FRC8t4VectorT0);
#ifdef SKIP_ASM
// The plane's normal as a vector with w 0.
static inline t4Vector DropW(const t4Vector& plane)
{
    t4Vector v = plane;
    v.Vector.W = 0.0f;
    return v;
}

// Whether two planes (normal xyz, offset w) are nearly the same: the offsets agree (a zero one within 0.1, else a
// ratio of 0.999 to 1.001) and the normals' dot product is at least 0.999. Devvy: tSemiSpace_isSimilar.
bool isSimilar(const t4Vector& planeA, const t4Vector& planeB)
{
    float distA = planeA.Vector.W;
    if (distA == 0.0f) {
        if (EA::Math::fAbs(planeB.Vector.W) > 0.1f) {
            return false;
        }
    } else {
        float ratio = planeB.Vector.W / distA;
        if (ratio > 1.001f) {
            return false;
        }
        if (ratio < 0.999f) {
            return false;
        }
    }
    if (DropW(planeA) * DropW(planeB) < 0.999f) {
        return false;
    }
    return true;
}
#endif
