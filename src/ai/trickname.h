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

#endif /* AI_TRICKNAME_H */
