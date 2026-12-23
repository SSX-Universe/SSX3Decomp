#ifndef ANIMATION_GAMEANIMMAP_H
#define ANIMATION_GAMEANIMMAP_H

#include "common.h"
#include "animation/animsequencer.h"
#include "ai/rideranim.h"

// Maps the game's animation slots (tGameAnimDataID) to loaded animations. The PS2 build has 518 slots (kGAD_Num)
// (803 in the PSP build). Only the members used by decompiled code are declared.
class cAdfDataSource;

// The invalid animation, which unmapped slots hold: this unit's copy of the file static kAnimIDInvalid (PSP name;
// other units have their own copies, such as ai/all_in_one_ai's).
extern tAnimID kAnimIDInvalid;
// The animation ID that playWipeoutStuckAnim and flagEventWipeout pass to getAIAnimFrame (unnamed; small data,
// see docs/unnamed_symbols.md).
extern tAnimID D_004A4C08;
// The name hashes gameanimcmp compares, set while initMap sorts (see docs/unnamed_symbols.md).
extern unsigned int* gameanimcmphack;
// The name returned for an animation that no slot uses.
extern const char D_0048A4C0[];

// Two 64-bit flag sets (class unknown). Size 0x10.
struct tAnimChanFlags {
    // Unnamed (see docs/unnamed_symbols.md): move one bit of Unknown0 into Unknown8; test a bit of Unknown0.
    void moveFlag(int bit); // descriptive name
    bool isSet(int bit) const; // descriptive name

    /* 0x0 */ unsigned long Unknown0;
    /* 0x8 */ unsigned long Unknown8;
};

// qsort comparator for GameAnimSort: orders two slot numbers by gameanimcmphack's hashes (PSP name).
int gameanimcmp(const void* p0, const void* p1);
// A compiled-out printf-style function that returns its first argument (unnamed; see
// docs/unnamed_symbols.md).
char* func_003150B8(char* buffer, ...);

class cGameAnimMap {
public:
    // The slot names, in slot order (PSP name; the PSP table is longer).
    static const char* const GameAnimNames[kGAD_Num];
    cGameAnimMap();
    ~cGameAnimMap();
    // Hashes the slot names, sorts the slots by hash and unmaps every slot.
    void initMap();
    tAnimID getMap(int id) const { return GameAnimMap[id]; }
    // The game anim slot with this name hash, or -1 (binary search of GameAnimSort).
    int lookupGAD(unsigned int hash);
    void setMap(unsigned int hash, tAnimID animID);
    void remSource(cAdfDataSource* bank);
    // Unnamed (see docs/unnamed_symbols.md): the name of the first slot mapped to anim.
    const char* getAnimName(tAnimID anim);
    // Unnamed (see docs/unnamed_symbols.md).
    void addSource(int bankID, cAdfDataSource* bank);
    void testResolve();

    /* 0x0000 */ unsigned int GameAnimHashes[kGAD_Num];
    /* 0x0818 */ unsigned int GameAnimSort[kGAD_Num];
    /* 0x1030 */ tAnimID GameAnimMap[kGAD_Num];

    static cGameAnimMap* TheGameAnimMap;
};

// Each sequencer's priority (animation/gameanimmap; see docs/unnamed_symbols.md).
extern const int kSequencerPriority[6];

#endif /* ANIMATION_GAMEANIMMAP_H */
