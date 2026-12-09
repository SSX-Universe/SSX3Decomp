#ifndef REPLAY_PLAYBACKMAN_H
#define REPLAY_PLAYBACKMAN_H

#pragma interface

#include "common.h"
#include "realmem.h"
#include "replay/frame.h"

class cGame;
class cBigFile;
class cInputPad;
class cInput;

// Plays back and records replays. State: 0 idle, 1 previewing, 2 performing (the PSP build also has 3 =
// recording, which the PS2 build lacks). Only the members used by decompiled code are declared (PS2 offsets).
// One recorded playback: the input stream and the AI state it starts from. Size 0x1C22C, same as the PSP build.
struct tPlaybackInputBuffer {
    /* 0x0 */ int Size;
    /* 0x4 */ int Index;
    /* 0x8 */ int IndexMax;
    /* 0xC */ unsigned char Buffer[115200];
};

struct tPlaybackFrame {
    void reset()
    {
        MEM_fill(this, 0, sizeof(tPlaybackFrame));
        Version = 0xDBAC0101;
        Buffer.Size = sizeof(Buffer.Buffer);
    }

    /* 0x00000 */ unsigned int Version;
    /* 0x00004 */ tPlaybackInputBuffer Buffer;
    /* 0x1C210 */ int AITick;
    /* 0x1C214 */ unsigned int AISeed[6];
};

class cAI;

// One playback file in memory (PSP layout). Size 0xC.
struct tPlaybackFile {
    /* 0x0 */ unsigned int Id;
    /* 0x4 */ char* PackData;
    /* 0x8 */ int Size;
};

class cPlaybackMan {
public:
    cPlaybackMan(int maxPlaybackFiles);
    ~cPlaybackMan();
    void initLocation(const char* location);
    void purgeLocation();
    void reset();
    void restart();
    void stop();
    void stopPreview();
    void stopPerform();
    void restoreFrame();
    void startPreview();
    bool isLoaded(unsigned int id);
    bool load(unsigned int id);
    cInput* getInput(int index) { return Input; } // PSP name (it asserts index is 0)
    bool isIdle() { return State == 0; } // PSP name
    bool setupPreview(unsigned int id); // true when there is a recording for this mission ID
    void startPerform();
    int findFileById(unsigned int id);
    bool setupFile(int index);
    void saveFrame();
    bool isRecord() const;
    bool isPreview() const { return State == 1; } // PSP name
    // PSP name.
    bool isActive() const
    {
        bool active = false;
        if (isRecord() || isPreview()) {
            active = true;
        }
        return active;
    }
    // Feeds or records this tick's pad input; true once the playback's input has run out or its buffer is full.
    bool isPauseAI();
    void update();

    /* 0x00 */ cBigFile* BigFile;
    /* 0x04 */ tPlaybackFrame* CurrentFrame;
    /* 0x08 */ char Location[8];      // PSP size 32
    /* 0x10 */ bool SaveFrame;
    /* 0x14 */ cReplayFrame SaveFramePtr; // the replay state to go back to after a playback
    /* 0x4C */ char* SaveFrameData;  // PSP 0x74
    /* 0x50 */ int NumPlaybackFiles; // PSP 0x78
    /* 0x54 */ int MaxPlaybackFiles; // PSP 0x7C
    /* 0x58 */ tPlaybackFile* PlaybackFiles; // PSP 0x80
    /* 0x5C */ cGame* Game;
    /* 0x60 */ cAI* AI; // PSP 0x88
    /* 0x64 */ cInputPad* RealInputPad; // the first player's pad
    /* 0x68 */ cInputPad* InputPad; // PSP 0x90
    /* 0x6C */ cInput* Input; // PSP 0x94
    /* 0x70 */ int State;
    /* 0x74 */ int AsyncFileNum;
    /* 0x78 */ int AsyncHandle;
};


// Out-of-line copies in inline/playbackman_1448A8 (#pragma implementation).

inline bool cPlaybackMan::isRecord() const
{
    return State == 3;
}

#endif /* REPLAY_PLAYBACKMAN_H */
