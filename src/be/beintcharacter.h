#ifndef BE_BEINTCHARACTER_H
#define BE_BEINTCHARACTER_H

#include "common.h"

// Back-end interface for the characters' static data. Only the members decompiled so far are declared.
class cBECharacterInterface {
public:
    int getWeight(int rider);
};

#endif /* BE_BEINTCHARACTER_H */
