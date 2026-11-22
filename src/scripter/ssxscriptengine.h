#ifndef SCRIPTER_SSXSCRIPTENGINE_H
#define SCRIPTER_SSXSCRIPTENGINE_H

#include "common.h"

// A loaded script data bank. Size 0x54.
struct tSSXScriptBankInfo {
    void Clear();

    /* 0x00 */ void* dataBankHandle;
    /* 0x04 */ int dataIdentifier;  // -1 when unused
    /* 0x08 */ int asyncHandle;
    /* 0x0C */ bool dynamicMem;
    /* 0x10 */ int bankMemSize;
    /* 0x14 */ char debugFileName[64];
};

#endif /* SCRIPTER_SSXSCRIPTENGINE_H */
