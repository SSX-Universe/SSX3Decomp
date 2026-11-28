#ifndef BX_REPLAYFRAME_H
#define BX_REPLAYFRAME_H

#include "common.h"

// The stream that replay state is saved to and restored from (PSP signatures). The vtable pointer is at 0x0.
struct tInstanceRecord;
class cInstanceNode;

class cBxReplayFrame {
public:
    virtual void write(const char* data, int size);
    virtual void read(char* data, int size);
    virtual tInstanceRecord* readReplayInstance();
    virtual tInstanceRecord* readReplayInstance(cInstanceNode* node);
    virtual void writeReplayInstance(const tInstanceRecord* record);
    virtual void writeReplayInstance(cInstanceNode* node);
};

#endif /* BX_REPLAYFRAME_H */
