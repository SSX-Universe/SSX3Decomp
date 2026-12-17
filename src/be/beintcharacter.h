#ifndef BE_BEINTCHARACTER_H
#define BE_BEINTCHARACTER_H

#pragma interface

#include "common.h"
#include "be/beintplayer.h"

// Back-end interface for the characters' static data. Only the members decompiled so far are declared.
// Name strings for fields 10 to 29 (unnamed; see docs/unnamed_symbols.md).

class cBECharacterInterface : public cBEInterface {
public:
    float getScale(int iRiderID) const;
    virtual void submit();
    virtual void discard();
    cBECharacterInterface() : cBEInterface(kNoInit) {}
    static cBECharacterInterface* getThis();

    static cBECharacterInterface* instance;
    int getWeight(int iRiderID);
    bool getIsGoofyFoot(int iRiderID) const;
    bool getIsFemale(int iRiderID) const; // PSP name
    // Unnamed (no PSP counterpart; see docs/unnamed_symbols.md): fields 0x4C-0x84 of the rider's record.
    const char* getBloodType(int rider);
    int getAge(int rider);
    const char* getHeight(int rider);
    const char* getNationality(int rider);
    int getVoiceID(int rider);
    const char* getShortName(int iRiderID);
    const char* getName(int iRiderID);
    // One of the character's name strings; field 0 is the one string IDs are built from.
    const char* getShortNameByCharacter(int character, int field);
    // The rider's nickname (cNickName); PS2-only, the PSP build has no counterpart.
    const char* getNickName(int rider);
};


// Out-of-line copies in inline/beintcharacter_15C6C8 (#pragma implementation).

inline void cBECharacterInterface::submit() {}

inline void cBECharacterInterface::discard() {}

#endif /* BE_BEINTCHARACTER_H */
