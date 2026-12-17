#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H
#pragma interface

#include "common.h"
#include "replay/frame.h"
#include "ai/ridermetrix.h"

enum tReplayState {
    kGameRecording = 0,
    kGamePlayback = 1,
    kInstantPlayback = 2,
    kPlaybackInput = 3,
    kPlaybackStep = 4,
    kPlaybackUpdate = 5,
    kPlaybackStepUpdate = 6,
    kPlaybackStart = 7,
    kPlaybackLoad = 8,
    kStartAutoReplay = 9,
    kPreRace = 10,
    kStartRace = 11,
    kStartRace1 = 12,
    kReplayEnd = 13,
    kReplayPaused = 14,
    kReplayInit = 15,
};

// Records and plays back races. Only the members used by decompiled code are declared.
class cReplayFrame;
class cReplayFramePtr;
class cReplayCache;

// One player's replay highlight. Size 0xB4 on PS2. Only what decompiled code uses is declared.
class cReplayHighlight {
public:
    cReplayHighlight() { reset(); }
    void reset();
    ~cReplayHighlight() {} // empty but not trivial: retail keeps cReplay's destroy loop
    void begin(cReplayFrame* frame, const tRiderStats* stats);
    bool isActive() const { return Frame != 0; }
    cReplayFrame* getFrame() const { return Frame; }
    void end();
    void cancel();
    // Ranks the highlight's frame from the stats gained since it began; false when nothing changed.
    bool setRanking(const tRiderStats* stats, bool land);

    /* 0x00 */ int PlayerId;
    /* 0x04 */ tRiderStats Stats;
    /* 0xB0 */ cReplayFrame* Frame;  // PSP 0xB4
};

// A running count and byte sum of the data written to a saved replay. Size 0x8 (PSP layout).
struct tWriteCheckSum {
    /* 0x0 */ int Size;
    /* 0x4 */ int CheckSum;
};

struct tReplayMemCardBlock;

// The header at the start of a saved replay. Size 0x28 (PSP layout).
// tReplayManSaveHeader::Version in a saved replay (July 17 assert name).
const int kMCReplayFileVersion = static_cast<int>(0xABCD0002);

struct tReplayManSaveHeader {
    /* 0x00 */ int Version;
    /* 0x04 */ int NumSaveFrames;
    /* 0x08 */ int SaveFrameTicks;
    /* 0x0C */ int ReplayError;
    /* 0x10 */ int RecordTick;
    /* 0x14 */ int EndRecordTick;
    /* 0x18 */ int Players;
    /* 0x1C */ int Player;
    /* 0x20 */ eBECharacters PodiumActorList[2];
};

// Written before an input cache's commands in a saved replay (PSP layout: tReplaySaveType, then the cursor).
struct tReplayCacheSave : public tReplaySaveType {
    /* 0x4 */ int RecordCursor;
};

class cReplay {
public:
    void writeInput();
    bool load(char* data);
    cReplay();
    ~cReplay();
    cReplayFrame* compareHighlights(int playerId, cReplayFrame* frame1, bool land) const;
    // How far playback is through the recording, 0 to 1.
    float getPlaybackPercent() const
    {
        return EndRecordTick > 0 ? static_cast<float>(PlaybackTick) / static_cast<float>(EndRecordTick) : 0.0f;
    }
    // The next block of the replay to save; false when there is none left.
    bool getSaveData(tReplayMemCardBlock** data, int& size);
    void initSave(); // resets the save state before a replay is saved; see docs/unnamed_symbols.md
    void allocSaveSpace();
    cReplayCache* addCache();
    void writeInputStart();
    void writeSetup(char* data, int size);
    int writeFrameCount();
    void writeCheckSum();
    void writeHeaderStart();
    void writeHeader();
    void writeFramesStart();
    void writeFrames();
    void updateCameraSelect();
    // Reads the replay pad; returns whether it set a command.
    bool updateInput(bool debug);
    void setupReplayCameras();
    void setupGameCamerasOnExitInstantReplay();
    void setupGameCamerasOnExitReplay();
    void setCurrentReplayCamera();
    void cycleReplayCameraAlgorithm();
    void setupInstantReplayCameras();
    cReplayFrame* saveReplayFrame(tReplayFrameType type);
    void restoreReplayFrame(cReplayFrame* frame);
    void pushReplaySaveFrame();
    void popReplaySaveFrame();
    cReplayFrame* allocReplayFrame();
    void freeReplayFrame(cReplayFrame* frame);
    void freeOneReplayFrame();
    void removeCache(cReplayCache* pCache);
    cReplayFrame* findFrame(int tick);
    cReplayFrame* findNextFrame(int tick);
    cReplayFrame* findPrevFrame(int tick);
    void rewindFrame();
    void nextFrame();
    void prevFrame();
    void saveFrame(cReplayFrame* frame, tReplayFrameType type);
    void saveFrame(cReplayFramePtr* framePtr);
    void saveBucket(cReplayFramePtr* data, const int bucket);
    void saveDeadBucket(cReplayFramePtr* data);
    void writeBuffered();
    void beginMarkHighlight(int playerId, const tRiderStats* stats);
    void beginMarkInstantReplay(const tRiderStats* stats);
    void eventJump(int rider, const tRiderStats& stats);
    void eventWScript(int rider, int cmd);
    void endMarkHighlight(int playerId, const tRiderStats* stats, bool land);
    void endMarkInstantReplay(const tRiderStats* stats, bool land);
    void eventLand(int rider, const tRiderStats& stats);
    void eventWipeout(int rider, const tRiderStats& stats);
    int countHighlights(int playerId, bool land) const;
    void applyBucket(int bucket);
    void restoreBucket(int bucket, cReplayFramePtr* data);
    void restoreDeadBucket(cReplayFramePtr* data);
    void restoreObject(int bucket, cReplayFramePtr* data);
    void writePadStart();
    void writePad();
    // Records that the replay failed and shows the error for a while.
    void setError()
    {
        ReplayError = true;
        ShowError = 180;
    }
    void restoreFrame(cReplayFrame* framePtr);
    void addReplayFrame(cReplayFrame* frame);
    void restoreFrame(cReplayFramePtr* framePtr);
    bool isActive() const
    {
        bool active = false;
        if (State != kReplayInit && State != kReplayPaused)
        {
            active = true;
        }
        return active;
    }
    void startRace();
    void init();
    void reset();
    void initLoad(); // PSP name
    void purgeLoad(); // PSP name
    void frameSync();
    void setReplayState(tReplayState state);
    void unpauseReplay() { setReplayState(SaveState); }
    void pauseReplay()
    {
        SaveState = State;
        setReplayState(kReplayPaused);
    }
    void stopReplay();
    // Plays back from this frame. The second flag only suppresses the sound call (its real name isn't known).
    void startReplay(cReplayFrame* frame, bool instantReplay, bool autoReplay);
    void purgeSave();
    void purgeSaveSpace(); // PSP name
    void stepFrame(bool setframe);
    // Starts playback at this frame, or at the oldest one.
    void rewind(cReplayFrame* frame);
    void endReplay();
    void startAutoReplay();
    void stopAutoReplay();
    void cancelMarkInstantReplay();
    void startInstantReplay();
    void cancelMarkHighlight(int playerId);
    void purge();
    void setReplayPadNum(int padNum);
    // PSP name. Declared before isRecording so its call to isRecording isn't inlined (retail calls the
    // out-of-line copy).
    bool isRecordingOrGamePlayback() const { return State == kGamePlayback || isRecording(); }
    bool isRecording() const { return State == kGameRecording; }
    bool isPlaybackInput() const
    {
        bool input = State == kPlaybackInput;
        return input;
    }
    bool isPlayback() const { return State != kGameRecording && State < kPreRace; }
    bool isEndOfPlayback() const { return isPlayback() && PlaybackTick == EndRecordTick; }
    bool isStartOfPlayback() const { return isPlayback() && PlaybackTick == 0; }
    bool isPauseAI() const;
    // Once a frame: records the race, or runs the replay's input and playback.
    void update();
    // Runs the command in Cmd (rewind, step, play...) and refreshes the cameras after a jump.
    void processInput();
    void lastFrame();
    // Frees the frames that aren't save frames, highlights or chapters.
    void purgeIdleFrames();
    void stopInstantReplay();
    void cancelMarkHighlights();
    int maxHighlights(bool land) const;
    void writeCheckSumStart();
    void eventReset(int rider);
    void eventChapter(int rider, int pos);

    /* 0x000 */ tReplayState State;
    /* 0x004 */ tReplayState SaveState;
    // PSP names; the PS2 bools are 4 bytes and cReplayFrame is 0x38, so from Frames on the offsets differ.
    /* 0x008 */ int MaxFrames;
    /* 0x00C */ int MaxPlayerHighlights;
    /* 0x010 */ int MaxChapters;
    /* 0x014 */ int FrameBlockSize;
    /* 0x018 */ int SaveFrameTicks;
    /* 0x01C */ int SkipFrameTicks; // countdown for slow stepping while the step button is held
    /* 0x020 */ int SkipFrame; // toggles while slow stepping
    /* 0x024 */ char RestoreCamera[0x4]; // PSP name and place (a bool there); no decompiled code uses it yet
    /* 0x028 */ int PadNum; // PSP 0x24
    /* 0x02C */ cReplayFrame Frames[16];
    /* 0x3AC */ cReplayFrame* NextCandidate;
    /* 0x3B0 */ cReplayFrameList FrameList;
    /* 0x3BC */ cReplayFrameList FreeFrameList;
    /* 0x3C8 */ int RecordTick;
    /* 0x3CC */ int EndRecordTick;
    /* 0x3D0 */ cReplayFrame* SaveFrame;
    /* 0x3D4 */ cReplayFrame* InstantReplayFrame;
    /* 0x3D8 */ tRiderStats InstantReplayStats;
    /* 0x484 */ int PlaybackTick;
    /* 0x488 */ cReplayFrame* PlaybackFrame;
    /* 0x48C */ cReplayCache* InputCache[2]; // PSP 0x58C, which has 4
    /* 0x494 */ cReplayHighlight Highlight[2]; // PSP 0x59C, which has 4
    /* 0x5FC */ int Chapters[2];
    /* 0x604 */ bool NextFrame;
    /* 0x608 */ bool Loaded;
    /* 0x60C */ bool EndReplay;
    /* 0x610 */ bool ReplayError;
    /* 0x614 */ int ShowError;
    /* 0x618 */ int Cmd;
    /* 0x61C */ bool AutoReplay;
    /* 0x620 */ bool InstantReplay;
    /* 0x624 */ bool StartInstantReplay; // PSP 0x89A
    /* 0x628 */ bool PauseRecord;
    /* 0x62C */ int PauseRecordTick;
    /* 0x630 */ int CurrentReplayCamIndex; // PSP 0x8A0
    /* 0x634 */ int CurrentInstantReplayCamIndex;
    /* 0x638 */ int WriteState;
    /* 0x63C */ char* WriteBlock; // the 16KB block handed to the memory card
    /* 0x640 */ char* WriteTmp;
    /* 0x644 */ char* WriteSrc;
    /* 0x648 */ int WriteSrcSize;
    /* 0x64C */ int WriteSize; // bytes in the write buffer so far
    /* 0x650 */ char* WriteData;
    /* 0x654 */ int WriteIndex;
    /* 0x658 */ int WriteIndexMax;
    /* 0x65C */ cReplayFrame* WriteFrame;
    /* 0x660 */ char* WriteBlockData;
    /* 0x664 */ int WriteBlockDataSize;
    /* 0x668 */ int WriteFrameCount;
    /* 0x66C */ void* WriteCmdFrame; // tControlCmd* in the PSP build
    /* 0x670 */ int WriteCmdFrameSize;
    /* 0x674 */ tReplayCacheSave* WriteCacheSave;
    /* 0x678 */ int WriteSaveSize;
    /* 0x67C */ int WriteRemaining;
    /* 0x680 */ tWriteCheckSum WriteCheckSum;
};

int findPlayerId(int rider);

#endif /* REPLAY_REPLAY_H */
