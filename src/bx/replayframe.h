#ifndef BX_REPLAYFRAME_H
#define BX_REPLAYFRAME_H

#include "common.h"

// The stream that replay state is saved to and restored from. The vtable pointer is at 0x0. Only the slots
// used by decompiled code are declared.
class cBxReplayFrame {
public:
    virtual void write(const void* data, int size);
    virtual void read(void* data, int size);
};

#endif /* BX_REPLAYFRAME_H */
