#ifndef MAIN_GAMEMODE_H
#define MAIN_GAMEMODE_H

#include "common.h"

class cRandom;

// The game-mode random stream, kept apart from BXrandom and AIrandom.
extern cRandom GMrandom;

void GMsrand(unsigned int seed);
unsigned int GMrand();

#endif /* MAIN_GAMEMODE_H */
