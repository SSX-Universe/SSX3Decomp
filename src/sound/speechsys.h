#ifndef SOUND_SPEECHSYS_H
#define SOUND_SPEECHSYS_H

#pragma interface

#include "common.h"
#include "snd.h"
#include "sound/streamsys.h"

class cBankManager;

// One loaded speech bank ("SpeechBank" is the retail allocation tag). Size 0x4C; only what decompiled code
// uses is declared.
class cSpeechBank {
public:
    cSpeechBank();
    ~cSpeechBank();
    bool IsBank(int bank); // true when bank is this one's handle

    /* 0x00 */ int mBank;
    /* 0x04 */ char mName[0x3C];
    /* 0x40 */ char* mBaseName;
    /* 0x44 */ void* mData;
    /* 0x48 */ int mOwnsData; // nonzero: mData is freed with the bank
};

// Loads a speech bank, or returns 0 (sound/speechsys; not decompiled yet).
cSpeechBank* LoadSpeechBank(const char* name, int unknown, void* data); // descriptive name

// One speaking channel ("SpeechInstance" is the retail allocation tag). Size 0x904; only what decompiled
// code uses is declared.
class cSpeechInstance {
public:
    cSpeechInstance(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4);
    ~cSpeechInstance();
    // The number of banks loaded by all channels (name from a July 17 assert).
    static int mNumTotalBanks;
    // Starts a library speech request (an SPCHType_SampleRequestData*) on this channel's stream: the handle, or -1.
    int FindBank(int unknown); // descriptive name
    void Update(int index); // descriptive name
    void Choose(int value); // descriptive name
    void LoadConfig(int index, int unknown1, int unknown2); // descriptive name
    // Loads the speech headers from the archive at path (also used as a scratch buffer). 0 if that fails.
    int LoadSlot(int unknown1, char* path, int index, int unknown2); // descriptive name
    int IsReady(); // descriptive name
    void Purge(); // descriptive name
    void AddBank(const char* name, int unknown, void* data); // adds a bank
    int IsPlaying(); // descriptive name
    void SetUnknown8C4(int value); // descriptive name
    void SetPriority(int value); // descriptive name

    /* 0x000 */ int mIndex;
    /* 0x004 */ int mStream;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ char Unknown00C[0x60];
    /* 0x06C */ char mBasePath[0x60]; // the config file's BASEPATH
    /* 0x0CC */ struct {
        void* mData;
        int mLoaded;
    } mSlots[4];
    /* 0x0EC */ int mNumSlots;
    /* 0x0F0 */ int mNumBanks;
    /* 0x0F4 */ cSpeechBank* mBanks[500];
    /* 0x8C4 */ int Unknown8C4;
    // Descriptive names: what FindBank passes to cSpeechSys::PlayPositional (SPEECH_PlayEntry sets them from the
    // queued entry).
    /* 0x8C8 */ int mPriority; // the stream queue priority
    /* 0x8CC */ int mPosition; // a const t4Vector*: the queued rider's position, or 0
    /* 0x8D0 */ int mPtr; // the play options' ptr (OPTS_Ptr): the queued rider's identity
    /* 0x8D4 */ void* mSlotData[4][2]; // freed with MEM_free
    /* 0x8F4 */ float mRadius; // 0 or less: the default radius
    /* 0x8F8 */ int mTwoPlayerPan; // the queued rider's isHuman()
    /* 0x8FC */ int mTwoPlayerSide; // the queued rider's ViewIndex, or -1
    /* 0x900 */ int mChooseNext; // Update chooses the next sample while set, else plays it (descriptive name)
};

// The speech config file's name (small data).
extern const char* kpSpeechConfigFilename;

// The speech library's request callback (sound/speechsys; calls SPEECH_FindBank).
int findSpeechBank(int range);

// Set while SPEECH_ClearRequests silences a channel (small data).
extern int gSpeechEnabled;

// One of the speech system's ten entries (no source name). Size 0x20.
struct tSpeechEntry {
    /* 0x00 */ int mActive;
    /* 0x04 */ int mTimer; // counted down by SPEECH_UpdateEntries; the entry ends at 0
    /* 0x08 */ int mChannel;
    /* 0x0C */ int mEventID; // the speech event (SPCHType_SampleRequestData's eventSpec.eventID) (descriptive name)
    /* 0x10 */ class cRider* mRider; // the speaking rider, or 0
    /* 0x14 */ int mPtr; // the channel's mPtr (descriptive name)
    /* 0x18 */ float mRadius; // the channel's mRadius (descriptive name)
    /* 0x1C */ void (*mCallback)(int);
};

// An event's id (name and fields from NFS Most Wanted's DWARF).
struct EventSpec {
    /* 0x0 */ unsigned short eventID;
    /* 0x2 */ unsigned char eventDatID;
    /* 0x3 */ unsigned char projectID;
};

// A sample request from the speech library, as cSpeechInstance::FindBank reads it (name and fields from
// NFS Most Wanted's DWARF; the later members there are not read here).
struct SPCHType_SampleRequestData {
    /* 0x0 */ int bankNum;      // the bank handle SPCH_AddBank returned
    /* 0x4 */ int sampleOffset; // the sample's offset in the bank's .big, passed on as the stream offset
    /* 0x8 */ int numBytes;
    /* 0xC */ EventSpec eventSpec;
};

// Looks at a bank name's suffix: 1 "_eng", 2 "_frn", 3 "_grm", 4 "_spn", else 0.
int GetLanguageFromName(const char* name); // descriptive name

// The speech system, at cSSXAudio + 0x5560. The name is the July 17 prototype's (_vt$10cSpeechSys and
// _vt$9cSSXAudio$10cSpeechSys); the PSP build has no such class. The base list agrees with July 17: like cStreamSys,
// cMusicSys and cCrowdSys there, it has sub-vtables only for cSoundSys and cBankManager (cStreamSys has no vtable
// pointer, and the cBankMonitor one is shared, as in retail's _vt$12cBankMonitor). Only what decompiled code uses is
// declared.
class cSpeechSys : virtual public cStreamSys {
public:
    cSpeechSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode);
    ~cSpeechSys();
    void SPEECH_Init(); // starts the speech library
    void SPEECH_Deinit(); // deletes the channels and shuts the speech library down
    void SPEECH_CreateChannel(int index, int stream, int unknown1, int unknown2, int unknown3, int unknown4); // descriptive name
    int SPEECH_FindBank(int unknown); // the first channel that accepts it, or -1
    void SPEECH_SetRequest(int index, int unknown1, void (*callback)(int), int unknown2, float unknown3); // descriptive name
    void SPEECH_ClearRequests(int index); // descriptive name
    // Monitor callbacks.
    int SPEECH_SampleChangeCallback(cMonitorInstance* instance); // descriptive name
    int SPEECH_StreamEndCallback(cMonitorInstance* instance); // descriptive name
    int SPEECH_IsReady(int index); // descriptive name
    void SPEECH_LoadConfig(int index, int unknown); // descriptive name
    void SPEECH_SetUnknown8C4(int index, int value); // descriptive name
    void SPEECH_SetPriority(int index, int value); // descriptive name
    int SPEECH_IsPlaying(int index); // descriptive name
    int SPEECH_GetStreamHandle(int index); // the channel's mStream, or -1
    int SPEECH_ReleaseHoldCallback(cMonitorInstance* instance); // forwards a monitor callback to cStreamSys::STREAM_ReleaseHoldCallback
    void SPEECH_Update(); // descriptive name
    void SPEECH_Choose(int index);             // passes index on to that channel
    void SPEECH_ClearEntries();                      // clears the entries
    int SPEECH_PlayEntry(int channel, int id);    // hands a queued entry to its channel; 1 if one was found
    void SPEECH_RemoveEntry(int channel, int value); // ends the matching entries
    void SPEECH_UpdateEntries();                      // counts the entries down
    // Queues a speech request in a free entry (180 ticks), or, for one already queued on the same channel and id,
    // refreshes its timer when refresh is set. 1 when queued or refreshed (unnamed; parameter order follows the
    // entry's fields).
    int SPEECH_AddEntry(int channel, int id, int unknown3, int unknown4, float unknown5, int unknown6, bool refresh); // descriptive name

    // virtual base pointer (cStreamSys) at 0x000
    /* 0x004 */ cSpeechInstance** mSpeechInstance; // July 17 name (its allocation tag in the constructor)
    /* 0x008 */ void* mBankMem;
    /* 0x00C */ void (*mQueueSpeechCallback)(int); // July 17 name (assert in SPEECH_FindBank)
    /* 0x010 */ int mCallbackIndex;
    /* 0x014 */ char Unknown014[0x4];
    /* 0x018 */ tSpeechEntry mEntries[10];
    /* 0x158 */ char mBigFiles[5][20]; // the speech archives: common, then one per language
    // vtable pointer at 0x1BC. Slot order from the retail vtable 0x483870. Slots 2 and 3 are the inline virtuals
    // July 17 emits out of line (8-byte stubs); cSpeechInstance::FindBank calls slot 2 with (int, char*) and
    // slot 3 with (int, int, int), which fixes which is which.
    // Plays a speech stream (cSSXAudio::PlayPositional fills it).
    virtual int PlayPositional(int stream, const char* name, int offset, t4Vector* position, int priority, void* ptr, float radius, int pan, int side) = 0;
    virtual int GetSpeechVolumeIdentifier(int channel, char* name);                 // retail stub: -1
    virtual float* UpdateSpeechVolume(int channel, int identifier, int unknown2); // the volume control, or 0
    virtual void UpdateQueuedSpeech() = 0;
};

// The speech system (cSSXAudio + 0x5560): the global the speech code reaches it through ($gp + 0x6C4; unnamed).
extern cSpeechSys* gpSpeechSys;

// Inline bodies (their out-of-line copies are in inline/speechsys_2BACF0).
// The retail build has no per-bank speech volume: there is no identifier.
inline int cSpeechSys::GetSpeechVolumeIdentifier(int channel, char* name)
{
    return -1;
}

inline float* cSpeechSys::UpdateSpeechVolume(int channel, int identifier, int unknown2)
{
    return 0;
}

#endif /* SOUND_SPEECHSYS_H */
