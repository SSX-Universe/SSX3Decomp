#ifndef BE_BEINTSTAT_H
#define BE_BEINTSTAT_H

#include "common.h"
#include "be/beintplayer.h"

// The back end's statistics interface. Size 0x10. Only what decompiled code uses is declared.
class cBEStatInterface : public cBEInterface {
public:
    virtual void submit();
    virtual void discard();

    static cBEStatInterface* getThis();

    static cBEStatInterface* instance;
};

#endif /* BE_BEINTSTAT_H */
