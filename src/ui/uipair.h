#ifndef UI_UIPAIR_H
#define UI_UIPAIR_H

#include "common.h"

class cUIPair {
public:
    // Two flag bytes; the constructor keeps only their top two bits. Not in the PSP debug info, so the
    // names are descriptive.
    struct tAttrPair {
        tAttrPair();

        /* 0x0 */ unsigned char m_ucFlags1;
        /* 0x1 */ unsigned char m_ucFlags2;
    };
};

#endif /* UI_UIPAIR_H */
