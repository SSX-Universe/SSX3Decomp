#ifndef BX_BXUTIL_H
#define BX_BXUTIL_H

#include "common.h"

extern "C" void MEM_copy(void* dest, const void* source, int count);

// Pseudo-random number generator: a 192-bit add-with-carry state. The game keeps one per stream
// (BXrandom, AIrandom, GMrandom) so replays and network games can save and restore each one.
class cRandom {
public:
    cRandom() { init(); }

    void init();
    void seed(unsigned int seed);
    unsigned int random();

    void getSeed(unsigned int* seed) { MEM_copy(seed, Seed, sizeof(Seed)); }
    void setSeed(unsigned int* seed) { MEM_copy(Seed, seed, sizeof(Seed)); }

    /* 0x00 */ unsigned int Seed[6];
};

void BXsrand(unsigned int seed);
unsigned int BXrand();
unsigned int AIrand();
float AIfrand(float lo, float hi);
float AIrangernd(float c, float r);
void AIgetseed(unsigned int* seed);
void AIsetseed(unsigned int* seed);

#endif /* BX_BXUTIL_H */
