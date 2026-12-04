#ifndef REPLAY_FRAMEPTR_H
#define REPLAY_FRAMEPTR_H

// Inline methods have out-of-line copies in replay/replaysaveload (#pragma implementation).
#pragma interface

#include "common.h"
#include "bx/replayframe.h"
#include "object/objnode.h"
#include "wscript/wscriptman.h"

class cInstanceNode;
struct tInstanceRecord;
// A saved read position (PSP layout). Size 0x4.
struct tFramePos {
    /* 0x0 */ char* Data;
};
// The saved form of a cReplayFramePtr's block (PSP layout). Size 0x4.
struct tFramePtrSave {
    /* 0x0 */ int Type;
};


// The header saved before a bucket's object nodes (PSP layout). Size 0x8.
struct tNumObj {
    void clear()
    {
        Count = 0;
        Flags = 0;
    }
    // PS2-only inline setters (out-of-line copies in replay/replaysaveload; no PSP or July 17 names).
    void func_00272248(int count) { Count = count; }
    void func_00272250(int flags) { Flags = flags; }

    /* 0x0 */ int Count;
    /* 0x4 */ int Flags;
};

// A node's instance as saved in a replay frame: which one it is and its flags (no source name). Size 0x8.
struct tUnknownReplayInstance {
    /* 0x0 */ tResourceID Id;
    /* 0x4 */ unsigned short Flags;
};

// The first part of every saved object node state. Size 0x4.
class cTypeObjNodeState {
public:
    /* 0x0 */ short ObjNodeType;
    /* 0x2 */ short Flags;
};

// Replay stream interface: no data, just the vtable pointer at 0x0.
// Virtual order follows the PSP debug info. cEffectModifier's replay constructor calls slot 3 with no
// argument, so that is readReplayInstance(). Slot 5 is the record overload of writeReplayInstance
// (cRailModifier::writeToReplayFrame passes it a record).
// A block of replay data with separate read and write cursors. Size 0x14.
class cReplayFramePtr : public cBxReplayFrame {
public:
    cReplayFramePtr();
    virtual void write(const char* data, int size);
    virtual void read(char* data, int size);
    virtual tInstanceRecord* readReplayInstance();
    virtual tInstanceRecord* readReplayInstance(cInstanceNode* node);
    virtual void writeReplayInstance(const tInstanceRecord* record);
    virtual void writeReplayInstance(cInstanceNode* node);
    virtual ~cReplayFramePtr() {} // slot 7, after the six cBxReplayFrame slots

    void initBlock(int size);
    void purgeBlock();
    void clearBlock() { WriteData = 0; ReadData = 0; Size = 0; }
    bool loadBlock(char** data, tFramePtrSave* save);
    void setBlock(char* block, int size);
    void putFrameBlock(bool);
    void getFrameBlock(bool);
    void readRewind();
    void writeRewind();
    void getReadPos(tFramePos& pos);
    void setReadPos(const tFramePos& pos);
    tObjNodeType peekObjNodeType();
    // Unnamed inline copies emitted in replay/replaysaveload.
    char* func_00272210();
    int func_00272238();
    int func_00272240();

    /* 0x00 */ // vtable pointer (cBxReplayFrame)
    /* 0x04 */ char* Block;
    /* 0x08 */ char* WriteData;
    /* 0x0C */ char* ReadData;
    /* 0x10 */ int Size;
};

#endif /* REPLAY_FRAMEPTR_H */
