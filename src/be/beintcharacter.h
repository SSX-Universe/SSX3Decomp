#ifndef BE_BEINTCHARACTER_H
#define BE_BEINTCHARACTER_H

#include "common.h"
#include "be/beintplayer.h"

// Back-end interface for the characters' static data. Only the members decompiled so far are declared.
// Name strings for fields 10 to 29 (unnamed; see docs/unnamed_symbols.md).
extern char cheatCharacterDB[20][8];

// One character's name record (no source name). Size 0x88.
struct tUnknownCharacterNames {
    char Name[0x88];
};
extern tUnknownCharacterNames D_00530990[];

class cBECharacterInterface : public cBEInterface {
public:
    float getScale(int rider) const;
    virtual void submit();
    virtual void discard();
    cBECharacterInterface() : cBEInterface(kNoInit) {}
    static cBECharacterInterface* getThis();

    static cBECharacterInterface* instance;
    int getWeight(int rider);
    bool getIsGoofyFoot(int rider) const;
    const char* getShortName(int rider);
    const char* getName(int rider);
    // One of the character's name strings; field 0 is the one string IDs are built from.
    const char* getShortNameByCharacter(int character, int field);
    // The rider's nickname (cNickName); PS2-only, the PSP build has no counterpart.
    const char* getNickName(int rider);
};

#endif /* BE_BEINTCHARACTER_H */
