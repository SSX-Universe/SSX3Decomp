#ifndef BE_BEINTBOLT_H
#define BE_BEINTBOLT_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbbolt.h"

// Back-end interface to the bolt-ons. The class name comes from the July 17 prototype's "BEBoltInt"
// allocation tag and source/be/beintbolt.cpp assert strings. Only what decompiled code uses is declared.
class cBEBoltInterface : public cBEInterface {
public:
    int func_0014B2F8(int charID); // how many of the character's bolts have Unknown01 clear
    int func_0014B378(int charID, tUnknownCharBolt* list);
    const char* func_0014B700(int charID); // the character's icon file
    static void func_0014BD78();
    void func_0014BD98(); // cGame::load calls it on the interface
    static cUnknownBoltDB* func_0014BDB8();
    static void func_0014BDC8(int charID, int boltID, int value);
    static void func_0014BE00(int charID, int boltID, int value);
    static void func_0014BE38(int charID, int boltID, int value);
};

#endif /* BE_BEINTBOLT_H */
