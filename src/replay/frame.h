#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "replay/frameptr.h"

struct tReplayFrameType {
    /* 0x0 */ unsigned short Type;
    /* 0x2 */ unsigned char Highlights;
    /* 0x3 */ unsigned char Chapter;
};

// One recorded replay frame, kept in a doubly linked cReplayFrameList. Size 0x48.
class cReplayFrame : public cReplayFramePtr {
public:
    /* 0x14 */ cReplayFrame* Next;
    /* 0x18 */ cReplayFrame* Prev;
    /* 0x1C */ tReplayFrameType FrameType;
    /* 0x20 */ int Ranking[4];
    /* 0x30 */ int HighlightEndTick[4];
    /* 0x40 */ int FrameStartTick;
    /* 0x44 */ int FrameEndTick;
};

// Frames in recording order: Tail is the oldest frame, Head the newest.
// Next points towards the head, Prev towards the tail. Size 0xC.
class cReplayFrameList {
public:
    cReplayFrameList();

    void reset();
    void addFrame(cReplayFrame* frame);
    void remFrame(cReplayFrame* frame);
    cReplayFrame* remTail();
    cReplayFrame* findFrame(int tick) const;

    int getNumFrames() const { return NumFrames; }
    cReplayFrame* getTail() const { return Tail; }
    cReplayFrame* getHead() const { return Head; }

    /* 0x0 */ cReplayFrame* Tail;
    /* 0x4 */ cReplayFrame* Head;
    /* 0x8 */ int NumFrames;
};

class cReplay {
public:
    void frameSync();
};

#endif /* REPLAY_FRAME_H */
