#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "sound/bankmanager.h"
#include "sound/bankmonitor.h"

extern "C" {
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SNDSTRM_pitchmult(int handle, int pitch);
void SNDSTRM_setazimuth(int handle, int azimuth, int elevation);
void SNDSTRM_purge(int handle);
}

// A stream's status, filled by func_003B7B48. Only the first three words are known to be used.
struct tUnknownStreamStatus {
    /* 0x0 */ int Unknown0; // zero while there is no current request
    /* 0x4 */ int CurrentRequest;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int Unknown0C;
};

extern "C" {
// Unnamed sound and file library functions.
int func_003B7838(int handle);                                           // destroys a stream
int func_0028B240(); // see docs/unnamed_symbols.md
int func_003B78D8(int handle, int priority, const char* name, int offset); // queues a file
int func_003B7B48(int handle, tUnknownStreamStatus* status);
void func_003B7D80(int request, int arg);
void func_003B7E70(int handle, int volume);
int func_003B80E0(int handle, int request);
// Looks an entry up by name, or by number when name is null, and gives its offset in the file.
void func_003E2CE0(void* header, const char* name, int index, int* offset, int* size);
void* func_003E1EC8(const char* path, int arg); // loads a sound file's header
}

// One playing audio stream. Names from the PSP build. Size 0x84; only the members used by decompiled
// code are declared.
class cStreamInstance {
public:
    cStreamInstance(int handle);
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

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int mNumStreams;
    /* 0x8 */ cStreamInstance** mStreamInstance;
    // Unnamed per-stream calls (no PSP counterpart found).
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
    int func_002AB1C8(int stream, int request);
};

#endif /* SOUND_STREAMSYS_H */
