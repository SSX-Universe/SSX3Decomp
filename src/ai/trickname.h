#ifndef AI_TRICKNAME_H
#define AI_TRICKNAME_H

// A trick's name, packed into one bit field per part (narrower than the PSP build's 12 bytes). Size 0x8.
struct tTrickNameDef {
    unsigned int rail : 3;
    unsigned int railSpin : 4;
    unsigned int takeoff : 3;
    unsigned int orient : 2;
    unsigned int spin : 4;
    unsigned int reps : 3;
    unsigned int flip : 3;
    unsigned int special : 6;
    unsigned int postSpin : 4;
    unsigned int uberGrind : 3;
    unsigned int grab : 7;
    unsigned int toLate : 1;
    unsigned int lateGrab : 7;
    unsigned int handplant : 2;
    unsigned int press : 4;
    unsigned int land : 3;
    unsigned int monster : 5;
};

// A named "monster" trick: the parts a trick needs to count as it, and its points. Size 0x10.
struct tMonsterTrick {
    /* 0x0 */ int monster;
    /* 0x4 */ int points;
    /* 0x8 */ unsigned char orient;
    /* 0x9 */ unsigned char spin;
    /* 0xA */ unsigned char reps;
    /* 0xB */ unsigned char flip;
    /* 0xC */ unsigned char postSpin;
    /* 0xD */ unsigned char grab;
    /* 0xE */ unsigned char lateGrab;
};

// Writes a trick name into a buffer of the given size.
void gGenTrickName(char* name, const tTrickNameDef* trick, int size);
// Writes the name of the trick that a monster trick requires; an empty string for an unknown id.
void gGenMonsterTrickReqName(char* name, int id, int size);

#endif /* AI_TRICKNAME_H */
