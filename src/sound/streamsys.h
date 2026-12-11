#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "snd.h"
#include "sound/bankmanager.h"
#include "sound/bankmonitor.h"

class cMonitorInstance;

int getStreamUpdateRate(); // see docs/unnamed_symbols.md

// One playing audio stream. Names from the PSP build. Size 0x84; only the members used by decompiled
// code are declared.
class cStreamInstance {
public:
    cStreamInstance(int handle);
    cStreamInstance(cSndPlayOpts* opts, int memflags, int size);
    cStreamInstance(cSndPlayOpts* opts, char* buffer, int size, int requests, int priority);
    ~cStreamInstance();
    void SetBaseVolume(int Vol);
    void SetPitch(int pitch);
    void Set3DPosition(int azimuth, int elevation);
    void Purge();
    // Unnamed (no PSP counterpart found).
    void SetBigFile(const char* path);
    void Update();
    int GetStatus(tUnknownStreamStatus* status);
    int GetRequestStatus(SNDREQUESTSTATUS* request, tUnknownStreamStatus* status);
    float GetTime();
    float GetTimeRemaining();
    bool IsBufferFilled(int count);
    bool IsCurrRequestedRead();
    bool Playing();
    void ReleaseHold();
    int GetCurrActiveSampleHandle();
    void ReleaseHold(int request);
    float GetRequestLength();
    void Pause();
    void Resume();
    int Queue(int priority, const char* name, int offset);
    int Queue(int priority, int index, int offset);
    int Requests();
    int TimeMult(int request);

    /* 0x00 */ char* mBuffer;
    /* 0x04 */ bool mExternalBuffer;
    /* 0x08 */ int mHandle;
    /* 0x0C */ signed char mBaseVol;
    /* 0x10 */ float* mVolumeScale; // when set, the volume is mBaseVol times this
    /* 0x14 */ char mFileName[0x60];
    /* 0x74 */ void* mFileHeader; // freed with MEM_free
    /* 0x78 */ int mBigHandle;
    /* 0x7C */ int mMemAllocType;
    /* 0x80 */ int mQueuedTimeout; // the stream is purged once this passes twice getStreamUpdateRate()
};

// The audio streams (PSP names). Its pointer to the virtual cBankManager base is at 0x0; the cSoundSys base
// follows at 0xC and the cBankManager at 0x14. Only the members used by decompiled code are declared.
class cStreamSys : virtual public cBankManager {
public:
    cStreamSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode);
    ~cStreamSys();

    // The bank manager through this cStreamSys's virtual base pointer (no source name). Classes that reach
    // cBankManager along several paths load it this way too: [cStreamSys][0].
    cBankManager* GetBankManager() { return this; }

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int mNumStreams;
    /* 0x8 */ cStreamInstance** mStreamInstance;
    // Unnamed per-stream calls (no PSP counterpart found).
    void STREAM_CreateInstance(int stream, int memflags, int size);
    void STREAM_CreateInstance(int stream, int memflags, char* buffer, int size, int requests, int priority);
    void STREAM_Create(int stream, float* volumeScale, int memflags, int size);
    // STREAM_SetBigFile to STREAM_TimeMult: PSP names, from the order of the PSP class and what each forwards to.
    void STREAM_SetBigFile(int stream, const char* path);
    void STREAM_Destroy(int stream);
    void STREAM_Update();
    void STREAM_Pause();
    void STREAM_Resume();
    int STREAM_Queue(int stream, int priority, const char* name, int offset);
    int STREAM_Queue(int stream, int priority, int index, int offset);
    int STREAM_Requests(int stream);
    void STREAM_Purge(int stream);
    float STREAM_TimeRemaining(int stream);
    float STREAM_RequestLength(int stream);
    bool STREAM_IsBufferFilled(int stream, int count);
    bool STREAM_IsCurrRequestedRead(int stream);
    bool STREAM_IsRequestedDequeued(int request);
    bool STREAM_IsRequestedPlaying(int request);
    bool STREAM_Playing(int stream);
    void STREAM_ReleaseHold(int stream);
    void STREAM_ReleaseHold(int stream, int request);
    void STREAM_SetVolControl(int stream, float* volumeScale);
    void STREAM_SetBaseVolume(int stream, int volume);
    int STREAM_GetHandle(int stream);
    int STREAM_GetCurrActiveSampleHandle(int stream);
    cStreamInstance* STREAM_GetInstance(int stream);
    // A monitor callback: stops the request in the instance's mData1 (SNDSTRM_modifyhold); returns 1.
    int STREAM_ReleaseHoldCallback(cMonitorInstance* instance);
    int STREAM_TimeMult(int stream, int request);
};

#endif /* SOUND_STREAMSYS_H */
