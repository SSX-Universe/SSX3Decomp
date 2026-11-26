#ifndef BE_BEINTBAGT_H
#define BE_BEINTBAGT_H

#include "common.h"
#include "be/beintplayer.h"

// Back-end interface to the BAGT trick tables. Only the members decompiled so far are declared.
class cBEBAGTInterface : public cBEInterface {
public:
    cBEBAGTInterface() : cBEInterface(kNoInit) {}
    virtual void submit();
    virtual void discard();
    static cBEBAGTInterface* getThis();

    static cBEBAGTInterface* instance;
};

#endif /* BE_BEINTBAGT_H */
