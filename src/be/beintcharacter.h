#ifndef BE_BEINTCHARACTER_H
#define BE_BEINTCHARACTER_H

#include "common.h"
#include "be/beintplayer.h"

// Back-end interface for the characters' static data. Only the members decompiled so far are declared.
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
    const char* func_0014EEC8(int character, int field);
};

#endif /* BE_BEINTCHARACTER_H */
