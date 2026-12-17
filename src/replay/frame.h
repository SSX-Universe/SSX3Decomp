#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

// Inline methods have out-of-line copies in replay/replaysaveload (#pragma implementation), with
// cReplayFrame's vtable (retail ~cReplayFrame at 0x00272258).
#pragma interface

#include "common.h"
#include "replay/frameptr.h"

struct tReplayFrameType {
    tReplayFrameType() {}
    tReplayFrameType(unsigned char type) : Type(type), Highlights(0), Chapter(0) {}

    /* 0x0 */ unsigned short Type;
    /* 0x2 */ unsigned char Highlights;
    /* 0x3 */ unsigned char Chapter;
};

// The tag that starts each saved block (PSP name; July 17 asserts "tmp.SaveType == kSaveReplayFrame").
struct tReplaySaveType {
    /* 0x0 */ int SaveType;
};

// The saved form of a replay frame (PSP names; the PS2 has four rankings and no HighlightEndTick).
// Size 0x28.
struct tReplayFrameSave : public tReplaySaveType {
    /* 0x04 */ int Size;
    /* 0x08 */ int FrameStartTick;
    /* 0x0C */ int FrameEndTick;
    /* 0x10 */ tReplayFrameType FrameType;
    /* 0x14 */ int Ranking[4];
    /* 0x24 */ tFramePtrSave Data;
};

// One recorded replay frame, kept in a doubly linked cReplayFrameList. The PS2 frame has no
// HighlightEndTick array (the PSP build adds it), so the start and end ticks sit at 0x30 and 0x34.
class cReplayFrame : public cReplayFramePtr {
public:
    cReplayFrame();
    virtual ~cReplayFrame() {} // retail vtable slot 7
    void clearFrame();
    bool loadFrame(char** d);
    void setRanking(int playerId, int ranking);
    int getRanking(int playerId) const { return Ranking[playerId]; }
    bool isPlayerHighlight(int playerId) const { return (FrameType.Highlights >> playerId) & 1; }
    bool isChapter() const { return FrameType.Chapter != 0; }
    bool isHighlight() const { return FrameType.Highlights != 0; }
    // As in the PSP build: clears bit 8 of the byte-wide Highlights, so it does nothing. It still keeps the
    // frame pointer live in its callers, which the retail registers show (cReplay::cancelMarkInstantReplay).
    void resetInstantReplay() { FrameType.Highlights &= ~(1 << 8); }
    int getFrameStartTick() const { return FrameStartTick; }
    void setHighlight(int playerId) { FrameType.Highlights |= 1 << playerId; }
    void resetHighlight(int playerId) { FrameType.Highlights &= ~(1 << playerId); }
    void setChapter(int playerId) { FrameType.Chapter |= 1 << playerId; }

    /* 0x14 */ cReplayFrame* Next;
    /* 0x18 */ cReplayFrame* Prev;
    /* 0x1C */ tReplayFrameType FrameType;
    /* 0x20 */ int Ranking[4];
    /* 0x30 */ int FrameStartTick;
    /* 0x34 */ int FrameEndTick;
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

#endif /* REPLAY_FRAME_H */
