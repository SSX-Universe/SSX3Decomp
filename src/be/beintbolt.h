#ifndef BE_BEINTBOLT_H
#define BE_BEINTBOLT_H

#include "common.h"
#include "be/beintplayer.h"
#include "be/bedbbolt.h"

// Back-end interface to the bolt-ons. The class name comes from the July 17 prototype's "BEBoltInt"
// allocation tag and source/be/beintbolt.cpp assert strings. Only what decompiled code uses is declared.
class cBEBoltInterface : public cBEInterface {
public:
    cBEBoltInterface() : cBEInterface(kNoInit) {}
    // Creates the interface on first use (tag "BEBoltInt"); the instance is D_004A11C8.
    static cBEBoltInterface* getThis();
    int func_0014B2F8(int charID); // how many of the character's bolts have Unknown01 clear
    int func_0014B378(int charID, tUnknownCharBolt* list);
    const char* func_0014B700(int charID); // the character's icon file
    void func_0014BD78();
    void func_0014BD98(); // cGame::load calls it on the interface
    static cUnknownBoltDB* func_0014BDB8();
    static void func_0014BDC8(int charID, int boltID, int value);
    static void func_0014BE00(int charID, int boltID, int value);
    static void func_0014BE38(int charID, int boltID, int value);
    // Members that work on a career's bolt-on slots (first declared on a placeholder class, tUnknownBEInterface9).
    cBEProfileLib* func_0014AD28(int profile, int character); // the career record
    int func_0014B478(int profile, int character);
    int func_0014B560(int profile, int category, int item, int unknown); // an item's price
    // Writes the bolt-on's model file name to path (256 bytes).
    bool func_0014B988(int profile, int character, struct tUnknownCharBolt* bolt, char* path);
    // Unnamed (see docs/unnamed_symbols.md): a rider's profile index and character.
    static int func_0014AC30(int rider);
    static int func_0014AC50(int rider);
    int func_0014B7A8(int profile, int character, char* paths); // returns how many 256-byte paths it wrote
    int func_0014B920(int rider, char* paths);
    bool func_0014BBA0(int rider, struct tUnknownCharBolt* bolt, char* path);
    void func_0014AEA8(int profile, int category);
    int func_0014AC70(int rider, int* character); // returns the rider's profile index
    // Puts back a saved copy of a career's slots.
    void func_0014ACB0(int profile, int character, const tBEProfileSlot* slots);
    void func_0014ACF8(int profile, int character);
    cBEProfileLib* func_0014AD50(int rider);
    tBEProfileSlot* func_0014ADA8(int profile, int character, int index);
    tBEProfileSlot* func_0014ADD8(int rider, int index);
    tBEProfileSlot* func_0014AE28(int profile, int character, int* count); // all slots
    tBEProfileSlot* func_0014AE60(int rider, int* count);
    void func_0014AF10();
    bool func_0014B0F0(int profile, int character, int boltID); // toggles the bolt-on
    int func_0014B170(int profile, int character, int id, int mask);
    int func_0014B1B0(int rider, int id, int mask);
    int func_0014B218(int profile, int character, int mask, tBEProfileSlot* list);
    int func_0014B290(int profile, int character, int mask);
    int func_0014BC18(int profile, int character, char* paths);
    bool func_0014AFB0(int profile, int category, int item, bool equip);
};

#endif /* BE_BEINTBOLT_H */
