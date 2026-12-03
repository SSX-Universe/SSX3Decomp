#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "snd.h"
#include "sound/bankmanager.h"
#include "sound/bankmonitor.h"

class cMonitorInstance;

int func_0028B240(); // see docs/unnamed_symbols.md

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
    void func_002A9E78(const char* path);
    void func_002A9F80();
    int func_002AA020(tUnknownStreamStatus* status);
    int func_002AA068(SNDREQUESTSTATUS* request, tUnknownStreamStatus* status);
    float func_002AA0C0();
    float func_002AA108();
    bool func_002AA150(int count);
    bool func_002AA188();
    bool func_002AA1B8();
    void func_002AA1E8();
    int func_002AA210();
    void func_002AA240(int request);
    float func_002AA260();
    void func_002AA2B0();
    void func_002AA2E8();
    int func_002AA320(int priority, const char* name, int offset);
    int func_002AA398(int priority, int index, int offset);
    int func_002AA428();
    int func_002AA448(int request);

    /* 0x00 */ char* mBuffer;
    /* 0x04 */ bool mExternalBuffer;
    /* 0x08 */ int mHandle;
    /* 0x0C */ signed char mBaseVol;
    /* 0x10 */ float* mVolumeScale; // when set, the volume is mBaseVol times this
    /* 0x14 */ char mFileName[0x60];
    /* 0x74 */ void* mFileHeader; // freed with MEM_free
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80; // the stream is purged once this passes twice func_0028B240()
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
    void func_002AAB98(int stream, const char* path);
    void func_002AABD0(int stream);
    void func_002AAC28();
    void func_002AAC98();
    void func_002AAD08();
    int func_002AAD78(int stream, int priority, const char* name, int offset);
    int func_002AADC0(int stream, int priority, int index, int offset);
    int func_002AAE08(int stream);
    void func_002AAE40(int stream);
    float func_002AAE78(int stream);
    float func_002AAEC0(int stream);
    bool func_002AAF08(int stream, int count);
    bool func_002AAF40(int stream);
    bool func_002AAF78(int request);
    bool func_002AAFD0(int request);
    bool func_002AB028(int stream);
    void func_002AB060(int stream);
    void func_002AB098(int stream, int request);
    void func_002AB0D0(int stream, float* volumeScale);
    void func_002AB0F0(int stream, int volume);
    int func_002AB128(int stream);
    int func_002AB150(int stream);
    cStreamInstance* func_002AB188(int stream);
    // A monitor callback: stops the request in the instance's mData1 (func_003B7D80); returns 1.
    int func_002AB1A0(cMonitorInstance* instance);
    int func_002AB1C8(int stream, int request);
};

#endif /* SOUND_STREAMSYS_H */
