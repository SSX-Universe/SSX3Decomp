#ifndef BE_BERULES_H
#define BE_BERULES_H

#pragma interface

#include "common.h"

// The rule options. Type and getter names are the PSP build's; the PSP debug info doesn't name the flag bits, so
// they are named after the getters that read them. The PS2 keeps two bragging-rights records (four on the PSP).
struct tBEBraggingRights {
    /* 0x0 */ unsigned int FastRecovery : 1;
    /* 0x0 */ unsigned int Level1Character : 1;
    /* 0x0 */ unsigned int HalfPoints : 1;
    /* 0x0 */ unsigned int StartFullBoost : 1;
    /* 0x0 */ unsigned int NoUberTricks : 1;
    /* 0x0 */ unsigned int LooseAdrenalin : 1;
    /* 0x4 */ int StartingPoints;
    /* 0x8 */ int HeadStartSecs;
};

struct tBEMyRules {
    /* 0x0 */ unsigned int UnlimitedBoost : 1;
    /* 0x0 */ unsigned int NoUberRails : 1;
    /* 0x0 */ unsigned int UnknownBits2 : 1;
    /* 0x0 */ unsigned int NoBoost : 1;
    /* 0x0 */ unsigned int KOBoostOnly : 1;
    /* 0x0 */ unsigned int NoKnockdowns : 1; // the "No Knockdowns" custom rule (kT_11NoKnockdowns)
    /* 0x0 */ unsigned int UnknownBit6 : 1; // the online challenge popup sets bits 6-8
    /* 0x0 */ unsigned int UnknownBit7 : 1;
    /* 0x0 */ unsigned int UnknownBit8 : 1;
    /* 0x0 */ unsigned int NoCheckPoints : 1;
    /* 0x4 */ int AIHeadStartSecs;
};

struct tBERuleOptionDB {
    /* 0x00 */ tBEBraggingRights Bragging[2];
    /* 0x18 */ tBEMyRules MyRules;
};

class cBERules {
public:
    cBERules() { reset(); } // PSP constructor (the global gBERules)
    static bool getNoBoost() { return mRules.MyRules.NoBoost; }
    static bool getUnlimitedBoost() { return mRules.MyRules.UnlimitedBoost; }
    static bool getKOBoostOnly() { return mRules.MyRules.KOBoostOnly; }
    static bool getNoUberRails() { return mRules.MyRules.NoUberRails; }
    static bool getNoCheckPoints() { return mRules.MyRules.NoCheckPoints; }
    static bool getStartFullBoost(int player) { return mRules.Bragging[player].StartFullBoost; }
    static bool getLooseAdrenalin(int player) { return mRules.Bragging[player].LooseAdrenalin; }
    static bool getFastRecovery(int player) { return mRules.Bragging[player].FastRecovery; }
    static bool getLevel1Character(int player) { return mRules.Bragging[player].Level1Character; }
    static bool getHalfPoints(int player) { return mRules.Bragging[player].HalfPoints; }
    static bool getNoUberTricks(int player) { return mRules.Bragging[player].NoUberTricks; }
    static int getStartingPoints(int player) { return mRules.Bragging[player].StartingPoints; }
    // Unnamed bits 2 and 5.
    static bool getUnknownBit2() { return mRules.MyRules.UnknownBits2; }
    static bool getNoKnockdowns() { return mRules.MyRules.NoKnockdowns; }
    // Unnamed bits 6-8 (the script icons).
    static bool getUnknownBit6() { return mRules.MyRules.UnknownBit6; }
    static bool getUnknownBit7() { return mRules.MyRules.UnknownBit7; }
    static bool getUnknownBit8() { return mRules.MyRules.UnknownBit8; }
    static int getPlayerStartDelaySecs(int player);
    static int getAIStartDelaySecs();
    static int getMaxDelaySecs();
    // Unnamed (see docs/unnamed_symbols.md): whether any rule, or any of the player's bragging rights, is set.
    static bool hasModifiedRules(int player);
    static void reset();
    // Unnamed (see docs/unnamed_symbols.md): swaps the two players' bragging rights.
    static void swapBraggingRights();

    static tBERuleOptionDB mRules;
};


// Out-of-line copies in inline/berules_15C228 (#pragma implementation).
// These use string literals, static data or other headers, so the real build (which links every function
// from asm) only gets the declarations (docs/data_sections.md).
#ifdef SKIP_ASM
#include "realmem.h"

inline void cBERules::reset()
{
    MEM_fill(&mRules, 0, sizeof(mRules));
}
#endif

#endif /* BE_BERULES_H */
